#include "camera_preview.h"

#include "custom/app_screens/app_screens.h"

#include <errno.h>
#include <fcntl.h>
#include <stdatomic.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <unistd.h>

#include "bsp/esp-bsp.h"
#include "driver/ppa.h"
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "esp_video_device.h"
#include "esp_video_init.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
#include "linux/videodev2.h"

enum {
    CAPTURE_WIDTH = 1280,
    CAPTURE_HEIGHT = 720,
    CAPTURE_BUFFERS = 2,
    LANDSCAPE_WIDTH = 1080,
    LANDSCAPE_HEIGHT = 720,
    PORTRAIT_WIDTH = LANDSCAPE_HEIGHT,
    PORTRAIT_HEIGHT = LANDSCAPE_WIDTH,
    PREVIEW_BYTES = LANDSCAPE_WIDTH * LANDSCAPE_HEIGHT * sizeof(uint16_t),
    PREVIEW_PERIOD_MS = 67,
    FRAME_TIMEOUT_MS = 1500,
};

static const char *TAG = "camera_preview";
static TaskHandle_t capture_task;
static SemaphoreHandle_t frame_lock;
static lv_timer_t *preview_timer;
static lv_obj_t *active_screen;
static lv_obj_t *active_canvas;
static void *display_pixels;
static unsigned request_serial;
static atomic_uint requested_session;
static atomic_uint running_session;
static atomic_uint failed_session;
static atomic_uint dequeue_started;
static atomic_bool landscape;

/* Exchange the capture and canvas buffers under frame_lock to present without a copy. */
static struct {
    void *pixels;
    unsigned session;
    bool landscape;
} pending_frame;

static void *allocate_preview_buffer(void)
{
    return heap_caps_aligned_alloc(CONFIG_CACHE_L2_CACHE_LINE_SIZE, PREVIEW_BYTES,
                                   MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
}

static bool prepare_frame(ppa_client_handle_t ppa, const void *source, void *destination,
                          bool wide, bool swap_bytes)
{
    // Center-crop the 16:9 sensor image to the 3:2 Camera view.
    const ppa_srm_oper_config_t operation = {
        .in = {
            .buffer = source,
            .pic_w = CAPTURE_WIDTH,
            .pic_h = CAPTURE_HEIGHT,
            .block_w = LANDSCAPE_WIDTH,
            .block_h = LANDSCAPE_HEIGHT,
            .block_offset_x = (CAPTURE_WIDTH - LANDSCAPE_WIDTH) / 2,
            .srm_cm = PPA_SRM_COLOR_MODE_RGB565,
        },
        .out = {
            .buffer = destination,
            .buffer_size = PREVIEW_BYTES,
            .pic_w = wide ? LANDSCAPE_WIDTH : PORTRAIT_WIDTH,
            .pic_h = wide ? LANDSCAPE_HEIGHT : PORTRAIT_HEIGHT,
            .srm_cm = PPA_SRM_COLOR_MODE_RGB565,
        },
        // Match the sensor orientation to the logical portrait and landscape views.
        .rotation_angle = wide ? PPA_SRM_ROTATION_ANGLE_0 : PPA_SRM_ROTATION_ANGLE_270,
        .scale_x = 1.0f,
        .scale_y = 1.0f,
        // PPA mirrors the rotated frame, so X is horizontal in both orientations.
        .mirror_x = true,
        .byte_swap = swap_bytes,
        .mode = PPA_TRANS_MODE_BLOCKING,
    };
    esp_err_t result = ppa_do_scale_rotate_mirror(ppa, &operation);
    if (result == ESP_OK) return true;
    ESP_LOGE(TAG, "Could not prepare camera frame (%s)", esp_err_to_name(result));
    return false;
}

static bool capture_preview(unsigned session, int fd, ppa_client_handle_t ppa, bool *streaming)
{
    int type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
    struct v4l2_format format = { .type = type };
    if (ioctl(fd, VIDIOC_G_FMT, &format) != 0) return false;
    if (format.fmt.pix.width != CAPTURE_WIDTH || format.fmt.pix.height != CAPTURE_HEIGHT) {
        ESP_LOGE(TAG, "Unexpected camera resolution %ux%u",
                 (unsigned)format.fmt.pix.width, (unsigned)format.fmt.pix.height);
        return false;
    }
    if (format.fmt.pix.pixelformat != V4L2_PIX_FMT_RGB565 &&
        format.fmt.pix.pixelformat != V4L2_PIX_FMT_RGB565X) {
        format.fmt.pix.pixelformat = V4L2_PIX_FMT_RGB565;
        if (ioctl(fd, VIDIOC_S_FMT, &format) != 0 ||
            format.fmt.pix.pixelformat != V4L2_PIX_FMT_RGB565) return false;
    }
    const bool swap_bytes = format.fmt.pix.pixelformat == V4L2_PIX_FMT_RGB565X;

    struct v4l2_requestbuffers request = {
        .type = type,
        .memory = V4L2_MEMORY_MMAP,
        .count = CAPTURE_BUFFERS,
    };
    if (ioctl(fd, VIDIOC_REQBUFS, &request) != 0 || request.count != CAPTURE_BUFFERS) return false;

    // The V4L2 driver owns these mappings and frees them when the device is closed.
    void *buffers[CAPTURE_BUFFERS];
    for (unsigned i = 0; i < CAPTURE_BUFFERS; i++) {
        struct v4l2_buffer buffer = { .type = type, .memory = request.memory, .index = i };
        if (ioctl(fd, VIDIOC_QUERYBUF, &buffer) != 0) return false;
        buffers[i] = mmap(NULL, buffer.length, PROT_READ | PROT_WRITE, MAP_SHARED, fd, buffer.m.offset);
        if (buffers[i] == MAP_FAILED || ioctl(fd, VIDIOC_QBUF, &buffer) != 0) return false;
    }
    if (ioctl(fd, VIDIOC_STREAMON, &type) != 0) return false;
    *streaming = true;
    ESP_LOGI(TAG, "Camera stream started");

    bool ok = true;
    TickType_t last_publish = xTaskGetTickCount() - pdMS_TO_TICKS(PREVIEW_PERIOD_MS);
    while (atomic_load(&requested_session) == session) {
        struct v4l2_buffer buffer = { .type = type, .memory = request.memory };
        atomic_store(&dequeue_started, xTaskGetTickCount() + 1);
        int result = ioctl(fd, VIDIOC_DQBUF, &buffer);
        atomic_store(&dequeue_started, 0);
        if (atomic_load(&requested_session) != session) break;
        if (result != 0 || buffer.index >= CAPTURE_BUFFERS) {
            ok = false;
            break;
        }
        TickType_t now = xTaskGetTickCount();
        if (buffer.bytesused >= CAPTURE_WIDTH * CAPTURE_HEIGHT * sizeof(uint16_t) &&
            now - last_publish >= pdMS_TO_TICKS(PREVIEW_PERIOD_MS) &&
            xSemaphoreTake(frame_lock, 0) == pdTRUE) {
            bool wide = atomic_load(&landscape);
            ok = prepare_frame(ppa, buffers[buffer.index], pending_frame.pixels, wide, swap_bytes);
            if (ok) {
                pending_frame.session = session;
                pending_frame.landscape = wide;
                last_publish = now;
            }
            xSemaphoreGive(frame_lock);
        }
        if (ioctl(fd, VIDIOC_QBUF, &buffer) != 0 || !ok) {
            ok = false;
            break;
        }
    }
    return ok;
}

static bool run_session(unsigned session)
{
    static bool camera_stop_failed;
    if (camera_stop_failed) return false;

    void *pixels = allocate_preview_buffer();
    if (!pixels) {
        ESP_LOGW(TAG, "Could not allocate camera preview buffer");
        return false;
    }
    xSemaphoreTake(frame_lock, portMAX_DELAY);
    pending_frame.pixels = pixels;
    xSemaphoreGive(frame_lock);

    bool success = false;
    bool streaming = false;
    int fd = -1;
    ppa_client_handle_t ppa = NULL;
    const ppa_client_config_t ppa_config = { .oper_type = PPA_OPERATION_SRM };

    esp_err_t result = bsp_camera_start(NULL);
    if (result != ESP_OK) {
        ESP_LOGW(TAG, "Could not initialize camera (%s)", esp_err_to_name(result));
        goto cleanup;
    }
    if (atomic_load(&requested_session) != session) {
        success = true;
        goto cleanup;
    }
    fd = open(BSP_CAMERA_DEVICE, O_RDWR);
    if (fd < 0 || ppa_register_client(&ppa_config, &ppa) != ESP_OK) goto cleanup;
    success = capture_preview(session, fd, ppa, &streaming);

cleanup:
    if (!success) ESP_LOGW(TAG, "Camera preview ended with an error (errno %d)", errno);
    if (streaming) {
        int type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        camera_stop_failed = ioctl(fd, VIDIOC_STREAMOFF, &type) != 0 &&
                             ioctl(fd, VIDIOC_STREAMOFF, &type) != 0;
    }
    if (camera_stop_failed) {
        // The driver may still own DMA buffers after a failed STREAMOFF.
        ESP_LOGE(TAG, "Could not stop camera stream. Restart to use the camera again");
    } else {
        if (fd >= 0) close(fd);
        esp_video_deinit();
    }
    if (ppa) ppa_unregister_client(ppa);
    bsp_feature_enable(BSP_FEATURE_CAMERA, false);

    xSemaphoreTake(frame_lock, portMAX_DELAY);
    pending_frame.session = 0;
    pixels = pending_frame.pixels;
    pending_frame.pixels = NULL;
    xSemaphoreGive(frame_lock);
    free(pixels);
    return success && !camera_stop_failed;
}

static void capture_worker(void *argument)
{
    (void)argument;
    unsigned handled = 0;
    for (;;) {
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
        unsigned session = atomic_load(&requested_session);
        if (session == 0 || session == handled) continue;
        handled = session;
        atomic_store(&running_session, session);
        if (!run_session(session)) atomic_store(&failed_session, session);
        atomic_store(&running_session, 0);
    }
}

static void show_live_frame(lv_obj_t *canvas, bool show)
{
    lv_obj_t *container = lv_obj_get_parent(canvas);
    int32_t canvas_index = lv_obj_get_index(canvas);
    for (int32_t i = 0; i < canvas_index; i++) {
        lv_obj_set_hidden(lv_obj_get_child(container, i), show);
    }
    lv_obj_set_hidden(canvas, !show);
}

static bool display_is_landscape(lv_obj_t *canvas)
{
    lv_display_t *display = lv_obj_get_display(canvas);
    return lv_display_get_horizontal_resolution(display) > lv_display_get_vertical_resolution(display);
}

static void update_preview(lv_timer_t *timer)
{
    unsigned session = atomic_load(&requested_session);
    unsigned started = atomic_load(&dequeue_started);
    // esp_video's DQBUF waits indefinitely. Abort that wait if the sensor stops sending
    // frames or the screen closes, so the capture task can stop and close the device.
    if (started && (session != atomic_load(&running_session) ||
                    xTaskGetTickCount() - (started - 1) >= pdMS_TO_TICKS(FRAME_TIMEOUT_MS))) {
        xTaskAbortDelay(capture_task);
    }
    if (!session) {
        if (atomic_load(&running_session) == 0) lv_timer_pause(timer);
        return;
    }
    if (atomic_load(&failed_session) == session) {
        show_live_frame(active_canvas, false);
        lv_timer_pause(timer);
        return;
    }

    bool wide = display_is_landscape(active_canvas);
    atomic_store(&landscape, wide);
    if (xSemaphoreTake(frame_lock, 0) != pdTRUE) return;
    bool ready = pending_frame.session == session && pending_frame.landscape == wide;
    if (ready) {
        void *released = display_pixels;
        display_pixels = pending_frame.pixels;
        pending_frame.pixels = released;
        pending_frame.session = 0;
    }
    xSemaphoreGive(frame_lock);
    if (!ready) return;

    int width = wide ? LANDSCAPE_WIDTH : PORTRAIT_WIDTH;
    int height = wide ? LANDSCAPE_HEIGHT : PORTRAIT_HEIGHT;
    lv_canvas_set_buffer(active_canvas, display_pixels, width, height, LV_COLOR_FORMAT_RGB565);
    if (lv_obj_is_hidden(active_canvas)) show_live_frame(active_canvas, true);
}

static void set_preview_visible(bool visible)
{
    if (visible == (atomic_load(&requested_session) != 0)) return;
    if (active_canvas) show_live_frame(active_canvas, false);
    if (visible) {
        if (!display_pixels) display_pixels = allocate_preview_buffer();
        if (!display_pixels) {
            ESP_LOGW(TAG, "Could not allocate camera canvas buffer");
            return;
        }
        atomic_store(&landscape, display_is_landscape(active_canvas));
        atomic_store(&requested_session, ++request_serial);
        lv_timer_resume(preview_timer);
        xTaskNotifyGive(capture_task);
    } else {
        atomic_store(&requested_session, 0);
    }
}

static void lockscreen_changed(lv_observer_t *observer, lv_subject_t *subject)
{
    if (lv_observer_get_target(observer) == active_screen) {
        set_preview_visible(lv_subject_get_int(subject) == 0);
    }
}

static void camera_screen_event(lv_event_t *event)
{
    lv_obj_t *screen = lv_event_get_current_target_obj(event);
    lv_event_code_t code = lv_event_get_code(event);
    switch (code) {
    case LV_EVENT_SCREEN_LOADED:
        active_screen = screen;
        active_canvas = lv_event_get_user_data(event);
        set_preview_visible(lv_subject_get_int(sb_lockscreen_visible) == 0);
        break;
    case LV_EVENT_SCREEN_UNLOAD_START:
    case LV_EVENT_DELETE:
        if (screen == active_screen) {
            if (code == LV_EVENT_SCREEN_UNLOAD_START) {
                lv_obj_set_hidden(active_canvas, true);
                lv_image_set_src(active_canvas, NULL);
            }
            atomic_store(&requested_session, 0);
            active_screen = NULL;
            active_canvas = NULL;
            free(display_pixels);
            display_pixels = NULL;
        }
        break;
    default:
        break;
    }
}

static void attach_camera_preview(lv_obj_t *screen, lv_obj_t *preview)
{
    if (!capture_task) {
        frame_lock = xSemaphoreCreateMutex();
        preview_timer = lv_timer_create(update_preview, PREVIEW_PERIOD_MS, NULL);
        if (!frame_lock || !preview_timer ||
            xTaskCreate(capture_worker, "camera_preview", 4096, NULL, 4, &capture_task) != pdPASS) {
            ESP_LOGW(TAG, "Could not allocate camera preview resources");
            if (preview_timer) lv_timer_delete(preview_timer);
            if (frame_lock) vSemaphoreDelete(frame_lock);
            return;
        }
        lv_timer_pause(preview_timer);
    }

    lv_obj_t *canvas = lv_canvas_create(preview);
    if (!canvas) return;
    lv_obj_center(canvas);
    lv_obj_set_clickable(canvas, false);
    lv_obj_set_scrollable(canvas, false);
    lv_obj_set_hidden(canvas, true);
    lv_obj_add_event_cb(screen, camera_screen_event, LV_EVENT_SCREEN_LOADED, canvas);
    lv_obj_add_event_cb(screen, camera_screen_event, LV_EVENT_SCREEN_UNLOAD_START, NULL);
    lv_obj_add_event_cb(screen, camera_screen_event, LV_EVENT_DELETE, NULL);
    lv_subject_add_observer_obj(sb_lockscreen_visible, lockscreen_changed, screen, NULL);
}

void camera_preview_init(void)
{
    lumia_app_screens_set_camera_preview(attach_camera_preview);
}

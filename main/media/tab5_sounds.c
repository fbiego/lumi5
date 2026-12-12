#include "tab5_sounds.h"

#include <stdatomic.h>

#include "bsp/esp-bsp.h"
#include "custom/falling_keys/falling_keys.h"
#include "custom/keyboard/keyboard.h"
#include "custom/lockscreen/lockscreen.h"
#include "custom/notifications/notifications.h"
#include "driver/i2s_std.h"
#include "esp_codec_dev.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"
#include "freertos/task.h"

enum {
    SAMPLE_RATE = 48000,
    PCM_BLOCK_SAMPLES = 128,
    RAMPS_MS = 4,
    OUTPUT_VOLUME = 45,
    AUDIO_DMA_FRAMES = 480,
    SOUND_QUEUE_LENGTH = 6,
};

esp_err_t __real_i2s_new_channel(const i2s_chan_config_t *config,
                                i2s_chan_handle_t *tx, i2s_chan_handle_t *rx);

esp_err_t __wrap_i2s_new_channel(const i2s_chan_config_t *config,
                                i2s_chan_handle_t *tx, i2s_chan_handle_t *rx)
{
    if (config && config->id == CONFIG_BSP_I2S_NUM && tx && rx) {
        // The BSP supplies its own channel config for the onboard codec.
        // Six buffers of 480 frames cover about 65 ms at 44.1 kHz.
        i2s_chan_config_t audio_config = *config;
        audio_config.dma_frame_num = AUDIO_DMA_FRAMES;
        return __real_i2s_new_channel(&audio_config, tx, rx);
    }
    return __real_i2s_new_channel(config, tx, rx);
}

typedef struct {
    uint16_t frequency_hz;
    uint16_t duration_ms;
} note_t;

typedef struct {
    const note_t *notes;
    size_t count;
} sound_t;

static const note_t boot_notes[] = { {523, 90}, {659, 90}, {784, 110}, {1047, 180} };
static const note_t lock_notes[] = { {659, 60}, {392, 105} };
static const note_t unlock_notes[] = { {392, 65}, {659, 110} };
static const note_t key_notes[] = { {1350, 22} };
static const note_t notification_note = {880, 150};
static const note_t piano_notes[] = { {262, 110}, {330, 110}, {392, 110}, {523, 110} };

static const char *TAG = "tab5_sounds";
static esp_codec_dev_handle_t speaker;
static QueueHandle_t sound_queue;
static SemaphoreHandle_t speaker_lock;
static int media_volume;
static uint32_t media_sample_rate;
static uint8_t media_channels;
static int media_notification_frame;
static atomic_uint notifications_pending;

static bool take_notification(void)
{
    unsigned pending = atomic_load(&notifications_pending);
    while (pending) {
        if (atomic_compare_exchange_weak(&notifications_pending, &pending, pending - 1)) return true;
    }
    return false;
}

static void wake_sound_task(void)
{
    if (!sound_queue) return;
    sound_t wake = {0};
    xQueueSend(sound_queue, &wake, 0);
}

static int note_sample(uint16_t phase, int frame, int total, int ramp)
{
    int envelope = LV_MIN(ramp, LV_MIN(frame, total - frame - 1));
    int triangle = phase < 32768 ? 2 * (int)phase - 32768 : 98303 - 2 * (int)phase;
    return triangle * envelope / (4 * ramp);
}

static bool open_output(uint32_t rate, uint8_t channels, int volume)
{
    esp_codec_dev_sample_info_t format = {
        .sample_rate = rate,
        .channel = channels,
        .bits_per_sample = 16,
    };
    return esp_codec_dev_open(speaker, &format) == ESP_CODEC_DEV_OK &&
           esp_codec_dev_set_out_vol(speaker, volume) == ESP_CODEC_DEV_OK;
}

bool tab5_media_open(uint32_t rate, uint8_t channels)
{
    if (!speaker_lock) return false;
    xSemaphoreTake(speaker_lock, portMAX_DELAY);
    esp_codec_dev_close(speaker);
    if (open_output(rate, channels, 0)) {
        media_volume = -1;
        media_sample_rate = rate;
        media_channels = channels;
        media_notification_frame = -1;
        return true;
    }
    tab5_media_close();
    return false;
}

static bool mix_notification(void *pcm, size_t size, bool media_muted)
{
    if (media_notification_frame < 0) {
        if (!take_notification()) return false;
        media_notification_frame = 0;
    }

    int total = media_sample_rate * notification_note.duration_ms / 1000;
    int ramp = LV_MAX(1, media_sample_rate * RAMPS_MS / 1000);
    uint16_t step = (uint32_t)notification_note.frequency_hz * 65536 / media_sample_rate;
    int16_t *samples = pcm;
    size_t frames = size / (media_channels * sizeof(*samples));
    for (size_t i = 0; i < frames; i++) {
        int frame = media_notification_frame;
        int tone = frame < total ? note_sample((uint16_t)(step * (uint32_t)frame), frame, total, ramp) : 0;
        for (unsigned channel = 0; channel < media_channels; channel++) {
            int mixed = tone + (media_muted ? 0 : *samples);
            *samples++ = LV_CLAMP(INT16_MIN, mixed, INT16_MAX);
        }
        if (frame < total) media_notification_frame++;
        else if (!media_muted) break;
    }
    if (media_notification_frame >= total) media_notification_frame = -1;
    return true;
}

bool tab5_media_write(void *pcm, size_t size, int volume)
{
    bool playing_notification = mix_notification(pcm, size, volume == 0);
    if (playing_notification && volume == 0) volume = OUTPUT_VOLUME;
    if (media_volume != volume) {
        if (esp_codec_dev_set_out_vol(speaker, volume) != ESP_CODEC_DEV_OK ||
            esp_codec_dev_set_out_mute(speaker, volume == 0) != ESP_CODEC_DEV_OK) return false;
        media_volume = volume;
    }
    return esp_codec_dev_write(speaker, pcm, size) == ESP_CODEC_DEV_OK;
}

void tab5_media_close(void)
{
    esp_codec_dev_close(speaker);
    if (!open_output(SAMPLE_RATE, 1, OUTPUT_VOLUME) ||
        esp_codec_dev_set_out_mute(speaker, false) != ESP_CODEC_DEV_OK) {
        ESP_LOGW(TAG, "Could not restore the system sound format");
    }
    xSemaphoreGive(speaker_lock);
    if (atomic_load(&notifications_pending)) wake_sound_task();
}

static int play_note(note_t note)
{
    int16_t pcm[PCM_BLOCK_SAMPLES];
    uint16_t phase = 0;
    uint16_t step = (uint32_t)note.frequency_hz * 65536 / SAMPLE_RATE;
    int total = SAMPLE_RATE * note.duration_ms / 1000;
    int ramp = SAMPLE_RATE * RAMPS_MS / 1000;

    for (int first = 0; first < total; first += PCM_BLOCK_SAMPLES) {
        int count = LV_MIN(PCM_BLOCK_SAMPLES, total - first);
        for (int i = 0; i < count; i++) {
            int frame = first + i;
            pcm[i] = note_sample(phase, frame, total, ramp);
            phase += step;
        }
        int result = esp_codec_dev_write(speaker, pcm, count * sizeof(pcm[0]));
        if (result != ESP_CODEC_DEV_OK) return result;
    }
    return ESP_CODEC_DEV_OK;
}

static void sound_task(void *arg)
{
    (void)arg;
    sound_t sound;
    while (xQueueReceive(sound_queue, &sound, portMAX_DELAY) == pdTRUE) {
        if (xSemaphoreTake(speaker_lock, 0) != pdTRUE) continue;
        if (take_notification()) {
            int result = play_note(notification_note);
            if (result != ESP_CODEC_DEV_OK) ESP_LOGW(TAG, "Speaker write failed (%d)", result);
        }
        for (size_t i = 0; i < sound.count; i++) {
            int result = play_note(sound.notes[i]);
            if (result != ESP_CODEC_DEV_OK) {
                ESP_LOGW(TAG, "Speaker write failed (%d)", result);
                break;
            }
        }
        xSemaphoreGive(speaker_lock);
        if (atomic_load(&notifications_pending)) wake_sound_task();
    }
    vTaskDelete(NULL);
}

static void enqueue_sound(const note_t *notes, size_t count)
{
    if (!sound_queue) return;
    sound_t sound = { notes, count };
    xQueueSend(sound_queue, &sound, 0);
}

static void play_lock_sound(bool locked)
{
    if (locked) enqueue_sound(lock_notes, sizeof(lock_notes) / sizeof(lock_notes[0]));
    else enqueue_sound(unlock_notes, sizeof(unlock_notes) / sizeof(unlock_notes[0]));
}

static void play_notification_sound(void)
{
    unsigned pending = atomic_load(&notifications_pending);
    while (pending < SOUND_QUEUE_LENGTH) {
        if (atomic_compare_exchange_weak(&notifications_pending, &pending, pending + 1)) {
            wake_sound_task();
            return;
        }
    }
}

static void play_key_sound(void)
{
    enqueue_sound(key_notes, sizeof(key_notes) / sizeof(key_notes[0]));
}

static void play_piano_note(unsigned lane)
{
    if (lane < sizeof(piano_notes) / sizeof(piano_notes[0])) enqueue_sound(&piano_notes[lane], 1);
}

void tab5_sounds_play_boot(void)
{
    enqueue_sound(boot_notes, sizeof(boot_notes) / sizeof(boot_notes[0]));
}

esp_err_t tab5_sounds_start(void)
{
    speaker = bsp_audio_codec_speaker_init();
    if (!speaker) return ESP_FAIL;

    if (!open_output(SAMPLE_RATE, 1, OUTPUT_VOLUME)) {
        esp_codec_dev_close(speaker);
        esp_codec_dev_delete(speaker);
        bsp_feature_enable(BSP_FEATURE_SPEAKER, false);
        return ESP_FAIL;
    }

    speaker_lock = xSemaphoreCreateMutex();
    sound_queue = xQueueCreate(SOUND_QUEUE_LENGTH, sizeof(sound_t));
    if (!speaker_lock || !sound_queue ||
        xTaskCreate(sound_task, "tab5_sounds", 4096, NULL, 3, NULL) != pdPASS) {
        if (speaker_lock) vSemaphoreDelete(speaker_lock);
        speaker_lock = NULL;
        if (sound_queue) vQueueDelete(sound_queue);
        sound_queue = NULL;
        esp_codec_dev_close(speaker);
        esp_codec_dev_delete(speaker);
        bsp_feature_enable(BSP_FEATURE_SPEAKER, false);
        return ESP_ERR_NO_MEM;
    }

    lumia_keyboard_set_key_sound_handler(play_key_sound);
    lumia_falling_keys_set_note_handler(play_piano_note);
    lumia_lockscreen_set_sound_handler(play_lock_sound);
    lumia_notifications_set_sound_handler(play_notification_sound);
    return ESP_OK;
}

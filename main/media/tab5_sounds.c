#include "tab5_sounds.h"

#include "bsp/esp-bsp.h"
#include "custom/falling_keys/falling_keys.h"
#include "custom/keyboard/keyboard.h"
#include "custom/lockscreen/lockscreen.h"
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
static const note_t piano_notes[] = { {262, 110}, {330, 110}, {392, 110}, {523, 110} };

static const char *TAG = "tab5_sounds";
static esp_codec_dev_handle_t speaker;
static QueueHandle_t sound_queue;
static SemaphoreHandle_t speaker_lock;
static int media_volume;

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
        return true;
    }
    tab5_media_close();
    return false;
}

bool tab5_media_write(void *pcm, size_t size, int volume)
{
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
            int envelope = LV_MIN(ramp, LV_MIN(frame, total - frame - 1));
            int triangle = phase < 32768 ? 2 * (int)phase - 32768 : 98303 - 2 * (int)phase;
            pcm[i] = triangle * envelope / (4 * ramp);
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
        for (size_t i = 0; i < sound.count; i++) {
            int result = play_note(sound.notes[i]);
            if (result != ESP_CODEC_DEV_OK) {
                ESP_LOGW(TAG, "Speaker write failed (%d)", result);
                break;
            }
        }
        xSemaphoreGive(speaker_lock);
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
    sound_queue = xQueueCreate(6, sizeof(sound_t));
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
    return ESP_OK;
}

#pragma once

#include <stdbool.h>

enum { TAB5_RADIO_URL_SIZE = 256 };

typedef enum {
    TAB5_RADIO_STOPPED,
    TAB5_RADIO_CONNECTING,
    TAB5_RADIO_PLAYING,
    TAB5_RADIO_CONNECTION_FAILED,
    TAB5_RADIO_STREAM_ENDED,
    TAB5_RADIO_UNSUPPORTED,
    TAB5_RADIO_AUDIO_FAILED,
    TAB5_RADIO_NO_MEMORY,
    TAB5_RADIO_BUFFERING,
} tab5_radio_status_t;

/* Play and stop requests are issued by the UI task. */
bool tab5_radio_play(const char *url);
void tab5_radio_stop(void);
tab5_radio_status_t tab5_radio_status(void);
bool tab5_radio_valid_url(const char *url);

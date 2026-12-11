#pragma once

#include <stdint.h>

#define CHAT_RPC_REQUEST UINT32_C(0x4c350101)
#define CHAT_RPC_EVENT UINT32_C(0x4c350102)
#define CHAT_TEXT_BYTES 200
#define CHAT_CHANNEL 1

enum {
    CHAT_START = 1,
    CHAT_STOP,
    CHAT_SEND,
    CHAT_READY,
    CHAT_UNAVAILABLE,
    CHAT_SENT,
    CHAT_SEND_FAILED,
    CHAT_RECEIVED,
    CHAT_START_ON_WIFI,
};

/* Both sides send this header followed by the optional text bytes. */
typedef struct {
    uint8_t kind;
    uint8_t session;
    uint8_t sequence;
    uint8_t text[CHAT_TEXT_BYTES];
} chat_packet_t;

#define CHAT_HEADER_BYTES 3

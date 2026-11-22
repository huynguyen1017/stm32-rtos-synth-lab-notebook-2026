
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

#include "link_rx.h"

static int tests_passed = 0;
static int tests_failed = 0;

#define CHECK(condition, description)                 \
    do                                                \
    {                                                 \
        if (condition)                                \
        {                                             \
            printf("PASS: %s\n", description);         \
            tests_passed++;                           \
        }                                             \
        else                                          \
        {                                             \
            printf("FAIL: %s\n", description);         \
            tests_failed++;                           \
        }                                             \
    } while (0)

/* Feed an array of bytes into the decoder */
static int FeedBytes(
    LinkRxDecoder *decoder,
    const uint8_t *bytes,
    size_t length,
    LinkRxEvent *event)
{
    int decoded = 0;

    for (size_t i = 0; i < length; i++)
    {
        decoded += LinkRx_ProcessByte(
            decoder,
            bytes[i],
            event);
    }

    return decoded;
}

static void TestValidMessages(void)
{
    LinkRxDecoder decoder;
    LinkRxEvent event;

    LinkRx_Init(&decoder);

    const uint8_t note_on[] = {
        0xA5, PROTOCOL_NOTE_ON, 3, 2
    };

    CHECK(FeedBytes(&decoder, note_on, sizeof(note_on),
                    &event) == 1 &&
          event.type == PROTOCOL_NOTE_ON &&
          event.value == 3,
          "Valid NoteOn message");

    const uint8_t note_off[] = {
        0xA5, PROTOCOL_NOTE_OFF, 7, 5
    };

    CHECK(FeedBytes(&decoder, note_off, sizeof(note_off),
                    &event) == 1 &&
          event.type == PROTOCOL_NOTE_OFF &&
          event.value == 7,
          "Valid NoteOff message");

    const uint8_t heartbeat[] = {
        0xA5, PROTOCOL_HEARTBEAT, 0, 4
    };

    CHECK(FeedBytes(&decoder, heartbeat,
                    sizeof(heartbeat), &event) == 1 &&
          event.type == PROTOCOL_HEARTBEAT,
          "Valid Heartbeat message");

    CHECK(decoder.good_messages == 3 &&
          decoder.bad_messages == 0,
          "Valid message counters");
}

static void TestEmbeddedStartMarker(void)
{
    LinkRxDecoder decoder;
    LinkRxEvent event;

    LinkRx_Init(&decoder);

    /* 0xA5 is a valid Volume payload */
    const uint8_t volume_value_a5[] = {
        0xA5, PROTOCOL_VOLUME, 0xA5, 0xA6
    };

    CHECK(FeedBytes(&decoder, volume_value_a5,
                    sizeof(volume_value_a5), &event) == 1 &&
          event.value == 0xA5,
          "Start marker inside Volume value");

    /* 0xA5 is also a valid checksum */
    const uint8_t volume_checksum_a5[] = {
        0xA5, PROTOCOL_VOLUME, 0xA6, 0xA5
    };

    CHECK(FeedBytes(&decoder, volume_checksum_a5,
                    sizeof(volume_checksum_a5), &event) == 1 &&
          event.value == 0xA6,
          "Start marker inside checksum");

    CHECK(decoder.good_messages == 2 &&
          decoder.bad_messages == 0,
          "Embedded marker counters");
}

static void TestInvalidMessages(void)
{
    LinkRxDecoder decoder;
    LinkRxEvent event;

    LinkRx_Init(&decoder);

    const uint8_t invalid_note[] = {
        0xA5, PROTOCOL_NOTE_ON, 8, 9
    };

    CHECK(FeedBytes(&decoder, invalid_note,
                    sizeof(invalid_note), &event) == 0,
          "Reject invalid note index");

    const uint8_t invalid_heartbeat[] = {
        0xA5, PROTOCOL_HEARTBEAT, 1, 5
    };

    CHECK(FeedBytes(&decoder, invalid_heartbeat,
                    sizeof(invalid_heartbeat), &event) == 0,
          "Reject invalid Heartbeat payload");

    const uint8_t invalid_type[] = {
        0xA5, 9, 0, 9
    };

    CHECK(FeedBytes(&decoder, invalid_type,
                    sizeof(invalid_type), &event) == 0,
          "Reject unknown message type");

    const uint8_t invalid_checksum[] = {
        0xA5, PROTOCOL_VOLUME, 0x20, 0x00
    };

    CHECK(FeedBytes(&decoder, invalid_checksum,
                    sizeof(invalid_checksum), &event) == 0,
          "Reject invalid checksum");

    CHECK(decoder.good_messages == 0 &&
          decoder.bad_messages == 4,
          "Invalid message counters");
}

static void TestResynchronization(void)
{
    LinkRxDecoder decoder;
    LinkRxEvent event;

    LinkRx_Init(&decoder);

    const uint8_t leading_noise[] = {
        0x00, 0xFF, 0x55,
        0xA5, PROTOCOL_NOTE_ON, 2, 3
    };

    CHECK(FeedBytes(&decoder, leading_noise,
                    sizeof(leading_noise), &event) == 1 &&
          event.type == PROTOCOL_NOTE_ON &&
          event.value == 2,
          "Recover after leading noise");

    LinkRx_Init(&decoder);

    /* Corrupted packet followed by a valid packet */
    const uint8_t corrupted_stream[] = {
        0xA5, PROTOCOL_NOTE_ON, 0x00,
        0xA5, PROTOCOL_NOTE_OFF, 7, 5
    };

    CHECK(FeedBytes(&decoder, corrupted_stream,
                    sizeof(corrupted_stream), &event) == 1 &&
          event.type == PROTOCOL_NOTE_OFF &&
          event.value == 7,
          "Recover after missing checksum byte");

    CHECK(decoder.bad_messages == 1 &&
          decoder.good_messages == 1,
          "Resynchronization counters");

    LinkRx_Init(&decoder);

    /* Start marker appears inside a rejected candidate */
    const uint8_t overlapping_stream[] = {
        0xA5, PROTOCOL_NOTE_ON,
        0xA5, PROTOCOL_VOLUME, 0x22, 0x21
    };

    CHECK(FeedBytes(&decoder, overlapping_stream,
                    sizeof(overlapping_stream), &event) == 1 &&
          event.type == PROTOCOL_VOLUME &&
          event.value == 0x22,
          "Recover from overlapping start markers");
}

int main(void)
{
    printf("C8 - T26 UART Decoder Tests\n");
    printf("===========================\n\n");

    TestValidMessages();
    TestEmbeddedStartMarker();
    TestInvalidMessages();
    TestResynchronization();

    printf("\n===========================\n");
    printf("Passed: %d\n", tests_passed);
    printf("Failed: %d\n", tests_failed);

    return (tests_failed == 0) ? 0 : 1;
}


#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

#include "link_loss.h"

static int tests_passed = 0;
static int tests_failed = 0;

#define CHECK(condition, description)           \
    do                                          \
    {                                           \
        if (condition)                          \
        {                                       \
            printf("PASS: %s\n", description);   \
            tests_passed++;                     \
        }                                       \
        else                                    \
        {                                       \
            printf("FAIL: %s\n", description);   \
            tests_failed++;                     \
        }                                       \
    } while (0)

/* Test basic timeout detection */
static void TestTimeout(void)
{
    LinkLossState state;

    LinkLoss_Init(&state, 100U);

    CHECK(state.is_lost == 0U &&
          state.loss_count == 0U &&
          state.last_good_message_ms == 100U,
          "Initialization");

    CHECK(LinkLoss_Check(&state, 600U) ==
          LINK_LOSS_NO_CHANGE,
          "No link loss at exactly 500 ms");

    CHECK(LinkLoss_Check(&state, 601U) ==
          LINK_LOSS_DETECTED,
          "Detect link loss after 500 ms");

    CHECK(state.is_lost == 1U &&
          state.loss_count == 1U,
          "Set link-loss flag and increment counter");

    CHECK(LinkLoss_Check(&state, 1500U) ==
          LINK_LOSS_NO_CHANGE &&
          state.loss_count == 1U,
          "Do not repeatedly count the same link loss");
}

/* Test recovery and a second disconnection */
static void TestRecovery(void)
{
    LinkLossState state;

    LinkLoss_Init(&state, 0U);

    CHECK(LinkLoss_OnGoodMessage(&state, 400U) ==
          LINK_LOSS_NO_CHANGE,
          "Update timestamp on a good message");

    CHECK(LinkLoss_Check(&state, 899U) ==
          LINK_LOSS_NO_CHANGE,
          "Good message prevents premature timeout");

    CHECK(LinkLoss_Check(&state, 901U) ==
          LINK_LOSS_DETECTED,
          "Detect disconnection after last good message");

    CHECK(LinkLoss_OnGoodMessage(&state, 950U) ==
          LINK_LOSS_RECOVERED,
          "Automatically detect recovery");

    CHECK(state.is_lost == 0U &&
          state.last_good_message_ms == 950U,
          "Clear link-loss flag on recovery");

    CHECK(LinkLoss_OnGoodMessage(&state, 970U) ==
          LINK_LOSS_NO_CHANGE,
          "Do not repeatedly report recovery");

    CHECK(LinkLoss_Check(&state, 1470U) ==
          LINK_LOSS_NO_CHANGE,
          "Stay connected at timeout boundary");

    CHECK(LinkLoss_Check(&state, 1471U) ==
          LINK_LOSS_DETECTED &&
          state.loss_count == 2U,
          "Count a second independent link loss");
}

/* Test periodic heartbeats */
static void TestHeartbeat(void)
{
    LinkLossState state;

    LinkLoss_Init(&state, 0U);

    LinkLoss_OnGoodMessage(&state, 100U);
    LinkLoss_OnGoodMessage(&state, 200U);
    LinkLoss_OnGoodMessage(&state, 300U);

    CHECK(LinkLoss_Check(&state, 700U) ==
          LINK_LOSS_NO_CHANGE,
          "Periodic good messages keep link alive");

    CHECK(LinkLoss_Check(&state, 801U) ==
          LINK_LOSS_DETECTED,
          "Timeout after heartbeat messages stop");
}

/* Test the 32-bit millisecond counter wrapping around */
static void TestTimerWraparound(void)
{
    LinkLossState state;

    uint32_t start_time = UINT32_MAX - 100U;

    LinkLoss_Init(&state, start_time);

    CHECK(LinkLoss_Check(&state, start_time + 500U) ==
          LINK_LOSS_NO_CHANGE,
          "Handle timer wraparound at 500 ms");

    CHECK(LinkLoss_Check(&state, start_time + 501U) ==
          LINK_LOSS_DETECTED,
          "Detect timeout across timer wraparound");
}

/* Test null-pointer handling */
static void TestNullPointers(void)
{
    LinkLoss_Init(NULL, 0U);

    CHECK(LinkLoss_Check(NULL, 1000U) ==
          LINK_LOSS_NO_CHANGE,
          "Handle null state in timeout check");

    CHECK(LinkLoss_OnGoodMessage(NULL, 1000U) ==
          LINK_LOSS_NO_CHANGE,
          "Handle null state in recovery function");
}

int main(void)
{
    printf("C9 - T27 Link Loss and Recovery Tests\n");
    printf("====================================\n\n");

    TestTimeout();
    TestRecovery();
    TestHeartbeat();
    TestTimerWraparound();
    TestNullPointers();

    printf("\n====================================\n");
    printf("Passed: %d\n", tests_passed);
    printf("Failed: %d\n", tests_failed);

    return (tests_failed == 0) ? 0 : 1;
}

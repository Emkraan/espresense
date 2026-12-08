// Network-loss watchdog trip decision: the debounce, the reset on recovery, and the off switch.
#include <unity.h>

#include "../../main/NetWatchdog.h"

namespace {

constexpr uint32_t TIMEOUT = 15 * 12;  // 15 minutes of 5 s ticks

bool run(bool online, bool mqtt, uint32_t timeout, uint32_t &lost, int count) {
    bool last = false;
    for (int i = 0; i < count; i++) last = netWatchdogTick(online, mqtt, timeout, lost);
    return last;
}

void test_healthy_never_trips(void) {
    uint32_t lost = 0;
    TEST_ASSERT_FALSE(run(true, true, TIMEOUT, lost, 17280));
    TEST_ASSERT_EQUAL_UINT32(0, lost);
}

void test_wifi_loss_trips_at_timeout_not_before(void) {
    uint32_t lost = 0;
    TEST_ASSERT_FALSE(run(false, false, TIMEOUT, lost, TIMEOUT - 1));
    TEST_ASSERT_TRUE(netWatchdogTick(false, false, TIMEOUT, lost));
}

void test_mqtt_loss_alone_trips(void) {
    uint32_t lost = 0;
    TEST_ASSERT_TRUE(run(true, false, TIMEOUT, lost, TIMEOUT));
}

// A node that drops and recovers must never accumulate toward a reboot.
void test_recovery_resets_the_count(void) {
    uint32_t lost = 0;
    for (int round = 0; round < 50; round++) {
        TEST_ASSERT_FALSE(run(false, false, TIMEOUT, lost, TIMEOUT - 1));
        TEST_ASSERT_FALSE(netWatchdogTick(true, true, TIMEOUT, lost));
        TEST_ASSERT_EQUAL_UINT32(0, lost);
    }
}

void test_zero_timeout_is_off(void) {
    uint32_t lost = 0;
    TEST_ASSERT_FALSE(run(false, false, 0, lost, 100000));
    TEST_ASSERT_EQUAL_UINT32(0, lost);
}

}  // namespace

int main(int, char **) {
    UNITY_BEGIN();
    RUN_TEST(test_healthy_never_trips);
    RUN_TEST(test_wifi_loss_trips_at_timeout_not_before);
    RUN_TEST(test_mqtt_loss_alone_trips);
    RUN_TEST(test_recovery_resets_the_count);
    RUN_TEST(test_zero_timeout_is_off);
    return UNITY_END();
}

#include <Arduino.h>
#include <esp_sleep.h>

namespace {
constexpr uint64_t kSleepSeconds = 10;
RTC_DATA_ATTR uint32_t wakeCount = 0;
}  // namespace

void setup() {
  Serial.begin(115200);
  delay(1200);
  ++wakeCount;

  Serial.println("Deep-sleep lab");
  Serial.printf("RTC-retained wake count: %lu\n",
                static_cast<unsigned long>(wakeCount));
  Serial.printf("Wake cause code: %d\n", esp_sleep_get_wakeup_cause());
  Serial.printf("Sleeping for %llu seconds. The USB port will disappear briefly.\n",
                kSleepSeconds);

  esp_sleep_enable_timer_wakeup(kSleepSeconds * 1000000ULL);
  Serial.flush();
  delay(100);
  esp_deep_sleep_start();
}

void loop() {}

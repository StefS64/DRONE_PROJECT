#include <Arduino.h>

namespace {
struct Sample {
  uint32_t sequence;
  uint32_t timeMs;
  uint16_t adc;
};

QueueHandle_t sampleQueue = nullptr;

void samplerTask(void *) {
  uint32_t sequence = 0;
  for (;;) {
    const Sample sample{++sequence, millis(),
                        static_cast<uint16_t>(analogRead(D0))};
    // If the consumer falls behind, wait up to 20 ms rather than blocking forever.
    xQueueSend(sampleQueue, &sample, pdMS_TO_TICKS(20));
    vTaskDelay(pdMS_TO_TICKS(100));
  }
}

void loggerTask(void *) {
  Sample sample{};
  for (;;) {
    if (xQueueReceive(sampleQueue, &sample, portMAX_DELAY) == pdTRUE) {
      Serial.printf("sample=%lu  t=%lu ms  D0=%u  running_core=%d\n",
                    static_cast<unsigned long>(sample.sequence),
                    static_cast<unsigned long>(sample.timeMs), sample.adc,
                    xPortGetCoreID());
    }
  }
}
}  // namespace

void setup() {
  Serial.begin(115200);
  delay(1000);
  analogReadResolution(12);
  sampleQueue = xQueueCreate(8, sizeof(Sample));
  if (sampleQueue == nullptr) {
    Serial.println("Queue allocation failed.");
    return;
  }

  xTaskCreatePinnedToCore(samplerTask, "sampler", 3072, nullptr, 1, nullptr, 0);
  xTaskCreatePinnedToCore(loggerTask, "logger", 3072, nullptr, 1, nullptr, 1);
  Serial.println("FreeRTOS queue lab started: producer on core 0, consumer on core 1.");
}

void loop() {
  // Arduino loop() is itself a FreeRTOS task. Other tasks do the lab work.
  delay(1000);
}

#include <Arduino.h>

namespace {
constexpr uint8_t kAnalogPin = D0;
constexpr uint8_t kTouchPin = D1;
constexpr uint32_t kSamplePeriodMs = 100;
uint32_t lastSampleAt = 0;
uint8_t brightness = 0;
int8_t direction = 1;
}  // namespace

void setup() {
  Serial.begin(115200);
  delay(1000);
  analogReadResolution(12);
  analogSetPinAttenuation(kAnalogPin, ADC_11db);

  // Core 3.x LEDC API: attach a pin at 5 kHz with 8-bit resolution.
  if (!ledcAttach(LED_BUILTIN, 5000, 8)) {
    Serial.println("Could not attach PWM to the user LED.");
  }
  Serial.println("ADC + PWM + capacitive-touch lab");
  Serial.println("D0: 0..3.3 V analog input; D1: touch pad; LED: PWM output.");
}

void loop() {
  const uint32_t now = millis();
  if (now - lastSampleAt < kSamplePeriodMs) return;
  lastSampleAt = now;

  brightness = static_cast<uint8_t>(brightness + direction * 5);
  if (brightness >= 250) direction = -1;
  if (brightness <= 5) direction = 1;
  ledcWrite(LED_BUILTIN, 255 - brightness);  // Active-low LED.

  Serial.printf("adc=%4d  millivolts~%4lu  touch=%6lu  pwm=%3u\n",
                analogRead(kAnalogPin),
                static_cast<unsigned long>(analogReadMilliVolts(kAnalogPin)),
                static_cast<unsigned long>(touchRead(kTouchPin)), brightness);
}

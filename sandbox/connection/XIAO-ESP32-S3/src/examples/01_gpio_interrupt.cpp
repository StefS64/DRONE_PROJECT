#include <Arduino.h>

namespace {
constexpr uint8_t kButtonPin = D1;
constexpr uint32_t kDebounceMs = 40;

volatile uint32_t interruptCount = 0;
volatile bool edgeSeen = false;
uint32_t lastAcceptedAt = 0;

void ARDUINO_ISR_ATTR onButtonEdge() {
  interruptCount = interruptCount + 1;
  edgeSeen = true;
}
}  // namespace

void setup() {
  Serial.begin(115200);
  delay(1000);
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH);  // User LED is active-low.
  pinMode(kButtonPin, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(kButtonPin), onButtonEdge, FALLING);

  Serial.println("GPIO interrupt lab");
  Serial.println("Connect a momentary button between D1 and GND.");
}

void loop() {
  if (edgeSeen) {
    noInterrupts();
    edgeSeen = false;
    const uint32_t edges = interruptCount;
    interrupts();

    const uint32_t now = millis();
    if (now - lastAcceptedAt >= kDebounceMs) {
      lastAcceptedAt = now;
      const bool next = digitalRead(LED_BUILTIN) == LOW;
      digitalWrite(LED_BUILTIN, next ? HIGH : LOW);
      Serial.printf("Accepted press; ISR has seen %lu falling edge(s).\n",
                    static_cast<unsigned long>(edges));
    }
  }
  delay(1);
}

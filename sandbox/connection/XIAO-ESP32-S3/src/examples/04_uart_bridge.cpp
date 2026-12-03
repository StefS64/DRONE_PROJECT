#include <Arduino.h>

namespace {
constexpr uint32_t kBaud = 115200;
}  // namespace

void setup() {
  Serial.begin(kBaud);  // Native USB CDC.
  Serial1.begin(kBaud, SERIAL_8N1, RX, TX);  // D7=RX, D6=TX.
  delay(1000);
  Serial.println("USB <-> UART bridge");
  Serial.printf("D6/GPIO%u = TX, D7/GPIO%u = RX, %lu baud, 3.3 V logic.\n",
                TX, RX, static_cast<unsigned long>(kBaud));
}

void loop() {
  while (Serial.available()) Serial1.write(Serial.read());
  while (Serial1.available()) Serial.write(Serial1.read());
  delay(1);
}

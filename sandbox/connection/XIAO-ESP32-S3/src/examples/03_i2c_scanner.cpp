#include <Arduino.h>
#include <Wire.h>

void scanBus() {
  uint8_t count = 0;
  Serial.printf("Scanning SDA=D4/GPIO%u, SCL=D5/GPIO%u...\n", SDA, SCL);
  for (uint8_t address = 1; address < 127; ++address) {
    Wire.beginTransmission(address);
    const uint8_t status = Wire.endTransmission();
    if (status == 0) {
      Serial.printf("  device at 0x%02X\n", address);
      ++count;
    } else if (status == 4) {
      Serial.printf("  bus error at 0x%02X\n", address);
    }
  }
  Serial.printf("Found %u device(s).\n\n", count);
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Wire.begin(SDA, SCL, 100000);
  Serial.println("I2C scanner lab; use 3.3 V devices and a common ground.");
}

void loop() {
  scanBus();
  delay(5000);
}

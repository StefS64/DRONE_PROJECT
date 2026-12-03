#include <Arduino.h>
#include <Preferences.h>

namespace {
Preferences preferences;
uint32_t bootCount = 0;
}  // namespace

void setup() {
  Serial.begin(115200);
  delay(1000);

  if (!preferences.begin("course", false)) {
    Serial.println("Could not open NVS namespace.");
    return;
  }
  bootCount = preferences.getUInt("boots", 0) + 1;
  preferences.putUInt("boots", bootCount);
  preferences.end();

  Serial.printf("Persistent boot count: %lu\n",
                static_cast<unsigned long>(bootCount));
  Serial.println("Send 'clear' followed by newline to reset the counter.");
}

void loop() {
  if (!Serial.available()) return;
  String command = Serial.readStringUntil('\n');
  command.trim();
  command.toLowerCase();
  if (command == "clear") {
    preferences.begin("course", false);
    preferences.clear();
    preferences.end();
    Serial.println("Namespace cleared. Press RESET to verify.");
  } else {
    Serial.println("Unknown command. Send: clear");
  }
}

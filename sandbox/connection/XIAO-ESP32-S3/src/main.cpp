#include <Arduino.h>
#include <WiFi.h>
#include <Wire.h>
#include <esp_chip_info.h>
#include <esp_mac.h>
#include <esp_system.h>

namespace {
constexpr uint32_t kSerialBaud = 115200;
constexpr uint32_t kHeartbeatMs = 1000;
constexpr uint8_t kLedOn = LOW;   // The XIAO user LED is active-low.
constexpr uint8_t kLedOff = HIGH;

uint32_t lastHeartbeatAt = 0;
bool heartbeatEnabled = true;
bool ledState = false;

void setLed(bool on) {
  ledState = on;
  digitalWrite(LED_BUILTIN, on ? kLedOn : kLedOff);
}

const char *resetReasonName(esp_reset_reason_t reason) {
  switch (reason) {
    case ESP_RST_POWERON: return "power-on";
    case ESP_RST_EXT: return "external pin";
    case ESP_RST_SW: return "software";
    case ESP_RST_PANIC: return "exception/panic";
    case ESP_RST_INT_WDT: return "interrupt watchdog";
    case ESP_RST_TASK_WDT: return "task watchdog";
    case ESP_RST_WDT: return "other watchdog";
    case ESP_RST_DEEPSLEEP: return "deep-sleep wake";
    case ESP_RST_BROWNOUT: return "brownout";
    case ESP_RST_SDIO: return "SDIO";
    case ESP_RST_USB: return "USB peripheral";
    case ESP_RST_JTAG: return "JTAG";
    case ESP_RST_EFUSE: return "eFuse error";
    case ESP_RST_PWR_GLITCH: return "power glitch";
    case ESP_RST_CPU_LOCKUP: return "CPU lockup";
    default: return "unknown";
  }
}

void printSize(const char *label, uint32_t bytes) {
  Serial.printf("  %-15s %lu bytes (%.2f MiB)\n", label,
                static_cast<unsigned long>(bytes), bytes / 1048576.0);
}

void printInfo() {
  esp_chip_info_t chip{};
  esp_chip_info(&chip);

  uint8_t mac[6]{};
  esp_read_mac(mac, ESP_MAC_WIFI_STA);
  Serial.println("\n=== XIAO ESP32S3 live board report ===");
  Serial.printf("  Chip:           %s, revision %u, %u cores @ %lu MHz\n",
                ESP.getChipModel(), chip.revision, chip.cores,
                static_cast<unsigned long>(getCpuFrequencyMhz()));
  Serial.printf("  ESP-IDF:        %s\n", ESP.getSdkVersion());
  Serial.printf("  Features:       Wi-Fi%s%s\n",
                (chip.features & CHIP_FEATURE_BLE) ? ", BLE" : "",
                psramFound() ? ", 8 MB PSRAM" : "");
  printSize("Flash", ESP.getFlashChipSize());
  printSize("PSRAM", ESP.getPsramSize());
  printSize("Free heap", ESP.getFreeHeap());
  printSize("Free PSRAM", ESP.getFreePsram());
  Serial.printf("  Wi-Fi STA MAC:  %02X:%02X:%02X:%02X:%02X:%02X\n",
                mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
  Serial.printf("  Reset reason:   %s (%d)\n", resetReasonName(esp_reset_reason()),
                esp_reset_reason());
  Serial.printf("  Uptime:         %lu ms\n\n", static_cast<unsigned long>(millis()));
}

void printPins() {
  Serial.println("\nXIAO labels -> ESP32-S3 GPIO / common role");
  Serial.println("  D0  -> GPIO1   ADC, touch");
  Serial.println("  D1  -> GPIO2   ADC, touch");
  Serial.println("  D2  -> GPIO3   ADC, touch, strapping pin");
  Serial.println("  D3  -> GPIO4   ADC, touch");
  Serial.println("  D4  -> GPIO5   SDA, ADC, touch");
  Serial.println("  D5  -> GPIO6   SCL, ADC, touch");
  Serial.println("  D6  -> GPIO43  UART TX");
  Serial.println("  D7  -> GPIO44  UART RX");
  Serial.println("  D8  -> GPIO7   SPI SCK, ADC, touch");
  Serial.println("  D9  -> GPIO8   SPI MISO, ADC, touch");
  Serial.println("  D10 -> GPIO9   SPI MOSI, ADC, touch");
  Serial.println("  LED -> GPIO21  active-low user LED");
  Serial.println("All GPIO signals are 3.3 V only; they are not 5 V tolerant.\n");
}

void scanI2c() {
  Serial.printf("\nScanning I2C on SDA=D4/GPIO%u, SCL=D5/GPIO%u...\n", SDA, SCL);
  uint8_t found = 0;
  for (uint8_t address = 1; address < 127; ++address) {
    Wire.beginTransmission(address);
    const uint8_t error = Wire.endTransmission();
    if (error == 0) {
      Serial.printf("  found device at 0x%02X\n", address);
      ++found;
    } else if (error == 4) {
      Serial.printf("  unknown bus error at 0x%02X\n", address);
    }
  }
  Serial.printf("Scan complete: %u device(s).\n\n", found);
}

const char *authName(wifi_auth_mode_t auth) {
  switch (auth) {
    case WIFI_AUTH_OPEN: return "open";
    case WIFI_AUTH_WEP: return "WEP";
    case WIFI_AUTH_WPA_PSK: return "WPA";
    case WIFI_AUTH_WPA2_PSK: return "WPA2";
    case WIFI_AUTH_WPA_WPA2_PSK: return "WPA/WPA2";
    case WIFI_AUTH_WPA3_PSK: return "WPA3";
    case WIFI_AUTH_WPA2_WPA3_PSK: return "WPA2/WPA3";
    default: return "other";
  }
}

void scanWifi() {
  Serial.println("\nScanning 2.4 GHz Wi-Fi channels (this can take a few seconds)...");
  WiFi.mode(WIFI_STA);
  WiFi.disconnect(false, true);
  const int count = WiFi.scanNetworks(false, true);
  if (count < 0) {
    Serial.printf("Wi-Fi scan failed: %d\n\n", count);
    return;
  }
  Serial.printf("Found %d network(s):\n", count);
  for (int i = 0; i < count; ++i) {
    Serial.printf("  %2d  ch %-2ld  %4ld dBm  %-9s  %s\n", i + 1,
                  static_cast<long>(WiFi.channel(i)),
                  static_cast<long>(WiFi.RSSI(i)), authName(WiFi.encryptionType(i)),
                  WiFi.SSID(i).c_str());
  }
  WiFi.scanDelete();
  WiFi.mode(WIFI_OFF);
  Serial.println();
}

void sampleInputs() {
  analogReadResolution(12);
  const int raw = analogRead(D0);
  const uint32_t millivolts = analogReadMilliVolts(D0);
  const touch_value_t touch = touchRead(D1);
  Serial.printf("D0/GPIO1 ADC: raw=%d/4095, calibrated~%lu mV\n", raw,
                static_cast<unsigned long>(millivolts));
  Serial.printf("D1/GPIO2 touch raw: %lu (compare untouched vs touched)\n\n",
                static_cast<unsigned long>(touch));
}

void printHelp() {
  Serial.println("Commands (send with newline):");
  Serial.println("  help       show this list");
  Serial.println("  info       chip, memory, reset, and uptime report");
  Serial.println("  pins       XIAO-to-GPIO map and electrical warning");
  Serial.println("  led on     turn the user LED on and stop heartbeat");
  Serial.println("  led off    turn the user LED off and stop heartbeat");
  Serial.println("  heartbeat  resume the one-second LED heartbeat");
  Serial.println("  inputs     sample D0 ADC and D1 capacitive touch");
  Serial.println("  i2c        scan the D4/D5 I2C bus");
  Serial.println("  wifi       scan nearby 2.4 GHz networks; does not connect");
  Serial.println("  reboot     software-reset the board");
  Serial.println();
}

void handleCommand(String command) {
  command.trim();
  command.toLowerCase();
  if (command.isEmpty()) return;

  if (command == "help" || command == "?") {
    printHelp();
  } else if (command == "info") {
    printInfo();
  } else if (command == "pins") {
    printPins();
  } else if (command == "led on") {
    heartbeatEnabled = false;
    setLed(true);
    Serial.println("LED on.");
  } else if (command == "led off") {
    heartbeatEnabled = false;
    setLed(false);
    Serial.println("LED off.");
  } else if (command == "heartbeat") {
    heartbeatEnabled = true;
    Serial.println("Heartbeat enabled.");
  } else if (command == "inputs") {
    sampleInputs();
  } else if (command == "i2c") {
    scanI2c();
  } else if (command == "wifi") {
    scanWifi();
  } else if (command == "reboot") {
    Serial.println("Rebooting...");
    Serial.flush();
    ESP.restart();
  } else {
    Serial.printf("Unknown command: '%s'. Type 'help'.\n", command.c_str());
  }
}
}  // namespace

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  setLed(false);
  Wire.begin(SDA, SCL);

  Serial.begin(kSerialBaud);
  Serial.setTimeout(50);
  delay(1200);

  Serial.println("\nXIAO ESP32S3 Course Console");
  printInfo();
  printHelp();
}

void loop() {
  if (Serial.available()) {
    handleCommand(Serial.readStringUntil('\n'));
  }

  const uint32_t now = millis();
  if (heartbeatEnabled && now - lastHeartbeatAt >= kHeartbeatMs) {
    lastHeartbeatAt = now;
    setLed(!ledState);
  }
  delay(1);
}


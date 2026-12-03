#include <Arduino.h>
#include <WiFi.h>

namespace {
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
}  // namespace

void setup() {
  Serial.begin(115200);
  delay(1000);
  WiFi.mode(WIFI_STA);
  WiFi.disconnect(false, true);
  Serial.println("Wi-Fi scanner lab (2.4 GHz only; no network connection).\n");
}

void loop() {
  const int count = WiFi.scanNetworks(false, true);
  Serial.printf("Found %d network(s):\n", count);
  for (int i = 0; i < count; ++i) {
    Serial.printf("%2d  ch %-2ld  %4ld dBm  %-9s  %s\n", i + 1,
                  static_cast<long>(WiFi.channel(i)),
                  static_cast<long>(WiFi.RSSI(i)), authName(WiFi.encryptionType(i)),
                  WiFi.SSID(i).c_str());
  }
  WiFi.scanDelete();
  Serial.println("\nRescanning in 10 seconds...\n");
  delay(10000);
}

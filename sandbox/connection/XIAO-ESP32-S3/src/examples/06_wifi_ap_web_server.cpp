#include <Arduino.h>
#include <WebServer.h>
#include <WiFi.h>

namespace {
constexpr char kSsid[] = "XIAO-Course";
constexpr char kPassword[] = "learn-esp32";  // WPA2 requires at least 8 chars.
WebServer server(80);
bool ledOn = false;

void applyLed() {
  digitalWrite(LED_BUILTIN, ledOn ? LOW : HIGH);  // Active-low.
}

String page() {
  String html =
      "<!doctype html><meta name='viewport' content='width=device-width'>"
      "<style>body{font:20px system-ui;max-width:36rem;margin:3rem auto;"
      "padding:0 1rem}button{font-size:1rem;padding:.8rem;margin:.3rem}</style>"
      "<h1>XIAO ESP32S3</h1><p>Uptime: ";
  html += String(millis() / 1000);
  html += " s</p><p>LED: <strong>";
  html += ledOn ? "ON" : "OFF";
  html += "</strong></p><form method='post' action='/led'>"
          "<button name='state' value='on'>On</button>"
          "<button name='state' value='off'>Off</button></form>";
  return html;
}

void handleLed() {
  if (server.hasArg("state")) ledOn = server.arg("state") == "on";
  applyLed();
  server.sendHeader("Location", "/");
  server.send(303);
}
}  // namespace

void setup() {
  Serial.begin(115200);
  delay(1000);
  pinMode(LED_BUILTIN, OUTPUT);
  applyLed();

  WiFi.mode(WIFI_AP);
  if (!WiFi.softAP(kSsid, kPassword)) {
    Serial.println("Could not start access point.");
    return;
  }

  server.on("/", HTTP_GET, [] { server.send(200, "text/html", page()); });
  server.on("/led", HTTP_POST, handleLed);
  server.onNotFound([] { server.send(404, "text/plain", "Not found\n"); });
  server.begin();

  Serial.printf("Join Wi-Fi '%s' with password '%s'.\n", kSsid, kPassword);
  Serial.printf("Then open http://%s/\n", WiFi.softAPIP().toString().c_str());
}

void loop() {
  server.handleClient();
  delay(2);
}

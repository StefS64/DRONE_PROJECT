#include <Arduino.h>
#include <esp_camera.h>

namespace {
camera_config_t cameraConfig() {
  camera_config_t config{};
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = 15;
  config.pin_d1 = 17;
  config.pin_d2 = 18;
  config.pin_d3 = 16;
  config.pin_d4 = 14;
  config.pin_d5 = 12;
  config.pin_d6 = 11;
  config.pin_d7 = 48;
  config.pin_xclk = 10;
  config.pin_pclk = 13;
  config.pin_vsync = 38;
  config.pin_href = 47;
  config.pin_sccb_sda = 40;
  config.pin_sccb_scl = 39;
  config.pin_pwdn = -1;
  config.pin_reset = -1;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;
  config.frame_size = FRAMESIZE_VGA;
  config.jpeg_quality = 12;
  config.fb_count = psramFound() ? 2 : 1;
  config.fb_location = psramFound() ? CAMERA_FB_IN_PSRAM : CAMERA_FB_IN_DRAM;
  config.grab_mode = CAMERA_GRAB_LATEST;
  return config;
}
}  // namespace

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("XIAO ESP32S3 Sense camera capture lab");

  camera_config_t config = cameraConfig();
  const esp_err_t error = esp_camera_init(&config);
  if (error != ESP_OK) {
    Serial.printf("Camera init failed: 0x%x. Is the Sense board/camera attached?\n",
                  error);
    return;
  }

  sensor_t *sensor = esp_camera_sensor_get();
  Serial.printf("Camera PID: 0x%02X; PSRAM: %s\n", sensor->id.PID,
                psramFound() ? "yes" : "no");
  Serial.println("Capturing one VGA JPEG per second...");
}

void loop() {
  camera_fb_t *frame = esp_camera_fb_get();
  if (frame == nullptr) {
    Serial.println("Capture failed.");
  } else {
    Serial.printf("JPEG: %ux%u, %u bytes, timestamp=%lld us\n",
                  frame->width, frame->height, frame->len,
                  static_cast<long long>(frame->timestamp.tv_sec) * 1000000LL +
                      frame->timestamp.tv_usec);
    esp_camera_fb_return(frame);
  }
  delay(1000);
}

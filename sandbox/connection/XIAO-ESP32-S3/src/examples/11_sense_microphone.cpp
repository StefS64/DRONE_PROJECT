#include <Arduino.h>
#include <ESP_I2S.h>
#include <math.h>

namespace {
constexpr int kPdmClockPin = 42;
constexpr int kPdmDataPin = 41;
constexpr uint32_t kSampleRate = 16000;
constexpr size_t kBlockSamples = 256;
I2SClass microphone;
int16_t samples[kBlockSamples];
}  // namespace

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("XIAO ESP32S3 Sense PDM microphone lab");

  microphone.setPinsPdmRx(kPdmClockPin, kPdmDataPin);
  if (!microphone.begin(I2S_MODE_PDM_RX, kSampleRate,
                        I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_MONO)) {
    Serial.println("Microphone initialization failed. Is the Sense board attached?");
    while (true) delay(1000);
  }
}

void loop() {
  const size_t bytesWanted = sizeof(samples);
  const size_t bytesRead = microphone.readBytes(
      reinterpret_cast<char *>(samples), bytesWanted);
  if (bytesRead == 0) return;

  const size_t count = bytesRead / sizeof(samples[0]);
  int16_t minimum = INT16_MAX;
  int16_t maximum = INT16_MIN;
  double sumSquares = 0;
  for (size_t i = 0; i < count; ++i) {
    minimum = min(minimum, samples[i]);
    maximum = max(maximum, samples[i]);
    const double value = samples[i];
    sumSquares += value * value;
  }
  const double rms = sqrt(sumSquares / count);
  Serial.printf("min=%6d  max=%6d  peak-to-peak=%5d  rms=%7.1f\n",
                minimum, maximum, maximum - minimum, rms);
}

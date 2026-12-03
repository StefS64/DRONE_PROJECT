#include <Arduino.h>
#include <FS.h>
#include <SD.h>
#include <SPI.h>

namespace {
constexpr uint8_t kChipSelect = 21;
constexpr char kPath[] = "/course.txt";
}  // namespace

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("XIAO ESP32S3 Sense microSD lab");

  SPI.begin(SCK, MISO, MOSI, kChipSelect);
  if (!SD.begin(kChipSelect, SPI, 20000000)) {
    Serial.println("Mount failed. Insert a FAT32 card in the Sense expansion board.");
    return;
  }

  const uint64_t cardMiB = SD.cardSize() / (1024ULL * 1024ULL);
  Serial.printf("Card size: %llu MiB\n", cardMiB);

  File file = SD.open(kPath, FILE_APPEND);
  if (!file) {
    Serial.printf("Could not open %s.\n", kPath);
    return;
  }
  file.printf("Boot at %lu ms; free heap %lu bytes\n",
              static_cast<unsigned long>(millis()),
              static_cast<unsigned long>(ESP.getFreeHeap()));
  file.close();

  file = SD.open(kPath, FILE_READ);
  Serial.printf("Contents of %s:\n", kPath);
  while (file && file.available()) Serial.write(file.read());
  file.close();

  Serial.printf("Used: %llu KiB / %llu KiB\n", SD.usedBytes() / 1024ULL,
                SD.totalBytes() / 1024ULL);
}

void loop() { delay(1000); }

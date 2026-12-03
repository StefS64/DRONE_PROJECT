#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>

namespace {
constexpr char kServiceUuid[] = "6E400001-B5A3-F393-E0A9-E50E24DCCA9E";
constexpr char kRxUuid[] = "6E400002-B5A3-F393-E0A9-E50E24DCCA9E";
constexpr char kTxUuid[] = "6E400003-B5A3-F393-E0A9-E50E24DCCA9E";

BLEServer *bleServer = nullptr;
BLECharacteristic *txCharacteristic = nullptr;
bool connected = false;
bool wasConnected = false;

class ServerCallbacks final : public BLEServerCallbacks {
  void onConnect(BLEServer *) override {
    connected = true;
    Serial.println("BLE client connected.");
  }
  void onDisconnect(BLEServer *) override {
    connected = false;
    Serial.println("BLE client disconnected.");
  }
};

class RxCallbacks final : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *characteristic) override {
    const String value = characteristic->getValue();
    Serial.print("BLE -> USB: ");
    Serial.println(value);
  }
};
}  // namespace

void setup() {
  Serial.begin(115200);
  delay(1000);

  BLEDevice::init("XIAO-BLE-UART");
  bleServer = BLEDevice::createServer();
  bleServer->setCallbacks(new ServerCallbacks());

  BLEService *service = bleServer->createService(kServiceUuid);
  txCharacteristic = service->createCharacteristic(
      kTxUuid, BLECharacteristic::PROPERTY_NOTIFY);

  BLECharacteristic *rxCharacteristic = service->createCharacteristic(
      kRxUuid, BLECharacteristic::PROPERTY_WRITE);
  rxCharacteristic->setCallbacks(new RxCallbacks());
  service->start();

  BLEAdvertising *advertising = BLEDevice::getAdvertising();
  advertising->addServiceUUID(kServiceUuid);
  advertising->setScanResponse(true);
  BLEDevice::startAdvertising();
  Serial.println("Advertising as XIAO-BLE-UART.");
  Serial.println("Use a BLE UART app; USB lines are sent as notifications.");
}

void loop() {
  if (connected && Serial.available()) {
    String line = Serial.readStringUntil('\n');
    line.trim();
    if (!line.isEmpty()) {
      txCharacteristic->setValue(line.c_str());
      txCharacteristic->notify();
    }
  }

  if (!connected && wasConnected) {
    delay(300);
    bleServer->startAdvertising();
  }
  wasConnected = connected;
  delay(5);
}

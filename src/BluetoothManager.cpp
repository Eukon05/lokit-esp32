#include <BluetoothManager.hpp>
#include <PrefKeys.hpp>
#include <PrefCallback.hpp>
#include <FailMode.hpp>

void BluetoothManager::initBLE(){
    BLEDevice::init("LOKIT-READER");

    bleServer = BLEDevice::createServer();
    bleWifiService = bleServer->createService(WIFI_SERVICE_UUID);

    bleWifiSsidChar = bleWifiService->createCharacteristic(
        WIFI_SSID_CHARACTERISTIC_UUID,
        BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE);

    bleWifiPassChar = bleWifiService->createCharacteristic(
        WIFI_PASS_CHARACTERISTIC_UUID,
        BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE);

    bleWifiSsidChar->setValue("SSID HERE");
    bleWifiPassChar->setValue("PASS HERE");

    bleWifiSsidChar->setCallbacks(new PrefCallback(prefs, WIFI_SSID_KEY));
    bleWifiPassChar->setCallbacks(new PrefCallback(prefs, WIFI_PASS_KEY));

    bleWifiService->start();

    bleLokitService = bleServer->createService(LOKIT_SERVICE_UUID);

    bleServerUrlChar = bleLokitService->createCharacteristic(
        LOKIT_SERVER_URL_CHARACTERISTIC_UUID,
        BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE);

    bleTokenChar = bleLokitService->createCharacteristic(
        LOKIT_TOKEN_CHARACTERISTIC_UUID,
        BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE);

    bleServerHttpPortChar = bleLokitService->createCharacteristic(
        LOKIT_SERVER_HTTP_PORT_CHARACTERISTIC_UUID,
        BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE);

    bleServerMqttPortChar = bleLokitService->createCharacteristic(
        LOKIT_SERVER_MQTT_PORT_CHARACTERISTIC_UUID,
        BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE);

    bleServerUrlChar->setValue("LOKIT SERVER URL HERE");
    bleTokenChar->setValue("LOKIT TOKEN HERE");

    bleServerHttpPortChar->setValue("LOKIT SERVER HTTP PORT HERE");
    bleServerMqttPortChar->setValue("LOKIT SERVER MQTT PORT HERE");

    bleDeviceService = bleServer->createService(DEVICE_SERVICE_UUID);

    bleFailModeChar = bleDeviceService->createCharacteristic(
        DEVICE_FAIL_MODE_CHARACTERISTIC_UUID,
        BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE);

    bleFailModeChar->setValue("FAIL MODE (0 or 1) HERE");

    bleServerUrlChar->setCallbacks(new PrefCallback(prefs, LOKIT_SERVER_KEY));
    bleTokenChar->setCallbacks(new PrefCallback(prefs, LOKIT_TOKEN_KEY));

    bleServerHttpPortChar->setCallbacks(new PrefCallback(prefs, LOKIT_SERVER_HTTP_PORT_KEY, true));
    bleServerMqttPortChar->setCallbacks(new PrefCallback(prefs, LOKIT_SERVER_MQTT_PORT_KEY, true));
    bleFailModeChar->setCallbacks(new PrefCallback(prefs, READER_FAIL_MODE_KEY, true, true));

    bleLokitService->start();
    bleDeviceService->start();

    bleAdv = BLEDevice::getAdvertising();

    bleAdv->addServiceUUID(WIFI_SERVICE_UUID);
    bleAdv->addServiceUUID(LOKIT_SERVICE_UUID);
    bleAdv->addServiceUUID(DEVICE_SERVICE_UUID);

    bleAdv->setScanResponse(true);
    bleAdv->setMinPreferred(0x06);
    bleAdv->setMinPreferred(0x12);
}

void BluetoothManager::startProv(){
    if (!bleAdv || !bleServer) {
        Serial.println("BLE not initialized; cannot start advertising");
        return;
    }

    if (provInProgress) {
        return;
    }

    provInProgress = true;
    BLEDevice::startAdvertising();
}

void BluetoothManager::stopProv(){
    if (!bleAdv || !bleServer) {
        Serial.println("BLE not initialized; nothing to stop");
        return;
    }

    provInProgress = false;
    BLEDevice::stopAdvertising();

    if (bleServer->getConnectedCount() > 0) {
        bleServer->disconnect(bleServer->getConnId());
    }
}

bool BluetoothManager::isProvInProgress(){
    return provInProgress;
}
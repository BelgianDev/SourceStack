#include <M5Unified.h>

#include "SystemCore.h"
#include "network/MQTTManager.h"
#include "network/WiFiManager.h"
#include "peripheral/sensor/DHT11Sensor.h"
#include "peripheral/sensor/LDRSensor.h"
#include "peripheral/sensor/MQ7Sensor.h"
#include "peripheral/sensor/NTCSensor.h"

MQTTManager mqttManager = MQTTManager(WiFiManager::client());

DHT11Sensor dht;
NTCSensor ntc;
MQ7Sensor mq7;
LDRSensor ldr;

Sensor* sensors[] = {
    &dht, &ntc, &mq7, &ldr
};

bool readSensorFlag = false;
hw_timer_t

void setup() {
    M5.begin();
    M5.Lcd.setTextSize(1);

    SystemCore::serviceLog("Initializing core systems");
    SystemCore::serviceLogStatus(true);

    bool allSensorsSuccess = true;
    for (Sensor* sensor : sensors) {
        SystemCore::serviceLog("Initializing sensor " + sensor->name());
        bool success = sensor->initialize();
        SystemCore::serviceLogStatus(success);

        if (!success)
            allSensorsSuccess = false;
    }

    /*
    if (!allSensorsSuccess) {
        SystemCore::warnLog("Failed to initialize all sensors!");
        SystemCore::halt(); // Will never return
    }*/

    WiFiManager::init();
    mqttManager.init();
}

void loop() {
    delay(5000);

    if (!WiFiManager::update()) {
        SystemCore::warnLog("No network connection, skipping MQTT update!");
        return;
    }
}
#include <FastLED.h>

#include "SystemCore.h"
#include "network/MQTTManager.h"
#include "network/WiFiManager.h"
#include "peripheral/sensor/DHT11Sensor.h"
#include "peripheral/sensor/LDRSensor.h"
#include "peripheral/sensor/MQ7Sensor.h"
#include "peripheral/sensor/NTCSensor.h"

#define UPDATE_SECONDS 5

MQTTManager mqttManager = MQTTManager(WiFiManager::client());

DHT11Sensor dht;
NTCSensor ntc;
MQ7Sensor mq7;
LDRSensor ldr;

Sensor* sensors[] = {
    &dht, &ntc, &mq7, &ldr
};

bool readSensorFlag = false;

hw_timer_t *timer = nullptr;

void IRAM_ATTR onTimerInterrupt() {
    readSensorFlag = true;
}

void setup() {
    M5.begin();
    M5.Speaker.begin();
    M5.Lcd.setTextSize(1);

    timer = timerBegin(0, 80, true);
    timerAttachInterrupt(timer, &onTimerInterrupt, true);
    timerAlarmWrite(timer, UPDATE_SECONDS * 1000000, true);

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

    if (!allSensorsSuccess) {
        SystemCore::warnLog("Failed to initialize all sensors!");
        SystemCore::halt(); // Le code bloque ici
    }
    

    WiFiManager::init();
    mqttManager.init();

    timerAlarmEnable(timer); // On active l'interruption
}

void loop() {
    WiFiManager::update();
    mqttManager.update();

    if (!readSensorFlag && mqttManager.connected())
        return;

    readSensorFlag = false;
    SensorData data{};

    for (Sensor* sensor : sensors) {
        sensor->pull(data);
    }

    mqttManager.publish(data);
    if (data.CO2Presence > 900)
        M5.Speaker.tone(1000, LONG_MAX);
    else
        M5.Speaker.stop();
}

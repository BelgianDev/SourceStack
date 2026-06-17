//
// Created by raftdev on 25/05/26.
//

#include "MQTTManager.h"

#include <MQTT.h>
#include <ArduinoJson.h>

#include "M5Unified.hpp"
#include "SystemCore.h"

#define MAX_ATTEMPTS 10
#define CHECK_DELAY 1000

// Injected at build time
#define MQTT_ADDRESS MQTT_ADDRESS_BUILD
#define MQTT_PORT MQTT_PORT_BUILD
#define MQTT_TOPIC MQTT_TOPIC_BUILD

unsigned long lastConnectionCheck = 0;

MQTTManager::MQTTManager(WiFiClient netClient) {
    this->netClient = netClient;
}

String encode(SensorData data) {
    JsonDocument document;

    document["humidity"] = data.humidity;
    document["temperatureDHT11"] = data.temperatureDHT11;
    document["temperatureNTC"] = data.temperatureNTC;
    document["light"] = data.light;
    document["CO2"] = data.CO2Presence;

    String json;
    serializeJson(document, json);

    return json;
}

bool MQTTManager::init() {
    if (this->mqttClient.connected())
        return true;

    return this->connect();
}

bool MQTTManager::update() {
    this->mqttClient.loop();

    if (millis() - lastConnectionCheck < CHECK_DELAY)
        return true;

    lastConnectionCheck = millis();
    if (this->mqttClient.connected())
        return true;

    SystemCore::warnLog("Disconnected from the MQTT server, attempting reconnect.");

    bool connected = this->connect();
    if (!connected)
        SystemCore::warnLog("Failed to re-establish connection with the MQTT server.");

    return connected;
}

bool MQTTManager::connect() {
    this->mqttClient.begin(MQTT_ADDRESS, MQTT_PORT, netClient);
    this->mqttClient.connect("SourceStack");

    M5.Lcd.printf("Connecting to MQTT Server %s:%d...", MQTT_ADDRESS, MQTT_PORT);

    int attempt = 0;
    while (!this->mqttClient.connected() && attempt < MAX_ATTEMPTS) {
        delay(1000);
        attempt++;
        M5.Lcd.print(".");
    }

    bool connected = this->mqttClient.connected();
    SystemCore::serviceLogStatus(connected);
    return connected;
}

bool MQTTManager::connected() {
    return this->mqttClient.connected();
}

void MQTTManager::publish(SensorData data) {
    String json = encode(data);
    this->mqttClient.publish(MQTT_TOPIC, json);
}



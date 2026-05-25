//
// Created by raftdev on 25/05/26.
//

#ifndef SOURCESTACK_MQTTMANAGER_H
#define SOURCESTACK_MQTTMANAGER_H

#include <WiFiClient.h>
#include <MQTT.h>

#include "peripheral/Sensor.h"

class MQTTManager {
public:
    MQTTManager(WiFiClient netClient);

    bool init();
    bool update();
    bool connected();

    // TODO: Take the sensor data as param
    void publish(SensorData data);

private:
    WiFiClient netClient;
    MQTTClient mqttClient;

    bool connect();
};

#endif //SOURCESTACK_MQTTMANAGER_H

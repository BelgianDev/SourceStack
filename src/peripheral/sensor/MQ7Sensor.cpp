//
// Created by raftdev on 25/05/26.
//

#include "MQ7Sensor.h"

#define MQ_PIN 13

String MQ7Sensor::name() {
    return "MQ-7";
}

bool MQ7Sensor::initialize() {
    return true;
}

// TODO: Make the data transformation
bool MQ7Sensor::pull(SensorData &data) {
    data.CO2Presence = analogRead(MQ_PIN);
    return true;
}
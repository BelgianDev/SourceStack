//
// Created by raftdev on 25/05/26.
//

#include "LDRSensor.h"

#define LDR_PIN 35

String LDRSensor::name() {
    return "LDR";
}

bool LDRSensor::initialize() {
    pinMode(LDR_PIN, INPUT);
    return true;
}

bool LDRSensor::pull(SensorData &data) {
    data.light = digitalRead(LDR_PIN);
    return true;
}
//
// Created by raftdev on 25/05/26.
//

#include "NTCSensor.h"

#define NTC_PIN 12

String NTCSensor::name() {
    return "NTC";
}

bool NTCSensor::initialize() {
    return true;
}

// TODO: Make the data transformation
bool NTCSensor::pull(SensorData &data) {
    data.temperatureNTC = analogRead(NTC_PIN);
    return true;
}
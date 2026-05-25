//
// Created by raftdev on 25/05/26.
//

#include <M5Unified.h>
#include <DHT.h>

#include "DHT11Sensor.h"

#define DHT_PIN 22

DHT dhtApi(DHT_PIN, DHT11);

String DHT11Sensor::name() {
    return "DHT-11";
}

bool DHT11Sensor::initialize() {
    dhtApi.begin();
    return dhtApi.read(); // Test the sensors
}

bool DHT11Sensor::pull(SensorData &data) {
    data.humidity = dhtApi.readHumidity();
    data.temperatureDHT11 = dhtApi.readTemperature();

    return !isnan(data.humidity) && !isnan(data.temperatureDHT11);
}
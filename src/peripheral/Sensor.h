//
// Created by raftdev on 25/05/26.
//

#ifndef SOURCESTACK_SENSOR_H
#define SOURCESTACK_SENSOR_H

struct SensorData {
    float humidity;
    float temperatureDHT11;
    int temperatureNTC;
    bool light;
    int CO2Presence;
};

class Sensor {
public:
    virtual String name() = 0;
    virtual bool initialize() = 0;
    virtual bool pull(SensorData &data) = 0;
    virtual ~Sensor() = default;
};


#endif //SOURCESTACK_SENSOR_H

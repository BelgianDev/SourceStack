//
// Created by raftdev on 25/05/26.
//

#ifndef SOURCESTACK_DHT11SENSOR_H
#define SOURCESTACK_DHT11SENSOR_H

#include <M5Unified.h>
#include "peripheral/Sensor.h"


class DHT11Sensor : public Sensor {
public:
    String name() override;
    bool initialize() override;
    bool pull(SensorData &data) override;
};



#endif //SOURCESTACK_DHT11SENSOR_H

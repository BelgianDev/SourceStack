//
// Created by raftdev on 25/05/26.
//

#ifndef SOURCESTACK_MQ7SENSOR_H
#define SOURCESTACK_MQ7SENSOR_H

#include <M5Unified.h>
#include "peripheral/Sensor.h"

class MQ7Sensor : public Sensor {
public:
    String name() override;
    bool initialize() override;
    bool pull(SensorData &data) override;
};



#endif //SOURCESTACK_MQ7SENSOR_H

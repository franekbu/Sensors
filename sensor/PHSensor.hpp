#pragma once
#include "Sensor.hpp"
#include <string_view>

class PHSensor : public Sensor<double> {
  public:
    PHSensor(const std::string &sensor_name) : Sensor(sensor_name) {}
    std::string_view getTypeName() const override { return "PHSensor"; }
};

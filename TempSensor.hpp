#pragma once
#include "Sensor.hpp"
#include <string_view>

class TempSensor : public Sensor {
  public:
    TempSensor(const std::string &sensor_name) : Sensor(sensor_name) {}
    std::string_view getTypeName() const override { return "TempSensor"; }
};

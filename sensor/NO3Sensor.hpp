#pragma once
#include "Sensor.hpp"
#include <string_view>

class NO3Sensor : public Sensor<int> {
  public:
    NO3Sensor(const std::string &sensor_name) : Sensor(sensor_name) {}
    std::string_view getTypeName() const override { return "NO3Sensor"; }
};

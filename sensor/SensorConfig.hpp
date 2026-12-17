#pragma once
#include "Sensor.hpp"
#include <string>

template <typename T> struct SensorConfig {
    Range<T> range;
    std::string filter_type = "average";
    int sampling_rate_Hz = 1;
    bool calibrated = false;
};

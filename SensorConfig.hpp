#pragma once
#include "Sensor.hpp"

template <typename T> struct SensorConfig {
    Range<T> range;
    int sampling_rate_Hz = 1;
    bool calibrated = false;
};

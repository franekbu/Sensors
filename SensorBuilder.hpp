#pragma once
#include "Sensor.hpp"

template <typename ST> class SensorBuilder {
  private:
    ST &sensor;

  public:
    explicit SensorBuilder(ST &s) : sensor(s) {};

    template <typename T> SensorBuilder &setRange(T min, T max) {
        sensor.setRange(min, max);
        return *this;
    }
    SensorBuilder &setCalibrated(bool cal) {
        sensor.setCalibrated(cal);
        return *this;
    }
    SensorBuilder &setSamplingRateHz(int rate) {
        sensor.setSamplingRateHz(rate);
        return *this;
    }

    ST &build() { return sensor; };
};
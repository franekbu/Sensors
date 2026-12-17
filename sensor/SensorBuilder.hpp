#pragma once
#include "IFilterStrategy.hpp"
#include "Sensor.hpp"
#include <memory>
#include <stdexcept>
#include <string>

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

    template <typename T>
    SensorBuilder &setFilterStrategy(const std::string &filter_type) {
        if (filter_type == "average") {
            sensor.setFilterStrategy(std::make_unique<AverageFilter<T>>());
        } else if (filter_type == "median") {
            sensor.setFilterStrategy(std::make_unique<MedianFilter<T>>());
        } else {
            throw std::logic_error(filter_type +
                                   " to niewspierany typ filtra.");
        }
        return *this;
    }

    ST &build() { return sensor; };
};
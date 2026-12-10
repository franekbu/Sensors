#pragma once
#include "Sensor.hpp"

template <typename T> class RangeValidator {
  private:
    Range<T> config_range;
    bool isValid(T value) const;

  public:
    RangeValidator(Range<T> config_range) : config_range(config_range) {};
    ~RangeValidator() = default;

    bool validate(const std::vector<SensorReading<T>> &measurements) const;
};

template <typename T> bool RangeValidator<T>::isValid(T value) const {
    return value >= config_range.minValue && value <= config_range.maxValue;
}

template <typename T>
bool RangeValidator<T>::validate(
    const std::vector<SensorReading<T>> &measurements) const {
    for (auto it = measurements.begin(); it < measurements.end(); it++) {
        if (!isValid(it->getRecord())) {
            return false;
        }
    }
    return true;
}
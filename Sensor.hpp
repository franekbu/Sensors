#pragma once
#include "ISensor.hpp"
#include "SensorReading.hpp"
#include <optional>
#include <ostream>
#include <string>
#include <string_view>
#include <vector>

template <typename T> struct Range {
    T minValue;
    T maxValue;
};

template <typename T> class Sensor : public ISensor {
  private:
    static SensorReading<T> read_from_line(const std::string &line);
    bool isValid(T value) const;

  protected:
    std::optional<Range<T>> range;
    std::vector<SensorReading<T>> measurements;

    Sensor(const std::string &sensor_name) : ISensor(sensor_name) {};

  public:
    void configure(T min, T max);
    void read_data(const std::string &data_path) override;
    std::optional<Range<T>> getRange() const;
    const std::vector<SensorReading<T>> &getMeasurements() const;
};

#include "Sensor.tpp"

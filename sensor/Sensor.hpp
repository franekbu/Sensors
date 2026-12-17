#pragma once
#include "IFilterStrategy.hpp"
#include "ISensor.hpp"
#include "SensorReading.hpp"
#include <memory>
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
    std::unique_ptr<IFilterStrategy<T>> filter_strategy;

    Sensor(const std::string &sensor_name) : ISensor(sensor_name) {};

  public:
    void setRange(T min, T max);
    void setFilterStrategy(std::unique_ptr<IFilterStrategy<T>> strategy);

    std::optional<Range<T>> getRange() const;
    const std::vector<SensorReading<T>> &getMeasurements() const;

    void displayFiltered() override;
    void read_data(const std::string &data_path) override;
};

#include "Sensor.tpp"

#pragma once
#include "SensorReading.hpp"
#include <optional>
#include <ostream>
#include <string>
#include <string_view>
#include <vector>

struct Range {
    double minValue;
    double maxValue;
};

class Sensor {
  private:
    bool isValid(double value) const;

  protected:
    const std::string name;
    std::optional<Range> range;
    std::vector<SensorReading> measurements;

    Sensor(const std::string &sensor_name) : name(sensor_name) {};

  public:
    void configure(double min, double max);
    void read_data(const std::string &data_path);
    const std::vector<SensorReading> &getMeasurements() const;
    std::optional<Range> getRange() const;
    const std::string &getName() const;

    virtual std::string_view getTypeName() const = 0;
    virtual ~Sensor() = default;
};

std::ostream &operator<<(std::ostream &stream, const Sensor &sensor);

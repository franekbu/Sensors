#pragma once
#include <ostream>
#include <string>
#include <string_view>
#include <vector>

class ISensor {

  protected:
    const std::string name;
    ISensor(const std::string &sensor_name) : name(sensor_name) {};

  public:
    const std::string &getName() const;

    virtual std::string_view getTypeName() const = 0;
    virtual void read_data(const std::string &data_path) = 0;
    virtual ~ISensor() = default;
};

std::ostream &operator<<(std::ostream &stream, const ISensor &sensor);

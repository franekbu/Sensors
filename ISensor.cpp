#include "ISensor.hpp"
#include <ostream>
#include <string>

std::ostream &operator<<(std::ostream &stream, const ISensor &sensor) {
    stream << sensor.getName();
    return stream;
}

const std::string &ISensor::getName() const { return name; };

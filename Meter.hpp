#pragma once
#include "Sensor.hpp"
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Meter {
  private:
    std::vector<std::unique_ptr<Sensor>> sensors;
    std::vector<std::unique_ptr<Sensor>>::iterator
    find_by_name(const std::string &name);

  public:
    Meter() = default;
    ~Meter() = default;

    Meter &operator+=(std::unique_ptr<Sensor> sensor);
    Meter &operator-=(const std::string &name);
    Sensor *operator[](const std::string &name);
    friend std::ostream &operator<<(std::ostream &stream, const Meter &meter);
};

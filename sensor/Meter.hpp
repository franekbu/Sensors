#pragma once
#include "ISensor.hpp"
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Meter {
  private:
    std::vector<std::unique_ptr<ISensor>> sensors;
    std::vector<std::unique_ptr<ISensor>>::iterator
    find_by_name(const std::string &name);

  public:
    Meter() = default;
    ~Meter() = default;

    Meter &operator+=(std::unique_ptr<ISensor> sensor);
    Meter &operator-=(const std::string &name);
    ISensor *operator[](const std::string &name);
    friend std::ostream &operator<<(std::ostream &stream, const Meter &meter);
};

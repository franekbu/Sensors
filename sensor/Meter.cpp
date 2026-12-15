#include "Meter.hpp"
#include "ISensor.hpp"
#include "Logger.hpp"
#include <algorithm>
#include <memory>
#include <utility>
#include <vector>

std::vector<std::unique_ptr<ISensor>>::iterator
Meter::find_by_name(const std::string &name) {
    auto it = std::find_if(sensors.begin(), sensors.end(),
                           [&name](const std::unique_ptr<ISensor> &s) {
                               return s->getName() == name;
                           });
    return it;
}

Meter &Meter::operator+=(std::unique_ptr<ISensor> sensor) {
    if (sensor == nullptr) {
        Logger::instance().warn(
            "Proba dodania pustego wskaznika na sensor do klasy Meter.");
        return *this;
    }

    std::string new_name = sensor->getName();

    *this -= new_name; // usuwamy ewentualny duplikat nazwy
    sensors.push_back(std::move(sensor));

    return *this;
}

Meter &Meter::operator-=(const std::string &name) {
    auto it = find_by_name(name);
    if (it != sensors.end()) {
        sensors.erase(it);
    }
    return *this;
}

ISensor *Meter::operator[](const std::string &name) {
    auto it = find_by_name(name);
    if (it != sensors.end()) {
        return it->get();
    }
    return nullptr;
}

std::ostream &operator<<(std::ostream &stream, const Meter &meter) {
    for (auto sensor = meter.sensors.begin(); sensor < meter.sensors.end();
         sensor++) {
        stream << *(sensor->get()) << std::endl;
    }
    return stream;
}


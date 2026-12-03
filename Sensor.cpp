#include "Sensor.hpp"
#include <fstream>
#include <stdexcept>
#include <utility>
#include "Logger.hpp"

std::ostream &operator<<(std::ostream &stream, const Sensor &sensor) {
    stream << sensor.getName();
    return stream;
}

bool Sensor::isValid(double value) const {
    return value >= range.value().minValue && value <= range.value().maxValue;
}

void Sensor::configure(double min, double max) {
    if (min >= max) {
        throw std::logic_error(
            "MinValue nie moze byc wiekszy lub rowny od maxValue.");
    }

    if (range.has_value()) {
        Logger::instance().trace(std::string(getTypeName()) + "::configure [" +
                                 std::string(getName()) +
                                 "] Czyszczenie starych pomiarow.");
        measurements.clear();
    }
    Logger::instance().trace(std::string(getTypeName()) + "::configure [" +
                             std::string(getName()) + "] Ustawienie range.");

    Range new_range{min, max};
    range = new_range;
}

const std::vector<SensorReading> &Sensor::getMeasurements() const {
    return measurements;
}

std::optional<Range> Sensor::getRange() const { return range; };
const std::string &Sensor::getName() const { return name; };

void Sensor::read_data(const std::string &data_path) {
    Logger::instance().trace(std::string(getTypeName()) +
                             "::read_data (start) [" + std::string(getName()) +
                             "]");

    if (!range.has_value()) {
        throw std::logic_error(
            "Wczytywanie danych niedostepne przed skonfigurowaniem czujnika.");
    }

    try {
        std::vector<SensorReading> temp_meas;
        std::ifstream file(data_path);
        if (!file.is_open()) {
            throw std::ios_base::failure(
                std::string("Nie udalo sie otworzyc pliku: ") + data_path);
        }
        file.exceptions(std::ifstream::badbit);

        double temp_value;
        std::string temp_time;
        while (std::getline(file, temp_time, ';') && (file >> temp_value)) {
            if (isValid(temp_value)) {
                temp_meas.push_back(
                    SensorReading(std::move(temp_time), temp_value));
            } else {
                Logger::instance().warn(std::string("Wartosc ") +
                                        std::to_string(temp_value) +
                                        std::string(" poza zakresem."));
            }
            file.ignore(1000, '\n');
        }
        file.close();
        measurements = std::move(temp_meas);

    } catch (const std::ios_base::failure &e) {
        Logger::instance().error(std::string("Blad I/O: ") + e.what());
    }
    Logger::instance().trace(std::string(getTypeName()) +
                             "::read_data (end) [" + std::string(getName()) +
                             "]");
}

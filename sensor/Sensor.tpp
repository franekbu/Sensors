#include "Logger.hpp"
#include "SensorReading.hpp"
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include <utility>

template <typename T> bool Sensor<T>::isValid(T value) const {
    return value >= range.value().minValue && value <= range.value().maxValue;
}

template <typename T> void Sensor<T>::setRange(T min, T max) {
    if (min >= max) {
        throw std::logic_error(
            "MinValue nie moze byc wiekszy lub rowny od maxValue.");
    }

    if (range.has_value()) {
        Logger::instance().trace(std::string(getTypeName()) + "::setRange [" +
                                 std::string(getName()) +
                                 "] Czyszczenie starych pomiarow.");
        measurements.clear();
    }
    Logger::instance().trace(std::string(getTypeName()) + "::setRange [" +
                             std::string(getName()) + "] Ustawienie range.");

    Range<T> new_range{min, max};
    range = new_range;
}

template <typename T>
void Sensor<T>::setFilterStrategy(
    std::unique_ptr<IFilterStrategy<T>> strategy) {
    filter_strategy = std::move(strategy);
}

template <typename T> std::optional<Range<T>> Sensor<T>::getRange() const {
    return range;
};

template <typename T>
const std::vector<SensorReading<T>> &Sensor<T>::getMeasurements() const {
    return measurements;
}

template <typename T>
SensorReading<T> Sensor<T>::read_from_line(const std::string &line) {
    if (line.size() == 0) {
        throw std::runtime_error(" Pusta linia.");
    }
    std::size_t semi = line.find(";");
    if (semi == std::string::npos) {
        throw std::runtime_error(" Brak ';'.");
    }

    std::string timestamp = line.substr(0, semi);
    std::string value_str = line.substr(semi + 1);
    T value;
    if constexpr (std::is_same_v<T, int>) {
        value = std::stoi(value_str);
    } else if constexpr (std::is_same_v<T, double>) {
        value = std::stod(value_str);
    } else {
        throw std::logic_error("Niewspierany typ zmiennej value.");
    }

    return SensorReading<T>{timestamp, value};
}

template <typename T> void Sensor<T>::displayFiltered() {
    if (!filter_strategy) {
        std::cout << "Brak danych" << std::endl;
    } else {
        std::vector<T> records;
        for (auto it = measurements.begin(); it < measurements.end(); it++) {
            records.push_back(it->getRecord());
        }
        std::cout << filter_strategy->filter(records) << std::endl;
    }
}

template <typename T> void Sensor<T>::read_data(const std::string &data_path) {
    Logger::instance().trace(std::string(getTypeName()) +
                             "::read_data (start) [" + std::string(getName()) +
                             "]");

    if (!range.has_value()) {
        throw std::logic_error(
            "Wczytywanie danych niedostepne przed skonfigurowaniem czujnika.");
    }

    try {
        std::vector<SensorReading<T>> temp_meas;
        std::ifstream file(data_path);
        if (!file.is_open()) {
            throw std::ios_base::failure(
                std::string("Nie udalo sie otworzyc pliku: ") + data_path);
        }
        file.exceptions(std::ifstream::badbit);

        std::string line;
        std::size_t line_id = 0;
        while (std::getline(file, line)) {
            line_id++;
            try {
                SensorReading<T> reading = read_from_line(line);

                if (isValid(reading.getRecord())) {
                    temp_meas.push_back(reading);
                } else {
                    Logger::instance().warn(
                        std::string("Wartosc ") +
                        std::to_string(reading.getRecord()) +
                        std::string(" poza zakresem."));
                }
            } catch (const std::exception &e) {
                Logger::instance().warn(
                    "Blad pliku: " + data_path + e.what() +
                    "Na lini nr: " + std::to_string(line_id));
            }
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

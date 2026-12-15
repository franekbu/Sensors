#include "ISensor.hpp"
#include <ostream>
#include <stdexcept>
#include <string>

std::ostream &operator<<(std::ostream &stream, const ISensor &sensor) {
    stream << sensor.getName();
    return stream;
}

const std::string &ISensor::getName() const { return name; };

int ISensor::getSamplingRateHz() const { return sampling_rate_Hz; }

bool ISensor::isCalibrated() const { return calibrated; }

void ISensor::setSamplingRateHz(int rate) {
    if (rate <= 0) {
        throw std::logic_error("Odswierzanie musi byc wieksze od 0.");
    }
    sampling_rate_Hz = rate;
}

void ISensor::setCalibrated(bool calibrated) { this->calibrated = calibrated; }

#pragma once
#include <ostream>
#include <string>
#include <string_view>

class ISensor {

  protected:
    const std::string name;
    int sampling_rate_Hz = 1;
    bool calibrated = false;
    ISensor(const std::string &sensor_name) : name(sensor_name) {};

  public:
    const std::string &getName() const;
    int getSamplingRateHz() const;
    bool isCalibrated() const;

    void setSamplingRateHz(int rate);
    void setCalibrated(bool calibrated);

    virtual std::string_view getTypeName() const = 0;
    virtual void displayFiltered() = 0;
    virtual void read_data(const std::string &data_path) = 0;
    virtual ~ISensor() = default;
};

std::ostream &operator<<(std::ostream &stream, const ISensor &sensor);

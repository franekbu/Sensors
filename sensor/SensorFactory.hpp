#pragma once
#include "NO3Sensor.hpp"
#include "PHSensor.hpp"
#include "Sensor.hpp"
#include "SensorBuilder.hpp"
#include "SensorConfig.hpp"
#include "TempSensor.hpp"
#include <memory>

template <typename T> class SensorFactory {
  public:
    virtual std::unique_ptr<ISensor>
    createSensor(const std::string &sensor_name,
                 const SensorConfig<T> &conf) = 0;
    virtual ~SensorFactory() = default;
};

class PHSensorFactory : public SensorFactory<double> {
  public:
    std::unique_ptr<ISensor>
    createSensor(const std::string &sensor_name,
                 const SensorConfig<double> &conf) override {
        auto sensor = std::make_unique<PHSensor>(sensor_name);

        SensorBuilder<PHSensor>(*sensor)
            .setSamplingRateHz(conf.sampling_rate_Hz)
            .setCalibrated(conf.calibrated)
            .setRange(conf.range.minValue, conf.range.maxValue)
            .setFilterStrategy<double>(conf.filter_type)
            .build();

        return sensor;
    }
};

class TempSensorFactory : public SensorFactory<double> {
  public:
    std::unique_ptr<ISensor>
    createSensor(const std::string &sensor_name,
                 const SensorConfig<double> &conf) override {
        auto sensor = std::make_unique<TempSensor>(sensor_name);

        SensorBuilder<TempSensor>(*sensor)
            .setSamplingRateHz(conf.sampling_rate_Hz)
            .setCalibrated(conf.calibrated)
            .setRange(conf.range.minValue, conf.range.maxValue)
            .setFilterStrategy<double>(conf.filter_type)
            .build();

        return sensor;
    }
};

class NO3SensorFactory : public SensorFactory<int> {
  public:
    std::unique_ptr<ISensor>
    createSensor(const std::string &sensor_name,
                 const SensorConfig<int> &conf) override {
        auto sensor = std::make_unique<NO3Sensor>(sensor_name);

        SensorBuilder<NO3Sensor>(*sensor)
            .setSamplingRateHz(conf.sampling_rate_Hz)
            .setCalibrated(conf.calibrated)
            .setRange(conf.range.minValue, conf.range.maxValue)
            .setFilterStrategy<int>(conf.filter_type)
            .build();

        return sensor;
    }
};

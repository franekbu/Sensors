#pragma once
#include <string>
#include <utility>

template <typename T> class SensorReading {
  private:
    std::string time_stamp;
    T record;

  public:
    SensorReading(std::string time_stamp, T record)
        : time_stamp(std::move(time_stamp)), record(record) {}

    const std::string &getTimeStamp() const { return time_stamp; }
    T getRecord() const { return record; }
};

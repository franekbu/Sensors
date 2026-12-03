#include "NO3Sensor.hpp"
#include "PHSensor.hpp"
#include "TempSensor.hpp"
#include <gtest/gtest.h>

TEST(PHSensorTest, ReturnsNames) {
    // when
    PHSensor ph_sensor = PHSensor("ph_test");

    // then
    EXPECT_EQ(ph_sensor.getTypeName(), "PHSensor");
    EXPECT_EQ(ph_sensor.getName(), "ph_test");
}

TEST(TempSensorTest, ReturnsNames) {
    // when
    TempSensor temp_sensor = TempSensor("temp_test");

    // then;
    EXPECT_EQ(temp_sensor.getTypeName(), "TempSensor");
    EXPECT_EQ(temp_sensor.getName(), "temp_test");
}

TEST(NO3SensorTest, ReturnsNames) {
    // when
    NO3Sensor no3_sensor = NO3Sensor("no3_test");

    // then
    EXPECT_EQ(no3_sensor.getTypeName(), "NO3Sensor");
    EXPECT_EQ(no3_sensor.getName(), "no3_test");
}

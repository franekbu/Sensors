#include "Meter.hpp"
#include "NO3Sensor.hpp"
#include "PHSensor.hpp"
#include "TempSensor.hpp"
#include <gtest/gtest.h>
#include <memory>
#include <sstream>
#include <string>
#include <utility>

class MeterTesting : public ::testing::Test {
  protected:
    Meter meter;

    void add_ph(const std::string &name, double min, double max) {
        auto sensor = std::make_unique<PHSensor>(name);
        sensor->configure(min, max);
        meter += std::move(sensor);
    }

    void add_temp(const std::string &name, double min, double max) {
        auto sensor = std::make_unique<TempSensor>(name);
        sensor->configure(min, max);
        meter += std::move(sensor);
    }

    void add_no3(const std::string &name, double min, double max) {
        auto sensor = std::make_unique<NO3Sensor>(name);
        sensor->configure(min, max);
        meter += std::move(sensor);
    }
};

TEST_F(MeterTesting, StartsEmpty) {
    EXPECT_EQ(meter["ph"], nullptr);

    std::stringstream output;
    output << meter;
    EXPECT_TRUE(output.str().empty());
}

TEST_F(MeterTesting, AddsSensorsAndFindsThemByName) {
    add_ph("ph", 4, 9);
    add_temp("temp", 0, 40);
    add_no3("no3", 0, 300);

    ASSERT_NE(meter["ph"], nullptr);
    EXPECT_EQ(meter["ph"]->getName(), "ph");

    ASSERT_NE(meter["temp"], nullptr);
    EXPECT_EQ(meter["temp"]->getName(), "temp");

    ASSERT_NE(meter["no3"], nullptr);
    EXPECT_EQ(meter["no3"]->getName(), "no3");
}

TEST_F(MeterTesting, ReturnsNullForUnknownName) {
    EXPECT_EQ(meter["missing"], nullptr);
}

TEST_F(MeterTesting, RemovesSensorByName) {
    add_ph("ph", 4, 9);
    add_temp("temp", 0, 40);
    add_no3("no3", 0, 300);

    meter -= "temp";

    EXPECT_EQ(meter["temp"], nullptr);
    ASSERT_NE(meter["ph"], nullptr);
    ASSERT_NE(meter["no3"], nullptr);

    std::stringstream output;
    output << meter;
    EXPECT_EQ(output.str(), "ph\nno3\n");
}

TEST_F(MeterTesting, RemovingUnknownNameDoesNothing) {
    add_ph("ph", 4, 9);

    meter -= "missing";

    ASSERT_NE(meter["ph"], nullptr);

    std::stringstream output;
    output << meter;
    EXPECT_EQ(output.str(), "ph\n");
}

TEST_F(MeterTesting, AddingDuplicateNameReplacesPreviousSensor) {
    add_ph("ph", 1, 10);
    add_ph("ph", 2, 20);

    Sensor *sensor = meter["ph"];
    ASSERT_NE(sensor, nullptr);

    auto range = sensor->getRange();
    ASSERT_TRUE(range.has_value());
    EXPECT_DOUBLE_EQ(range->minValue, 2);
    EXPECT_DOUBLE_EQ(range->maxValue, 20);

    std::stringstream output;
    output << meter;
    EXPECT_EQ(output.str(), "ph\n");
}

TEST_F(MeterTesting, StreamsOneSensorNamePerLine) {
    add_ph("ph", 4, 9);
    add_temp("temp", 0, 40);
    add_no3("no3", 0, 300);

    std::stringstream output;
    output << meter;

    EXPECT_EQ(output.str(), "ph\ntemp\nno3\n");
}

TEST_F(MeterTesting, IgnoresNullSensor) {
    std::unique_ptr<Sensor> sensor;

    meter += std::move(sensor);

    EXPECT_EQ(meter["ph"], nullptr);

    std::stringstream output;
    output << meter;
    EXPECT_TRUE(output.str().empty());
}
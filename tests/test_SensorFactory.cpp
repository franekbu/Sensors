#include "NO3Sensor.hpp"
#include "PHSensor.hpp"
#include "SensorBuilder.hpp"
#include "SensorFactory.hpp"
#include <gtest/gtest.h>
#include <memory>

TEST(SensorFactoryTest, CreatesPHSensorWithConfig) {
    PHSensorFactory factory;
    SensorConfig<double> config{{4.0, 9.0}, "average", 10, true};

    std::unique_ptr<ISensor> sensor = factory.createSensor("ph", config);

    ASSERT_NE(sensor, nullptr);
    EXPECT_EQ(sensor->getName(), "ph");
    EXPECT_EQ(sensor->getTypeName(), "PHSensor");
    EXPECT_EQ(sensor->getSamplingRateHz(), 10);
    EXPECT_TRUE(sensor->isCalibrated());

    PHSensor *ph = dynamic_cast<PHSensor *>(sensor.get());
    ASSERT_NE(ph, nullptr);
    auto range = ph->getRange();
    ASSERT_TRUE(range.has_value());
    EXPECT_DOUBLE_EQ(range->minValue, 4.0);
    EXPECT_DOUBLE_EQ(range->maxValue, 9.0);
}

TEST(SensorFactoryTest, CreatesNO3SensorWithConfig) {
    NO3SensorFactory factory;
    SensorConfig<int> config{{0, 300}, "average", 5, false};

    std::unique_ptr<ISensor> sensor = factory.createSensor("no3", config);

    ASSERT_NE(sensor, nullptr);
    EXPECT_EQ(sensor->getName(), "no3");
    EXPECT_EQ(sensor->getTypeName(), "NO3Sensor");
    EXPECT_EQ(sensor->getSamplingRateHz(), 5);
    EXPECT_FALSE(sensor->isCalibrated());
}

TEST(SensorBuilderTest, ConfiguresExistingSensor) {
    PHSensor sensor("ph");

    SensorBuilder<PHSensor>(sensor)
        .setRange(4.0, 9.0)
        .setSamplingRateHz(10)
        .setCalibrated(true)
        .build();

    EXPECT_EQ(sensor.getSamplingRateHz(), 10);
    EXPECT_TRUE(sensor.isCalibrated());
    ASSERT_TRUE(sensor.getRange().has_value());
    EXPECT_DOUBLE_EQ(sensor.getRange()->minValue, 4.0);
    EXPECT_DOUBLE_EQ(sensor.getRange()->maxValue, 9.0);
}
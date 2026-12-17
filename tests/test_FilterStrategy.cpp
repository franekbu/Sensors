#include "IFilterStrategy.hpp"
#include "Sensor.hpp"
#include "SensorBuilder.hpp"
#include <gtest/gtest.h>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

class FilterTestSensor : public Sensor<double> {
  public:
    explicit FilterTestSensor(const std::string &name) : Sensor(name) {}
    std::string_view getTypeName() const override { return "FilterTestSensor"; }

    void addMeasurement(double value) {
        measurements.push_back(SensorReading<double>{"t", value});
    }

    double filtered() const {
        std::vector<double> values;
        for (const auto &reading : measurements) {
            values.push_back(reading.getRecord());
        }
        return filter_strategy ? filter_strategy->filter(values) : 0.0;
    }
};

TEST(AverageFilterTest, EmptyVectorReturnsZero) {
    AverageFilter<double> filter;
    std::vector<double> values;

    EXPECT_DOUBLE_EQ(filter.filter(values), 0.0);
}

TEST(AverageFilterTest, ComputesAverageOfDoubles) {
    AverageFilter<double> filter;
    std::vector<double> values = {1.0, 2.0, 3.0, 4.0};

    EXPECT_DOUBLE_EQ(filter.filter(values), 2.5);
}

TEST(AverageFilterTest, WorksForIntInstantiation) {
    AverageFilter<int> filter;
    std::vector<int> values = {1, 2, 3, 4};

    EXPECT_DOUBLE_EQ(filter.filter(values), 2.5);
}

TEST(MedianFilterTest, EmptyVectorReturnsZero) {
    MedianFilter<double> filter;
    std::vector<double> values;

    EXPECT_DOUBLE_EQ(filter.filter(values), 0.0);
}

TEST(MedianFilterTest, OddCountReturnsMiddleValue) {
    MedianFilter<double> filter;
    std::vector<double> values = {5.0, 1.0, 3.0};

    EXPECT_DOUBLE_EQ(filter.filter(values), 3.0);
}

TEST(MedianFilterTest, EvenCountAveragesTwoMiddleValues) {
    MedianFilter<double> filter;
    std::vector<double> values = {4.0, 1.0, 3.0, 2.0};

    EXPECT_DOUBLE_EQ(filter.filter(values), 2.5);
}

TEST(MedianFilterTest, WorksForIntInstantiation) {
    MedianFilter<int> filter;
    std::vector<int> values = {10, 2, 7};

    EXPECT_DOUBLE_EQ(filter.filter(values), 7.0);
}

TEST(SensorFilterTest, WithoutStrategyReturnsZero) {
    FilterTestSensor sensor("s1");

    EXPECT_DOUBLE_EQ(sensor.filtered(), 0.0);
}

TEST(SensorFilterTest, SetFilterStrategyIsUsedOnMeasurements) {
    FilterTestSensor sensor("s2");
    sensor.addMeasurement(2.0);
    sensor.addMeasurement(4.0);
    sensor.addMeasurement(6.0);

    sensor.setFilterStrategy(std::make_unique<AverageFilter<double>>());

    EXPECT_DOUBLE_EQ(sensor.filtered(), 4.0);
}

TEST(SensorFilterTest, SwitchingStrategyChangesResult) {
    FilterTestSensor sensor("s3");
    sensor.addMeasurement(10.0);
    sensor.addMeasurement(2.0);
    sensor.addMeasurement(100.0);

    sensor.setFilterStrategy(std::make_unique<AverageFilter<double>>());
    EXPECT_DOUBLE_EQ(sensor.filtered(), 112.0 / 3.0);

    sensor.setFilterStrategy(std::make_unique<MedianFilter<double>>());
    EXPECT_DOUBLE_EQ(sensor.filtered(), 10.0);
}

TEST(SensorBuilderTest, SetsAverageFilterByName) {
    FilterTestSensor sensor("s4");
    sensor.addMeasurement(1.0);
    sensor.addMeasurement(3.0);

    SensorBuilder<FilterTestSensor>(sensor)
        .setRange(0.0, 10.0)
        .setFilterStrategy<double>("average")
        .build();

    EXPECT_DOUBLE_EQ(sensor.filtered(), 2.0);
}

TEST(SensorBuilderTest, SetsMedianFilterByName) {
    FilterTestSensor sensor("s5");
    sensor.addMeasurement(1.0);
    sensor.addMeasurement(2.0);
    sensor.addMeasurement(100.0);

    SensorBuilder<FilterTestSensor>(sensor)
        .setRange(0.0, 200.0)
        .setFilterStrategy<double>("median")
        .build();

    EXPECT_DOUBLE_EQ(sensor.filtered(), 2.0);
}

TEST(SensorBuilderTest, RejectsUnsupportedFilterName) {
    FilterTestSensor sensor("s6");

    EXPECT_THROW(
        SensorBuilder<FilterTestSensor>(sensor).setFilterStrategy<double>(
            "unknown"),
        std::logic_error);
}
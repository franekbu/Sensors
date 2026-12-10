#include "RangeValidator.hpp"
#include <gtest/gtest.h>
#include <vector>

TEST(RangeValidatorTest, AcceptsValuesInsideRange) {
    // given
    RangeValidator<int> validator(Range<int>{0, 300});
    std::vector<SensorReading<int>> readings = {
        SensorReading<int>{"2026-12-10 12:00:00", 178},
        SensorReading<int>{"2026-12-10 12:00:01", 150}};

    // then
    EXPECT_TRUE(validator.validate(readings));
}

TEST(RangeValidatorTest, AcceptsBoundaryValues) {
    RangeValidator<int> validator(Range<int>{0, 300});
    std::vector<SensorReading<int>> readings = {
        SensorReading<int>{"2026-12-10 12:00:00", 0},
        SensorReading<int>{"2026-12-10 12:00:01", 300}};

    EXPECT_TRUE(validator.validate(readings));
}

TEST(RangeValidatorTest, RejectsValuesOutsideRange) {
    RangeValidator<int> validator(Range<int>{0, 300});
    std::vector<SensorReading<int>> below = {
        SensorReading<int>{"2026-12-10 12:00:00", -1}};
    std::vector<SensorReading<int>> above = {
        SensorReading<int>{"2026-12-10 12:00:00", 301}};

    EXPECT_FALSE(validator.validate(below));
    EXPECT_FALSE(validator.validate(above));
}

TEST(RangeValidatorTest, RejectsVectorWithSingleInvalidValue) {
    RangeValidator<int> validator(Range<int>{0, 300});
    std::vector<SensorReading<int>> readings = {
        SensorReading<int>{"2026-12-10 12:00:00", 178},
        SensorReading<int>{"2026-12-10 12:00:01", 448},
        SensorReading<int>{"2026-12-10 12:00:02", 12}};

    EXPECT_FALSE(validator.validate(readings));
}

TEST(RangeValidatorTest, WorksForDoubleInstantiation) {
    RangeValidator<double> validator(Range<double>{4.0, 9.0});
    std::vector<SensorReading<double>> readings = {
        SensorReading<double>{"2026-12-10 12:00:00", 4.0},
        SensorReading<double>{"2026-12-10 12:00:01", 6.5},
        SensorReading<double>{"2026-12-10 12:00:02", 9.0}};

    EXPECT_TRUE(validator.validate(readings));
}

TEST(RangeValidatorTest, EmptyVectorIsValid) {
    RangeValidator<int> validator(Range<int>{0, 300});
    std::vector<SensorReading<int>> readings;

    EXPECT_TRUE(validator.validate(readings));
}
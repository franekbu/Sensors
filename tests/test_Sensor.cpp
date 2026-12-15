#include "ISensor.hpp"
#include "Sensor.hpp"
#include <filesystem>
#include <fstream>
#include <gtest/gtest.h>
#include <optional>
#include <stdexcept>

class FakeDoubleSensor : public Sensor<double> {
  public:
    FakeDoubleSensor(const std::string &sensor_name) : Sensor(sensor_name) {}
    std::string_view getTypeName() const override { return "FakeSensor"; }
};

class FakeIntSensor : public Sensor<int> {
  public:
    FakeIntSensor(const std::string &sensor_name) : Sensor(sensor_name) {}
    std::string_view getTypeName() const override { return "FakeIntSensor"; }
};

TEST(SensorTest, ConfigureStoresRange) {
    // when
    FakeDoubleSensor sensor = FakeDoubleSensor("test_fake_sensor");
    sensor.setRange(4, 9);
    auto range = sensor.getRange();
    // then
    ASSERT_TRUE(range);
    EXPECT_DOUBLE_EQ(range->minValue, 4);
    EXPECT_DOUBLE_EQ(range->maxValue, 9);
}

TEST(SensorTest, ConfigureRejectsInvalidRange) {
    FakeDoubleSensor sensor("test_fake_sensor");
    EXPECT_THROW(sensor.setRange(9, 4), std::logic_error);
    EXPECT_THROW(sensor.setRange(4, 4), std::logic_error);
}

TEST(SensorTest, ReadingBeforeConfigurationThrowsLogicError) {
    FakeDoubleSensor sensor("test_fake_sensor");
    EXPECT_THROW(sensor.read_data(""), std::logic_error);
}

class FakeSensorTesting : public ::testing::Test {
  protected:
    std::optional<FakeDoubleSensor> sensor;
    std::string data_path;

    void write_to_file(const std::vector<std::string> &lines) {
        data_path =
            std::filesystem::temp_directory_path() /
            ::testing::UnitTest::GetInstance()->current_test_info()->name();

        std::ofstream file(data_path, std::ios_base::out);
        ASSERT_TRUE(file.is_open());

        for (size_t i = 0; i < lines.size(); i++) {
            file << lines[i] << "\n";
        }

        file.close();
    }

    void SetUp() override {
        sensor.emplace("fake_sensor_test");
        sensor->setRange(4, 9);

        std::vector<std::string> file_lines = {
            "2026-11-13 23:24:51;0", "2026-11-16 23:24:51;4",
            "2026-11-19 23:24:51;6", "2026-11-21 23:24:51;9",
            "2026-11-24 23:24:51;11"};
        write_to_file(file_lines);
    }

    void TearDown() override {
        std::filesystem::remove(data_path);
        sensor.reset();
    }
};

TEST_F(FakeSensorTesting, IgnoresValuesOutsideRange) {
    sensor->read_data(data_path);
    const auto &readings = sensor->getMeasurements();
    ASSERT_EQ(readings.size(), 3);
    EXPECT_DOUBLE_EQ(readings[0].getRecord(), 4);
    EXPECT_DOUBLE_EQ(readings[1].getRecord(), 6);
    EXPECT_DOUBLE_EQ(readings[2].getRecord(), 9);
}

TEST_F(FakeSensorTesting, RepeatedReadReplacesMeasurements) {
    sensor->read_data(data_path);
    sensor->read_data(data_path);
    EXPECT_EQ(sensor->getMeasurements().size(), 3);
}

TEST_F(FakeSensorTesting, MissingFileLeavesPreviousMeasurements) {
    sensor->read_data(data_path);
    sensor->read_data(data_path + ".missing");
    EXPECT_EQ(sensor->getMeasurements().size(), 3);
}

TEST_F(FakeSensorTesting, KeepsTimestampsOfAcceptedReadings) {
    sensor->read_data(data_path);
    const auto &readings = sensor->getMeasurements();
    ASSERT_EQ(readings.size(), 3);
    EXPECT_EQ(readings[0].getTimeStamp(), "2026-11-16 23:24:51");
    EXPECT_EQ(readings[1].getTimeStamp(), "2026-11-19 23:24:51");
    EXPECT_EQ(readings[2].getTimeStamp(), "2026-11-21 23:24:51");
}

TEST_F(FakeSensorTesting, EmptyFileClearsMeasurements) {
    sensor->read_data(data_path);
    write_to_file({});
    sensor->read_data(data_path);
    const auto &readings = sensor->getMeasurements();
    EXPECT_EQ(readings.size(), 0);
}

TEST_F(FakeSensorTesting, SkipsMalformedLine) {
    write_to_file({"2026-11-13 23:24:51;4",   // correct line
                   "2026-11-13 23:24:52;abc", // invalid line
                   "2026-11-13 23:24:53;7"}); // correct line
    sensor->read_data(data_path);
    const auto &readings = sensor->getMeasurements();
    ASSERT_EQ(readings.size(), 2);
    EXPECT_DOUBLE_EQ(readings[0].getRecord(), 4);
    EXPECT_DOUBLE_EQ(readings[1].getRecord(), 7);
}

TEST_F(FakeSensorTesting, ReconfigureClearsMeasurements) {
    write_to_file({"2026-11-13 23:24:51;4", "2026-11-13 23:24:53;7"});
    sensor->read_data(data_path);
    sensor->setRange(2, 4);

    const auto &readings = sensor->getMeasurements();
    ASSERT_EQ(readings.size(), 0);
}

TEST_F(FakeSensorTesting, ReadsIntegerValuesWithRangeFiltering) {
    write_to_file({"2026-11-13 23:24:51;178",   // w zakresie
                   "2026-11-13 23:24:52;-145",  // ponizej min
                   "2026-11-13 23:24:53;448",   // powyzej max
                   "2026-11-13 23:24:54;75.5",  // obciecie do 75
                   "2026-11-13 23:24:55;0",     // granica dolna
                   "2026-11-13 23:24:56;300"}); // granica gorna

    FakeIntSensor int_sensor("fake_int_sensor");
    int_sensor.setRange(0, 300);
    int_sensor.read_data(data_path);

    const auto &readings = int_sensor.getMeasurements();
    ASSERT_EQ(readings.size(), 4);
    EXPECT_EQ(readings[0].getRecord(), 178);
    EXPECT_EQ(readings[1].getRecord(), 75);
    EXPECT_EQ(readings[2].getRecord(), 0);
    EXPECT_EQ(readings[3].getRecord(), 300);
}

TEST_F(FakeSensorTesting, SkipsLineWithoutSemicolonAndEmptyLine) {
    write_to_file({"2026-11-13 23:24:51;4",   // poprawna
                   "2026-11-13 23:24:52",     // brak ';'
                   "",                        // pusta linia
                   "2026-11-13 23:24:53;7"}); // poprawna

    sensor->read_data(data_path);

    const auto &readings = sensor->getMeasurements();
    ASSERT_EQ(readings.size(), 2);
    EXPECT_DOUBLE_EQ(readings[0].getRecord(), 4);
    EXPECT_DOUBLE_EQ(readings[1].getRecord(), 7);
}

TEST(SensorTest, RangeIsEmptyBeforeConfiguration) {
    FakeDoubleSensor sensor("test_fake_sensor");

    EXPECT_FALSE(sensor.getRange().has_value());
}

TEST_F(FakeSensorTesting, AllMalformedLinesClearMeasurements) {
    sensor->read_data(data_path);
    ASSERT_EQ(sensor->getMeasurements().size(), 3);

    write_to_file({"bez_srednika", "cokolwiek;zle"});
    sensor->read_data(data_path);

    EXPECT_EQ(sensor->getMeasurements().size(), 0);
}

TEST(SensorTest, SetSamplingRateRejectsNonPositive) {
    FakeDoubleSensor sensor("test_fake_sensor");
    EXPECT_THROW(sensor.setSamplingRateHz(0), std::logic_error);
    EXPECT_THROW(sensor.setSamplingRateHz(-1), std::logic_error);
}

TEST(SensorTest, SetSamplingRateStoresValue) {
    FakeDoubleSensor sensor("test_fake_sensor");
    sensor.setSamplingRateHz(10);

    EXPECT_EQ(sensor.getSamplingRateHz(), 10);
}

TEST(SensorTest, SetCalibratedStoresValue) {
    FakeDoubleSensor sensor("test_fake_sensor");
    EXPECT_FALSE(sensor.isCalibrated());

    sensor.setCalibrated(true);

    EXPECT_TRUE(sensor.isCalibrated());
}
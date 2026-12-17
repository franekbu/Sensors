#include "IFilterStrategy.hpp"
#include "Logger.hpp"
#include "Meter.hpp"
#include "NO3Sensor.hpp"
#include "PHSensor.hpp"
#include "Properties.hpp"
#include "SensorConfig.hpp"
#include "SensorFactory.hpp"
#include "TempSensor.hpp"
#include <fstream>
#include <getopt.h>
#include <iomanip>
#include <memory>
#include <vector>

bool parseBool(std::string text) {

    std::transform(text.begin(), text.end(), text.begin(), [](unsigned char c) {
        return static_cast<char>(std::toupper(c));
    });

    if (text == "TRUE") {
        return true;
    } else if (text == "FALSE") {
        return false;
    } else {
        throw std::invalid_argument(text + " is not true/false.");
    }
}

int main(int argc, char *argv[]) {

    std::optional<LogLevel> cli_level;

    std::string config_file = "config.conf";
    bool explicit_config = false;
    struct option long_options[] = {{"help", no_argument, 0, 'h'},
                                    {"log-level", required_argument, 0, 'l'},
                                    {"config", required_argument, 0, 'c'},
                                    {0, 0, 0, 0}};
    int opt;

    while ((opt = getopt_long(argc, argv, "hc:l:", long_options, NULL)) != -1) {
        switch (opt) {
        case 'l':
            cli_level = parseLogLevel(optarg);
            if (cli_level == std::nullopt) {
                std::cerr << "Bledny poziom logowania w flagach" << std::endl;
                return 2;
            }
            break;
        case 'c':
            config_file = optarg;
            explicit_config = true;
            break;
        case 'h':
            std::cout << "Usage: " << argv[0]
                      << " [-c config] [--help] [--config config]\n";
            return 0;
        default:
            std::cerr << "Nieznana flaga: " << opt << std::endl;
            return 2;
        }
    }

    Properties properties;
    try {
        properties.load(config_file);
    } catch (const std::ios_base::failure &e) {
        if (explicit_config) {
            std::cerr << e.what() << std::endl;
            return 1;
        }
        std::cerr << "Warning: " << e.what() << " - uzywam wartosci domyslnych"
                  << std::endl;
    } catch (const std::runtime_error &e) {
        std::cerr << "Runtime error: " << e.what() << std::endl;
        return 1;
    }

    LogLevel log_level = LogLevel::TRACE;
    // Poniewaz nawet jak podano flage level to sprawdzamy czy poprawnie
    // podane w config_file
    if (properties.has("log.level")) {
        auto parsed = parseLogLevel(properties.get("log.level"));
        if (!parsed) {
            std::cerr << "Zly log.level w " << config_file << std::endl;
            return 1;
        }
        log_level = *parsed;
    }
    // ale jesli podalismy flage level to jest ona wazniejsza od config wiec
    // nadpisujemy
    if (cli_level) {
        log_level = *cli_level;
    }

    std::string output = properties.get("log.output", "stderr");

    Logger &mainLog = Logger::instance();
    try {
        mainLog.configure(output, log_level);
    } catch (const std::ios_base::failure &e) {
        std::cerr << e.what() << std::endl;
        return 1;
    } catch (const std::logic_error &e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }

    mainLog.info(std::string("Using config: ") + config_file);
    mainLog.info(std::string("Using log level: ") + toString(log_level));
    mainLog.debug(
        std::string("Wczytane ustawienia:\n" + properties.raport_properties()));

    SensorConfig<double> ph_config;
    SensorConfig<double> temp_config;
    SensorConfig<int> no3_config;
    try {
        ph_config.range =
            Range<double>{std::stod(properties.get("sensor.ph.min", "4")),
                          std::stod(properties.get("sensor.ph.max", "9"))};
        ph_config.calibrated =
            parseBool(properties.get("sensor.ph.calibrated", "false"));
        ph_config.sampling_rate_Hz =
            std::stoi(properties.get("sensor.ph.sampling_rate_Hz", "1"));
        ph_config.filter_type =
            properties.get("sensor.ph.filter_type", "average");

        temp_config.range =
            Range<double>{std::stod(properties.get("sensor.temp.min", "0")),
                          std::stod(properties.get("sensor.temp.max", "40"))};
        temp_config.calibrated =
            parseBool(properties.get("sensor.temp.calibrated", "false"));
        temp_config.sampling_rate_Hz =
            std::stoi(properties.get("sensor.temp.sampling_rate_Hz", "1"));
        temp_config.filter_type =
            properties.get("sensor.temp.filter_type", "average");

        no3_config.range =
            Range<int>{std::stoi(properties.get("sensor.no3.min", "0")),
                       std::stoi(properties.get("sensor.no3.max", "300"))};
        no3_config.calibrated =
            parseBool(properties.get("sensor.no3.calibrated", "false"));
        no3_config.sampling_rate_Hz =
            std::stoi(properties.get("sensor.no3.sampling_rate_Hz", "1"));
        no3_config.filter_type =
            properties.get("sensor.no3.filter_type", "average");
    } catch (const std::invalid_argument &e) {
        Logger::instance().error("Invalid config value: " +
                                 std::string(e.what()));
        return 1;
    } catch (const std::out_of_range &e) {
        Logger::instance().error("Invalid config value: " +
                                 std::string(e.what()));
        return 1;
    }

    PHSensorFactory ph_factory;
    TempSensorFactory temp_factory;
    NO3SensorFactory no3_factory;

    Meter meter = Meter();
    meter += ph_factory.createSensor("PHSensor", ph_config);
    meter += temp_factory.createSensor("TempSensor", temp_config);
    meter += no3_factory.createSensor("NO3Sensor", no3_config);

    meter["PHSensor"]->read_data(
        properties.get("sensor.ph.data", "data/ph_data.txt"));
    std::cout << "Srednia z PHSensor:";
    meter["PHSensor"]->displayFiltered();

    meter["TempSensor"]->read_data(
        properties.get("sensor.temp.data", "data/temp_data.txt"));
    std::cout << "Srednia z TempSensor:";
    meter["TempSensor"]->displayFiltered();

    meter["NO3Sensor"]->read_data(
        properties.get("sensor.no3.data", "data/no3_data.txt"));
    std::cout << "Srednia z NO3Sensor:";
    meter["NO3Sensor"]->displayFiltered();

    return 0;
}

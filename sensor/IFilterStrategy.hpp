#pragma once
#include <algorithm>
#include <vector>

template <typename T> class IFilterStrategy {
  public:
    virtual ~IFilterStrategy() = default;
    virtual double filter(const std::vector<T> &measurements) = 0;
};

template <typename T> class AverageFilter : public IFilterStrategy<T> {
  public:
    double filter(const std::vector<T> &measurements) override {
        if (measurements.empty())
            return 0.0;
        double sum = 0;
        for (double value : measurements)
            sum += value;
        return sum / measurements.size();
    }
};

template <typename T> class MedianFilter : public IFilterStrategy<T> {
  public:
    double filter(const std::vector<T> &measurements) override {
        if (measurements.empty())
            return 0.0;
        std::vector<T> sorted = measurements;
        std::sort(sorted.begin(), sorted.end());
        size_t n = sorted.size();
        if (n % 2 == 0)
            return (sorted[n / 2 - 1] + sorted[n / 2]) / 2.0;
        else
            return sorted[n / 2];
    }
};

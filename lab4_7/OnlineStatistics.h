#pragma once

#include <stdexcept>

template<class T>
class OnlineStatistics {
private:
    int count;
    T sum;
    T minValue;
    T maxValue;
    bool empty;

public:
    OnlineStatistics() {
        count = 0;
        sum = 0;
        empty = true;
    }

    void AddValue(T value) {
        if (empty) {
            minValue = value;
            maxValue = value;
            empty = false;
        } else {
            if (value < minValue) {
                minValue = value;
            }

            if (value > maxValue) {
                maxValue = value;
            }
        }

        sum += value;
        count++;
    }

    int GetCount() const {
        return count;
    }

    T GetSum() const {
        return sum;
    }

    double GetMean() const {
        if (count == 0) {
            throw std::logic_error("No data");
        }

        return (double)sum / count;
    }

    T GetMin() const {
        if (empty) {
            throw std::logic_error("No data");
        }

        return minValue;
    }

    T GetMax() const {
        if (empty) {
            throw std::logic_error("No data");
        }

        return maxValue;
    }
};
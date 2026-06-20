#pragma once

#include <stdexcept>
#include "Generator.h"

template<class T>
class FibonacciGenerator : public Generator<T> {
private:
    T first;
    T second;

public:
    FibonacciGenerator() {
        first = 0;
        second = 1;
    }

    T GetNext() override {
        T value = first;
        T next = first + second;
        first = second;
        second = next;
        return value;
    }

    T Get(const Cardinal& index) override {
        if (!index.IsFinite()) {
            throw std::out_of_range("FibonacciGenerator supports only finite indices");
        }

        int n = index.GetFinitePart();

        if (n == 0) {
            return 0;
        }

        if (n == 1) {
            return 1;
        }

        T prev = 0;
        T current = 1;

        for (int i = 2; i <= n; i++) {
            T next = prev + current;
            prev = current;
            current = next;
        }

        return current;
    }

    bool HasNext() const override {
        return true;
    }

    ~FibonacciGenerator() {}
};
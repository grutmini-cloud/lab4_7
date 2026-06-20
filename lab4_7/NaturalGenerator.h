#pragma once

#include <stdexcept>
#include "Generator.h"

template<class T>
class NaturalGenerator : public Generator<T> {
private:
    T start;
    T current;

public:
    NaturalGenerator(T start = 0) {
        this->start = start;
        current = start;
    }

    T GetNext() override {
        T value = current;
        current++;
        return value;
    }

    T Get(const Cardinal& index) override {
        if (!index.IsFinite()) {
            throw std::out_of_range("NaturalGenerator supports only finite indices");
        }

        return start + index.GetFinitePart();
    }

    bool HasNext() const override {
        return true;
    }

    ~NaturalGenerator() {}
};
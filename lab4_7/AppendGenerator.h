#pragma once

#include <stdexcept>
#include "Generator.h"

template<class T>
class AppendGenerator : public Generator<T> {
private:
    Generator<T>* source;
    T appendedValue;
    Cardinal sourceLength;

public:
    AppendGenerator(Generator<T>* source, T appendedValue, const Cardinal& sourceLength) {
        this->source = source;
        this->appendedValue = appendedValue;
        this->sourceLength = sourceLength;
    }

    T GetNext() override {
        if (source->HasNext()) {
            return source->GetNext();
        }

        if (sourceLength.IsFinite()) {
            T value = appendedValue;
            sourceLength = Cardinal(0, 0);
            return value;
        }

        throw std::out_of_range("Infinite sequence never reaches appended value");
    }

    T Get(const Cardinal& index) override {
        if (index < sourceLength) {
            return source->Get(index);
        }

        if (index == sourceLength) {
            return appendedValue;
        }

        throw std::out_of_range("Index out of range");
    }

    bool HasNext() const override {
        return true;
    }

    ~AppendGenerator() {}
};
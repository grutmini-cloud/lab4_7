#pragma once

#include <stdexcept>
#include "Generator.h"

template<class T>
class PrependGenerator : public Generator<T> {
private:
    Generator<T>* source;
    T prependedValue;
    bool returnedFirst;

public:
    PrependGenerator(Generator<T>* source, T prependedValue) {
        this->source = source;
        this->prependedValue = prependedValue;
        returnedFirst = false;
    }

    T GetNext() override {
        if (!returnedFirst) {
            returnedFirst = true;
            return prependedValue;
        }

        return source->GetNext();
    }

    T Get(const Cardinal& index) override {
        if (!index.IsFinite()) {
            throw std::out_of_range("Finite index required");
        }

        int pos = index.GetFinitePart();

        if (pos == 0) {
            return prependedValue;
        }

        return source->Get(Cardinal(0, pos - 1));
    }

    bool HasNext() const override {
        return !returnedFirst || source->HasNext();
    }

    ~PrependGenerator() {}
};
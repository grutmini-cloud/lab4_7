#pragma once

#include <stdexcept>
#include "Generator.h"

template<class T>
class WhereGenerator : public Generator<T> {
private:
    Generator<T>* source;
    bool (*predicate)(T);

public:
    WhereGenerator(Generator<T>* source, bool (*predicate)(T)) {
        this->source = source;
        this->predicate = predicate;
    }

    T GetNext() override {
        while (source->HasNext()) {
            T value = source->GetNext();

            if (predicate(value)) {
                return value;
            }
        }

        throw std::out_of_range("No matching elements");
    }

    T Get(const Cardinal& index) override {
        if (!index.IsFinite()) {
            throw std::out_of_range("Finite index required");
        }

        int target = index.GetFinitePart();
        int found = 0;
        int sourceIndex = 0;

        while (true) {
            T value = source->Get(Cardinal(0, sourceIndex));

            if (predicate(value)) {
                if (found == target) {
                    return value;
                }

                found++;
            }

            sourceIndex++;
        }
    }

    bool HasNext() const override {
        return source->HasNext();
    }

    ~WhereGenerator() {}
};
#pragma once

#include <stdexcept>
#include "Generator.h"

template<class T>
class ConcatGenerator : public Generator<T> {
private:
    Generator<T>* first;
    Generator<T>* second;

    Cardinal firstLength;
    Cardinal secondLength;

public:
    ConcatGenerator(Generator<T>* first, Generator<T>* second, const Cardinal& firstLength, const Cardinal& secondLength) {
        this->first = first;
        this->second = second;
        this->firstLength = firstLength;
        this->secondLength = secondLength;
    }

    T GetNext() override {
        if (first->HasNext()) {
            return first->GetNext();
        }

        if (second->HasNext()) {
            return second->GetNext();
        }

        throw std::out_of_range("No more elements");
    }

    T Get(const Cardinal& index) override {
        if (index < firstLength) {
            return first->Get(index);
        }

        Cardinal newIndex = index - firstLength;
        return second->Get(newIndex);
    }

    bool HasNext() const override {
        return first->HasNext() or second->HasNext();
    }

    ~ConcatGenerator() {}
};
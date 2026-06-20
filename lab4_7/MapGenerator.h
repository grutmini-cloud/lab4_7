#pragma once

#include "Generator.h"

template<class T>
class MapGenerator : public Generator<T> {
private:
    Generator<T>* source;
    T (*func)(T);

public:
    MapGenerator(Generator<T>* source, T (*func)(T)) {
        this->source = source;
        this->func = func;
    }

    T GetNext() override {
        return func(source->GetNext());
    }

    T Get(const Cardinal& index) override {
        return func(source->Get(index));
    }

    bool HasNext() const override {
        return source->HasNext();
    }

    ~MapGenerator() {}
};
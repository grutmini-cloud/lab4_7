#pragma once

#include <stdexcept>
#include "Generator.h"

template<class T>
class InsertAtGenerator : public Generator<T> {
private:
    Generator<T>* source;//откуда берем
    T insertedValue;//значение
    Cardinal insertIndex;//позиция вставки
    int currentIndex;// текущая позиция для некст
    bool insertedReturned;// выдали ли insertedValue

public:
    InsertAtGenerator(Generator<T>* source, T insertedValue, const Cardinal& insertIndex) {
        this->source = source;
        this->insertedValue = insertedValue;
        this->insertIndex = insertIndex;
        currentIndex = 0;
        insertedReturned = false;
    }

    T GetNext() override {
        if (!insertedReturned && Cardinal(0, currentIndex) == insertIndex) {
            insertedReturned = true;
            currentIndex++;
            return insertedValue;
        }

        currentIndex++;
        return source->GetNext();
    }

    T Get(const Cardinal& index) override {// 3 случая
        if (index < insertIndex) {
            return source->Get(index);
        }

        if (index == insertIndex) {
            return insertedValue;
        }

        Cardinal oldIndex = index - Cardinal(0, 1);
        return source->Get(oldIndex);
    }

    bool HasNext() const override {
        return !insertedReturned || source->HasNext();
    }

    ~InsertAtGenerator() {}
};
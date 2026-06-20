#pragma once

#include "DynamicArray.h"
#include "Cardinal.h"

template<class T>
class SlidingCache {
private:
    DynamicArray<T>* values;
    DynamicArray<Cardinal>* indices;// какому индексу соответствует значение
    int capacity;//размер видимой части
    int size;

public:
    SlidingCache(int capacity = 100) {
        this->capacity = capacity;
        size = 0;

        values = new DynamicArray<T>();
        indices = new DynamicArray<Cardinal>();
    }

    ~SlidingCache() {
        delete values;
        delete indices;
    }

    bool Contains(const Cardinal& index) const {//есть ли индекс в cache
        for (int i = 0; i < size; i++) {
            if (indices->Get(i) == index) {
                return true;
            }
        }

        return false;
    }

    T Get(const Cardinal& index) const {
        for (int i = 0; i < size; i++) {
            if (indices->Get(i) == index) {
                return values->Get(i);
            }
        }

        throw std::out_of_range("Element not found in cache");
    }

    void Add(const Cardinal& index, T value) {
        if (Contains(index)) {
            return;
        }

        if (size < capacity) {
            values->Resize(size + 1);
            indices->Resize(size + 1);

            values->Set(size, value);
            indices->Set(size, index);

            size++;
            return;
        }

        for (int i = 1; i < size; i++) {
            values->Set(i - 1, values->Get(i));
            indices->Set(i - 1, indices->Get(i));
        }

        values->Set(size - 1, value);
        indices->Set(size - 1, index);
    }
};
#pragma once

#include <stdexcept>

template<class T>
class DynamicArray {
private:
    T* data;
    int size;
    int capacity;

public:
    DynamicArray() {
        data = nullptr;
        size = 0;
        capacity = 0;
    }

    DynamicArray(int size) {
        if (size < 0) {
            throw std::invalid_argument("Negative size");
        }

        this->size = size;
        capacity = size;
        data = new T[capacity];
    }

    DynamicArray(T* items, int count) {
        if (count < 0) {
            throw std::invalid_argument("Negative count");
        }

        size = count;
        capacity = count;
        data = new T[capacity];

        for (int i = 0; i < size; i++) {
            data[i] = items[i];
        }
    }

    DynamicArray(const DynamicArray<T>& other) {
        size = other.size;
        capacity = other.capacity;
        data = new T[capacity];

        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
    }

    ~DynamicArray() {
        delete[] data;
    }

    T Get(int index) const {
        if (index < 0 || index >= size) {
            throw std::out_of_range("Index out of range");
        }

        return data[index];
    }

    void Set(int index, T value) {
        if (index < 0 || index >= size) {
            throw std::out_of_range("Index out of range");
        }

        data[index] = value;
    }

    int GetSize() const {
        return size;
    }

    int GetCapacity() const {
        return capacity;
    }

    void Resize(int newSize) {
        if (newSize < 0) {
            throw std::invalid_argument("Negative size");
        }

        if (newSize > capacity) {
            int newCapacity = (capacity == 0) ? 1 : capacity;

            while (newCapacity < newSize) {
                newCapacity *= 2;
            }

            T* newData = new T[newCapacity];

            for (int i = 0; i < size; i++) {
                newData[i] = data[i];
            }

            delete[] data;
            data = newData;
            capacity = newCapacity;
        }

        size = newSize;
    }
};
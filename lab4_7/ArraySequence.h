#pragma once

#include <stdexcept>
#include "Sequence.h"
#include "DynamicArray.h"

template<class T>
class ArraySequence : public Sequence<T> {
private:
    DynamicArray<T>* items;

public:
    ArraySequence() {
        items = new DynamicArray<T>();
    }

    ArraySequence(T* array, int count) {
        items = new DynamicArray<T>(array, count);
    }

    ArraySequence(const ArraySequence<T>& other) {
        items = new DynamicArray<T>(*other.items);
    }

    ~ArraySequence() {
        delete items;
    }

    T GetFirst() override {
        if (items->GetSize() == 0) {
            throw std::out_of_range("Sequence is empty");
        }

        return items->Get(0);
    }

    T GetLast() override {
        if (items->GetSize() == 0) {
            throw std::out_of_range("Sequence is empty");
        }

        return items->Get(items->GetSize() - 1);
    }

    T Get(const Cardinal& index) override {
        if (!index.IsFinite()) {
            throw std::out_of_range("ArraySequence supports only finite indices");
        }

        return items->Get(index.GetFinitePart());
    }

    Cardinal GetLength() const override {
        return Cardinal(0, items->GetSize());
    }

    Sequence<T>* Append(T item) override {
        items->Resize(items->GetSize() + 1);
        items->Set(items->GetSize() - 1, item);
        return this;
    }

    Sequence<T>* Prepend(T item) override {
        int oldSize = items->GetSize();
        items->Resize(oldSize + 1);

        for (int i = oldSize; i > 0; i--) {
            items->Set(i, items->Get(i - 1));
        }

        items->Set(0, item);
        return this;
    }

    Sequence<T>* InsertAt(T item, const Cardinal& index) override {
        if (!index.IsFinite()) {
            throw std::out_of_range("Finite index required");
        }

        int pos = index.GetFinitePart();
        int oldSize = items->GetSize();

        if (pos < 0 or pos > oldSize) {
            throw std::out_of_range("Index out of range");
        }

        items->Resize(oldSize + 1);

        for (int i = oldSize; i > pos; i--) {
            items->Set(i, items->Get(i - 1));
        }

        items->Set(pos, item);
        return this;
    }

    Sequence<T>* Concat(Sequence<T>* other) override {
        int oldSize = items->GetSize();
        int otherSize = other->GetLength().GetFinitePart();

        items->Resize(oldSize + otherSize);

        for (int i = 0; i < otherSize; i++) {
            items->Set(oldSize + i, other->Get(Cardinal(0, i)));
        }

        return this;
    }

    Sequence<T>* GetSubsequence(const Cardinal& startIndex, const Cardinal& endIndex) override {
        if (!startIndex.IsFinite() or !endIndex.IsFinite()) {
            throw std::out_of_range("Finite indices required");
        }

        int start = startIndex.GetFinitePart();
        int end = endIndex.GetFinitePart();

        if (start < 0 or end >= items->GetSize() or start > end) {
            throw std::out_of_range("Invalid indices");
        }

        ArraySequence<T>* result = new ArraySequence<T>();

        for (int i = start; i <= end; i++) {
            result->Append(items->Get(i));
        }

        return result;
    }

    Sequence<T>* Map(T (*func)(T)) override {
        for (int i = 0; i < items->GetSize(); i++) {
            items->Set(i, func(items->Get(i)));
        }

        return this;
    }

    Sequence<T>* Where(bool (*predicate)(T)) override {
        ArraySequence<T>* result = new ArraySequence<T>();

        for (int i = 0; i < items->GetSize(); i++) {
            T value = items->Get(i);

            if (predicate(value)) {
                result->Append(value);
            }
        }

        return result;
    }
};
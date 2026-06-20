#pragma once

#include "Cardinal.h"

template<class T>
class Sequence {
public:
    virtual T GetFirst() = 0;

    virtual T GetLast() = 0;

    virtual T Get(const Cardinal& index) = 0;

    virtual Cardinal GetLength() const = 0;

    virtual Sequence<T>* Append(T item) = 0;

    virtual Sequence<T>* Prepend(T item) = 0;

    virtual Sequence<T>* InsertAt(T item, const Cardinal& index) = 0;

    virtual Sequence<T>* Concat(Sequence<T>* other) = 0;

    virtual Sequence<T>* GetSubsequence(const Cardinal& startIndex, const Cardinal& endIndex) = 0;

    virtual Sequence<T>* Map(T (*func)(T)) = 0;

    virtual Sequence<T>* Where(bool (*predicate)(T)) = 0;

    virtual ~Sequence() {}
};
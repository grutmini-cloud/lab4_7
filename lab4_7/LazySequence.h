#pragma once

#include "AppendGenerator.h"
#include "ConcatGenerator.h"
#include "Sequence.h"
#include "Generator.h"
#include "InsertAtGenerator.h"
#include "MapGenerator.h"
#include "PrependGenerator.h"
#include "SlidingCache.h"
#include "WhereGenerator.h"

template<class T>
class LazySequence : public Sequence<T> {
private:
    Generator<T>* generator;//умеет вычислять элементы
    SlidingCache<T>* cache;// хранит элементы
    Cardinal length;// омега плюс чтото

public:
    LazySequence(Generator<T>* generator, const Cardinal& length) {
        this->generator = generator;
        this->length = length;
        cache = new SlidingCache<T>(100);
    }

    ~LazySequence() {
        delete generator;
        delete cache;
    }

    T GetFirst() override {
        return Get(Cardinal(0, 0));
    }

    T GetLast() override {
        return Get(length - Cardinal(0, 1));
    }

    T Get(const Cardinal& index) override {
        if (cache->Contains(index)) {
            return cache->Get(index);
        }

        T value = generator->Get(index);
        cache->Add(index, value);

        return value;
    }

    Cardinal GetLength() const override {
        return length;
    }


    Sequence<T>* Append(T item) override {
        generator = new AppendGenerator<T>(generator, item, length);
        length = length + Cardinal(0, 1);
        return this;
    }

    Sequence<T>* Prepend(T item) override {
        generator = new PrependGenerator<T>(generator, item);
        length = length + Cardinal(0, 1);
        return this;
    }

    Sequence<T>* InsertAt(T item, const Cardinal& index) override {
        generator = new InsertAtGenerator<T>(generator, item, index);
        length = length + Cardinal(0, 1);
        return this;
    }

    Sequence<T>* Concat(Sequence<T>* other) override {
        LazySequence<T>* otherLazy = dynamic_cast<LazySequence<T>*>(other);

        if (otherLazy == nullptr) {
            throw std::invalid_argument("Concat requires LazySequence");
        }

        generator = new ConcatGenerator<T>(generator,otherLazy->generator,length,otherLazy->length);

        length = length + otherLazy->length;
        return this;
    }

    Sequence<T>* Map(T (*func)(T)) override {
        generator = new MapGenerator<T>(generator, func);
        return this;
    }

    Sequence<T>* Where(bool (*predicate)(T)) override {
        generator = new WhereGenerator<T>(generator, predicate);
        return this;
    }

    Sequence<T>* GetSubsequence(const Cardinal& start, const Cardinal& end) override {
        throw std::logic_error("Not implemented");
    }
};

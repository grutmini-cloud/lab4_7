#pragma once

#include <cassert>
#include <iostream>

#include "DynamicArray.h"
#include "Cardinal.h"
#include "NaturalGenerator.h"
#include "FibonacciGenerator.h"
#include "ConcatGenerator.h"
#include "MapGenerator.h"
#include "AppendGenerator.h"
#include "PrependGenerator.h"
#include "InsertAtGenerator.h"
#include "LazySequence.h"
#include "OnlineStatistics.h"

int Square(int x) {
    return x * x;
}

void TestDynamicArray() {
    DynamicArray<int> arr;

    arr.Resize(3);
    arr.Set(0, 10);
    arr.Set(1, 20);
    arr.Set(2, 30);

    assert(arr.GetSize() == 3);
    assert(arr.Get(0) == 10);
    assert(arr.Get(1) == 20);
    assert(arr.Get(2) == 30);
}

void TestCardinalFinite() {
    Cardinal a(0, 5);
    Cardinal b(0, 3);

    assert(a + b == Cardinal(0, 8));
    assert(a - b == Cardinal(0, 2));
    assert(b < a);
}

void TestCardinalOmega() {
    Cardinal omega(1, 0);
    Cardinal omegaPlus3(1, 3);

    assert(omega < omegaPlus3);
    assert(omega + Cardinal(0, 1) == Cardinal(1, 1));
}

void TestNaturalGenerator() {
    NaturalGenerator<int> gen(0);

    assert(gen.Get(Cardinal(0, 0)) == 0);
    assert(gen.Get(Cardinal(0, 5)) == 5);
    assert(gen.Get(Cardinal(0, 100)) == 100);
}

void TestFibonacciGenerator() {
    FibonacciGenerator<int> gen;

    assert(gen.Get(Cardinal(0, 0)) == 0);
    assert(gen.Get(Cardinal(0, 1)) == 1);
    assert(gen.Get(Cardinal(0, 2)) == 1);
    assert(gen.Get(Cardinal(0, 6)) == 8);
}

void TestMapGenerator() {
    NaturalGenerator<int>* source = new NaturalGenerator<int>(1);
    MapGenerator<int> gen(source, Square);

    assert(gen.Get(Cardinal(0, 0)) == 1);
    assert(gen.Get(Cardinal(0, 1)) == 4);
    assert(gen.Get(Cardinal(0, 2)) == 9);

    delete source;
}

void TestAppendGeneratorOmega() {
    NaturalGenerator<int>* source = new NaturalGenerator<int>(0);

    AppendGenerator<int> gen(
        source,
        999,
        Cardinal(1, 0)
    );

    assert(gen.Get(Cardinal(0, 10)) == 10);
    assert(gen.Get(Cardinal(1, 0)) == 999);

    delete source;
}

void TestPrependGenerator() {
    NaturalGenerator<int>* source = new NaturalGenerator<int>(10);
    PrependGenerator<int> gen(source, 5);

    assert(gen.Get(Cardinal(0, 0)) == 5);
    assert(gen.Get(Cardinal(0, 1)) == 10);
    assert(gen.Get(Cardinal(0, 2)) == 11);

    delete source;
}

void TestInsertAtGenerator() {
    NaturalGenerator<int>* source = new NaturalGenerator<int>(10);

    InsertAtGenerator<int> gen(
        source,
        999,
        Cardinal(0, 2)
    );

    assert(gen.Get(Cardinal(0, 0)) == 10);
    assert(gen.Get(Cardinal(0, 1)) == 11);
    assert(gen.Get(Cardinal(0, 2)) == 999);
    assert(gen.Get(Cardinal(0, 3)) == 12);

    delete source;
}

void TestConcatFinite() {
    NaturalGenerator<int>* first = new NaturalGenerator<int>(0);
    NaturalGenerator<int>* second = new NaturalGenerator<int>(100);

    ConcatGenerator<int> gen(
        first,
        second,
        Cardinal(0, 5),
        Cardinal(0, 5)
    );

    assert(gen.Get(Cardinal(0, 0)) == 0);
    assert(gen.Get(Cardinal(0, 4)) == 4);
    assert(gen.Get(Cardinal(0, 5)) == 100);

    delete first;
    delete second;
}

void TestConcatOmega() {
    NaturalGenerator<int>* first = new NaturalGenerator<int>(0);
    NaturalGenerator<int>* second = new NaturalGenerator<int>(1000);

    ConcatGenerator<int> gen(first,second,Cardinal(1, 0),Cardinal(1, 0));

    assert(gen.Get(Cardinal(0, 50)) == 50);
    assert(gen.Get(Cardinal(1, 0)) == 1000);
    assert(gen.Get(Cardinal(1, 3)) == 1003);

    delete first;
    delete second;
}

void TestStatistics() {
    OnlineStatistics<int> stats;

    stats.AddValue(10);
    stats.AddValue(20);
    stats.AddValue(5);

    assert(stats.GetCount() == 3);
    assert(stats.GetSum() == 35);
    assert(stats.GetMin() == 5);
    assert(stats.GetMax() == 20);

    double mean = stats.GetMean();
    assert(mean > 11.6 && mean < 11.7);
}

void TestLazySequence() {
    auto* gen = new NaturalGenerator<int>(0);
    LazySequence<int> seq(gen, Cardinal(1, 0));

    assert(seq.Get(Cardinal(0, 0)) == 0);
    assert(seq.Get(Cardinal(0, 20)) == 20);
}

void TestLazyAppendOmega() {
    auto* gen = new NaturalGenerator<int>(0);
    LazySequence<int> seq(gen, Cardinal(1, 0));

    seq.Append(999);

    assert(seq.Get(Cardinal(0, 10)) == 10);
    assert(seq.Get(Cardinal(1, 0)) == 999);
}

void TestTripleConcatOmega() {
    NaturalGenerator<int>* a = new NaturalGenerator<int>(0);
    NaturalGenerator<int>* b = new NaturalGenerator<int>(100);
    NaturalGenerator<int>* c = new NaturalGenerator<int>(1000);

    ConcatGenerator<int>* ab = new ConcatGenerator<int>(
        a,
        b,
        Cardinal(1, 0),
        Cardinal(1, 0)
    );

    ConcatGenerator<int> abc(
        ab,
        c,
        Cardinal(2, 0),
        Cardinal(1, 0)
    );

    assert(abc.Get(Cardinal(0, 5)) == 5);
    assert(abc.Get(Cardinal(1, 0)) == 100);
    assert(abc.Get(Cardinal(1, 3)) == 103);
    assert(abc.Get(Cardinal(2, 0)) == 1000);
    assert(abc.Get(Cardinal(2, 2)) == 1002);

    delete ab;
    delete c;
}

void RunAllTests() {

    TestDynamicArray();
    TestCardinalFinite();
    TestCardinalOmega();
    TestNaturalGenerator();
    TestFibonacciGenerator();
    TestMapGenerator();
    TestAppendGeneratorOmega();
    TestPrependGenerator();
    TestInsertAtGenerator();
    TestConcatFinite();
    TestConcatOmega();
    TestStatistics();
    TestLazySequence();
    TestLazyAppendOmega();
    TestTripleConcatOmega();

    std::cout << "ALL TESTS PASSED\n";
}
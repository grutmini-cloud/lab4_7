#pragma once

#include <iostream>

#include "Tests.h"
#include "LazySequence.h"
#include "NaturalGenerator.h"
#include "ConcatGenerator.h"
#include "OnlineStatistics.h"

using namespace std;

void ShowSequenceMenu() {
    LazySequence<int> seq(
        new NaturalGenerator<int>(0),
        Cardinal(1, 0)
    );

    int choice = 0;

    while (choice != 7) {
        cout << "\n===== LAZY SEQUENCE MENU =====\n";
        cout << "1. Get element by finite index\n";
        cout << "2. Append element\n";
        cout << "3. Prepend element\n";
        cout << "4. InsertAt\n";
        cout << "5. Get omega element\n";
        cout << "6. Triple concat demo\n";
        cout << "7. Back\n";
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1) {
            int index;
            cout << "Enter index: ";
            cin >> index;

            cout << "Value = "
                 << seq.Get(Cardinal(0, index))
                 << endl;
        }

        else if (choice == 2) {
            int value;
            cout << "Value: ";
            cin >> value;

            seq.Append(value);
            cout << "Element appended\n";
        }

        else if (choice == 3) {
            int value;
            cout << "Value: ";
            cin >> value;

            seq.Prepend(value);
            cout << "Element prepended\n";
        }

        else if (choice == 4) {
            int value;
            int index;

            cout << "Value: ";
            cin >> value;

            cout << "Index: ";
            cin >> index;

            seq.InsertAt(value, Cardinal(0, index));
            cout << "Element inserted\n";
        }

        else if (choice == 5) {
            try {
                cout << "Omega element = "
                     << seq.Get(Cardinal(1, 0))
                     << endl;
            }
            catch (...) {
                cout << "Omega element not available yet\n";
            }
        }

        else if (choice == 6) {
            NaturalGenerator<int>* a = new NaturalGenerator<int>(0);
            NaturalGenerator<int>* b = new NaturalGenerator<int>(100);
            NaturalGenerator<int>* c = new NaturalGenerator<int>(1000);

            ConcatGenerator<int>* ab =
                new ConcatGenerator<int>(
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

            cout << "\nTriple concat demo:\n";
            cout << "Element 5 = "
                 << abc.Get(Cardinal(0, 5))
                 << endl;

            cout << "Element omega = "
                 << abc.Get(Cardinal(1, 0))
                 << endl;

            cout << "Element omega+3 = "
                 << abc.Get(Cardinal(1, 3))
                 << endl;

            cout << "Element 2omega = "
                 << abc.Get(Cardinal(2, 0))
                 << endl;

            cout << "Element 2omega+2 = "
                 << abc.Get(Cardinal(2, 2))
                 << endl;

            delete ab;
            delete c;
        }
    }
}

void ShowStatisticsMenu() {
    OnlineStatistics<int> stats;

    int n;
    cout << "\nHow many numbers? ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        int value;
        cout << "Value " << i + 1 << ": ";
        cin >> value;

        stats.AddValue(value);
    }

    cout << "\n===== STATISTICS =====\n";
    cout << "Count: " << stats.GetCount() << endl;
    cout << "Sum: " << stats.GetSum() << endl;
    cout << "Mean: " << stats.GetMean() << endl;
    cout << "Min: " << stats.GetMin() << endl;
    cout << "Max: " << stats.GetMax() << endl;
}

void RunUI() {
    int choice = 0;

    while (choice != 4) {
        cout << "\n========== LAB 4 ==========\n";
        cout << "1. Run tests\n";
        cout << "2. Lazy sequence demo\n";
        cout << "3. Online statistics demo\n";
        cout << "4. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1) {
            try {
                RunAllTests();
            }
            catch (const exception& e) {
                cout << "Test failed: " << e.what() << endl;
            }
            catch (...) {
                cout << "Unknown test error\n";
            }
        }

        else if (choice == 2) {
            ShowSequenceMenu();
        }

        else if (choice == 3) {
            ShowStatisticsMenu();
        }
    }
}
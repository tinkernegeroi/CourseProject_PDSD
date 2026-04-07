#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <windows.h>
#include <chrono>

// ===== структуры =====
#include "ListStruct.h"
#include "MyList.h"
#include "ListSTL.h"
#include "SetSTL.h"
#include "ArraySTL.h"
#include "PriorityQueueSTL.h"

using namespace std;

// ===== таблица =====
const int COL0 = 20;
const int COL1 = 20;
const int COL2 = 14;
const int COL3 = 8;
const int COL4 = 8;
const int COL5 = 10;
const int COL6 = 14;

void printSeparator() {
    cout << string(COL0, '-')
        << "+" << string(COL1, '-')
        << "+" << string(COL2, '-')
        << "+" << string(COL3, '-')
        << "+" << string(COL4, '-')
        << "+" << string(COL5, '-')
        << "+" << string(COL6, '-')
        << "+" << endl;
}

void printRow(const string& c0, const string& c1 = "", const string& c2 = "",
    const string& c3 = "", const string& c4 = "", const string& c5 = "", const string& c6 = "") {

    cout << left
        << setw(COL0) << c0 << "|"
        << setw(COL1) << c1 << "|"
        << setw(COL2) << c2 << "|"
        << setw(COL3) << c3 << "|"
        << setw(COL4) << c4 << "|"
        << setw(COL5) << c5 << "|"
        << setw(COL6) << c6 << "|"
        << endl;
}

// ===== ввод =====
int readInt(const string& prompt) {
    while (true) {
        cout << prompt;
        string input;
        getline(cin, input);

        try {
            size_t pos;
            int value = stoi(input, &pos);

            if (pos != input.size() || value < 0)
                throw exception();

            return value;
        }
        catch (...) {
            cout << "Ошибка: неправильный формат ввода, введено: " << input << " Повторите ввод." << endl;
        }
    }
}

// ===== замер времени =====
template<typename Func>
long long measure(Func f) {
    auto start = chrono::high_resolution_clock::now();
    f();
    auto end = chrono::high_resolution_clock::now();
    return chrono::duration_cast<chrono::microseconds>(end - start).count();
}

int main() {
    setlocale(LC_ALL, "Russian");
    system("color F0");


    const int MIN_VALUE = 0;
    const int MAX_VALUE = 300000;

    cout << "Песков Р. С. 24ВП1. Курсовая работа ПДСД\n\n";

    int sizeA = readInt("Введите мощность множества A: ");
    int sizeB = readInt("Введите мощность множества B: ");

    // ===== создание =====
    Set* A_ls = create(sizeA, MIN_VALUE, MAX_VALUE);
    Set* B_ls = create(sizeB, MIN_VALUE, MAX_VALUE);

    MyList A_ml, B_ml;
    A_ml.create(sizeA, MIN_VALUE, MAX_VALUE, 'A');
    B_ml.create(sizeB, MIN_VALUE, MAX_VALUE, 'B');

    ListSTL A_list, B_list;
    A_list.create(sizeA, MIN_VALUE, MAX_VALUE, 'A');
    B_list.create(sizeB, MIN_VALUE, MAX_VALUE, 'B');

    SetSTL A_set, B_set;
    A_set.create(sizeA, MIN_VALUE, MAX_VALUE, 'A');
    B_set.create(sizeB, MIN_VALUE, MAX_VALUE, 'B');

    ArraySTL A_arr, B_arr;
    A_arr.create(sizeA, MIN_VALUE, MAX_VALUE, 'A');
    B_arr.create(sizeB, MIN_VALUE, MAX_VALUE, 'B');

    PriorityQueueSTL A_pq, B_pq;
    A_pq.create(sizeA, MIN_VALUE, MAX_VALUE, 'A');
    B_pq.create(sizeB, MIN_VALUE, MAX_VALUE, 'B');

    // ===== таблица =====
    printSeparator();
    printRow("", "Односвязный список", "Класс список", "List", "Set", "Array", "priority_queue");
    printSeparator();

    vector<string> ops = {
        "Создание множества",
        "Мощность",
        "Подмножество А-А",
        "Подмножество В-А",
        "Равенство А-А",
        "Равенство В-А",
        "Объединение",
        "Пересечение",
        "Разность А-В",
        "Разность В-А",
        "Симмет. разность"
    };

    for (const auto& op : ops) {

        if (op == "Создание множества") {
            printRow(op,
                to_string(measure([&]() { Set* t = create(sizeA, MIN_VALUE, MAX_VALUE); clear(t); })),
                to_string(measure([&]() { MyList t; t.create(sizeA, MIN_VALUE, MAX_VALUE, 'A'); })),
                to_string(measure([&]() { ListSTL t; t.create(sizeA, MIN_VALUE, MAX_VALUE, 'A'); })),
                to_string(measure([&]() { SetSTL t; t.create(sizeA, MIN_VALUE, MAX_VALUE, 'A'); })),
                to_string(measure([&]() { ArraySTL t; t.create(sizeA, MIN_VALUE, MAX_VALUE, 'A'); })),
                to_string(measure([&]() { PriorityQueueSTL t; t.create(sizeA, MIN_VALUE, MAX_VALUE, 'A'); }))
            );
        }

        else if (op == "Мощность") {
            printRow(op,
                to_string(measure([&]() { calculatePower(A_ls); })),
                to_string(measure([&]() { A_ml.calculatePower(); })),
                to_string(measure([&]() { A_list.calculatePower(); })),
                to_string(measure([&]() { A_set.calculatePower(); })),
                to_string(measure([&]() { A_arr.calculatePower(); })),
                to_string(measure([&]() { A_pq.calculatePower(); }))
            );
        }

        else if (op == "Подмножество А-А") {
            printRow(op,
                to_string(measure([&]() { isSubset(A_ls, A_ls); })),
                to_string(measure([&]() { A_ml.isSubset(A_ml); })),
                to_string(measure([&]() { A_list.isSubset(A_list); })),
                to_string(measure([&]() { A_set.isSubset(A_set); })),
                to_string(measure([&]() { A_arr.isSubset(A_arr); })),
                to_string(measure([&]() { A_pq.isSubset(A_pq); }))
            );
        }

        else if (op == "Подмножество В-А") {
            printRow(op,
                to_string(measure([&]() { isSubset(B_ls, A_ls); })),
                to_string(measure([&]() { B_ml.isSubset(A_ml); })),
                to_string(measure([&]() { B_list.isSubset(A_list); })),
                to_string(measure([&]() { B_set.isSubset(A_set); })),
                to_string(measure([&]() { B_arr.isSubset(A_arr); })),
                to_string(measure([&]() { B_pq.isSubset(A_pq); }))
            );
        }

        else if (op == "Равенство А-А") {
            printRow(op,
                to_string(measure([&]() { isEqualSet(A_ls, A_ls); })),
                to_string(measure([&]() { A_ml.isEqualSet(A_ml); })),
                to_string(measure([&]() { A_list.isEqualSet(A_list); })),
                to_string(measure([&]() { A_set.isEqualSet(A_set); })),
                to_string(measure([&]() { A_arr.isEqualSet(A_arr); })),
                to_string(measure([&]() { A_pq.isEqualSet(A_pq); }))
            );
        }

        else if (op == "Равенство В-А") {
            printRow(op,
                to_string(measure([&]() { isEqualSet(B_ls, A_ls); })),
                to_string(measure([&]() { B_ml.isEqualSet(A_ml); })),
                to_string(measure([&]() { B_list.isEqualSet(A_list); })),
                to_string(measure([&]() { B_set.isEqualSet(A_set); })),
                to_string(measure([&]() { B_arr.isEqualSet(A_arr); })),
                to_string(measure([&]() { B_pq.isEqualSet(A_pq); }))
            );
        }

        else if (op == "Объединение") {
            printRow(op,
                to_string(measure([&]() { Set* t = uniteSet(A_ls, B_ls); clear(t); })),
                to_string(measure([&]() { A_ml.uniteSet(B_ml); })),
                to_string(measure([&]() { A_list.uniteSet(B_list); })),
                to_string(measure([&]() { A_set.uniteSet(B_set); })),
                to_string(measure([&]() { A_arr.uniteSet(B_arr); })),
                to_string(measure([&]() { A_pq.uniteSet(B_pq); }))
            );
        }

        else if (op == "Пересечение") {
            printRow(op,
                to_string(measure([&]() { Set* t = intersectionSet(A_ls, B_ls); clear(t); })),
                to_string(measure([&]() { A_ml.intersectionSet(B_ml); })),
                to_string(measure([&]() { A_list.intersectionSet(B_list); })),
                to_string(measure([&]() { A_set.intersectionSet(B_set); })),
                to_string(measure([&]() { A_arr.intersectionSet(B_arr); })),
                to_string(measure([&]() { A_pq.intersectionSet(B_pq); }))
            );
        }

        else if (op == "Разность А-В") {
            printRow(op,
                to_string(measure([&]() { Set* t = difference(A_ls, B_ls); clear(t); })),
                to_string(measure([&]() { A_ml.difference(B_ml); })),
                to_string(measure([&]() { A_list.difference(B_list); })),
                to_string(measure([&]() { A_set.difference(B_set); })),
                to_string(measure([&]() { A_arr.difference(B_arr); })),
                to_string(measure([&]() { A_pq.difference(B_pq); }))
            );
        }

        else if (op == "Разность В-А") {
            printRow(op,
                to_string(measure([&]() { Set* t = difference(B_ls, A_ls); clear(t); })),
                to_string(measure([&]() { B_ml.difference(A_ml); })),
                to_string(measure([&]() { B_list.difference(A_list); })),
                to_string(measure([&]() { B_set.difference(A_set); })),
                to_string(measure([&]() { B_arr.difference(A_arr); })),
                to_string(measure([&]() { B_pq.difference(A_pq); }))
            );
        }

        else if (op == "Симмет. разность") {
            printRow(op,
                to_string(measure([&]() { Set* t = symmetricDifference(A_ls, B_ls); clear(t); })),
                to_string(measure([&]() { A_ml.symmetricDifference(B_ml); })),
                to_string(measure([&]() { A_list.symmetricDifference(B_list); })),
                to_string(measure([&]() { A_set.symmetricDifference(B_set); })),
                to_string(measure([&]() { A_arr.symmetricDifference(B_arr); })),
                to_string(measure([&]() { A_pq.symmetricDifference(B_pq); }))
            );
        }

        printSeparator();
    }

    // очистка памяти
    clear(A_ls);
    clear(B_ls);

    return 0;
}
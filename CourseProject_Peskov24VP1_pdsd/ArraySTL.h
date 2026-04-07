#pragma once
#include <iostream>
#include <string>
#include <array>

#define ARRAY_SIZE 10000

class ArraySTL {
private:
    std::array<int, ARRAY_SIZE> data;
    size_t count;
public:
    // F1
    ArraySTL();
    // F8
    ~ArraySTL();
    // F2
    bool isEmpty() const;
    // F3
    bool containsElement(int value) const;
    // F4
    bool add(int value);
    // F5
    void create(int count, int min, int max, char setChar);
    // F6
    int calculatePower() const;
    // F7
    std::string out(const std::string& delimiter) const;
    // F9
    bool isSubset(const ArraySTL& other) const;
    // F10
    bool isEqualSet(const ArraySTL& other) const;
    // F11
    ArraySTL uniteSet(const ArraySTL& other) const;
    // F12
    ArraySTL intersectionSet(const ArraySTL& other) const;
    // F13
    ArraySTL difference(const ArraySTL& other) const;
    // F14
    ArraySTL symmetricDifference(const ArraySTL& other) const;
};
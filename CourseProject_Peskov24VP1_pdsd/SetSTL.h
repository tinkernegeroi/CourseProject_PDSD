#pragma once
#include <iostream>
#include <string>
#include <set>

class SetSTL {
private:
    std::set<int> data;
public:
    // F1
    SetSTL();
    // F8
    ~SetSTL();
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
    bool isSubset(const SetSTL& other) const;
    // F10
    bool isEqualSet(const SetSTL& other) const;
    // F11
    SetSTL uniteSet(const SetSTL& other) const;
    // F12
    SetSTL intersectionSet(const SetSTL& other) const;
    // F13
    SetSTL difference(const SetSTL& other) const;
    // F14
    SetSTL symmetricDifference(const SetSTL& other) const;
};
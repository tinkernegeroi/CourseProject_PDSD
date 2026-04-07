#pragma once
#include <iostream>
#include <string>
#include <list>

class ListSTL {
private:
    std::list<int> data;
public:
    // F1
    ListSTL();
    // F8
    ~ListSTL();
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
    bool isSubset(const ListSTL& other) const;
    // F10
    bool isEqualSet(const ListSTL& other) const;
    // F11
    ListSTL uniteSet(const ListSTL& other) const;
    // F12
    ListSTL intersectionSet(const ListSTL& other) const;
    // F13
    ListSTL difference(const ListSTL& other) const;
    // F14
    ListSTL symmetricDifference(const ListSTL& other) const;
};
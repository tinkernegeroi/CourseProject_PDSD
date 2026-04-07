#pragma once
#include <iostream>
#include <string>
#include <queue>

class PriorityQueueSTL {
private:
    std::priority_queue<int> data;
public:
    // F1
    PriorityQueueSTL();
    // F8
    ~PriorityQueueSTL();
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
    bool isSubset(const PriorityQueueSTL& other) const;
    // F10
    bool isEqualSet(const PriorityQueueSTL& other) const;
    // F11
    PriorityQueueSTL uniteSet(const PriorityQueueSTL& other) const;
    // F12
    PriorityQueueSTL intersectionSet(const PriorityQueueSTL& other) const;
    // F13
    PriorityQueueSTL difference(const PriorityQueueSTL& other) const;
    // F14
    PriorityQueueSTL symmetricDifference(const PriorityQueueSTL& other) const;
};
#pragma once
#include <iostream>
#include <string>

struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};

class MyList {
private:
    Node* head;
public:
    // F1
    MyList();
    // F8
    ~MyList();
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
    bool isSubset(const MyList& other) const;
    // F10
    bool isEqualSet(const MyList& other) const;
    // F11
    MyList uniteSet(const MyList& other) const;
    // F12
    MyList intersectionSet(const MyList& other) const;
    // F13
    MyList difference(const MyList& other) const;
    // F14
    MyList symmetricDifference(const MyList& other) const;
};
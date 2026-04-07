#pragma once
#include <iostream>

struct Set {
    int value;
    Set* next;
};

Set* createEmpty();
bool isEmpty(Set* firstElement);
bool containsElement(Set* firstElement, int value);
Set* add(Set* firstElement, int value);
Set* create(int count, int min, int max);
int calculatePower(Set* firstElement);
std::string out(Set* firstElement, const std::string& delimiter);
Set* clear(Set* firstElement);
bool isSubset(Set* A, Set* B);
bool isEqualSet(Set* A, Set* B);
Set* uniteSet(Set* A, Set* B);
Set* intersectionSet(Set* A, Set* B);
Set* difference(Set* A, Set* B);
Set* symmetricDifference(Set* A, Set* B);
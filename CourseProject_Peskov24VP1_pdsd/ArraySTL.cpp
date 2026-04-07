#include "ArraySTL.h"
#include <cstdlib>
#include <ctime>
#include <algorithm>

// F1
ArraySTL::ArraySTL() : count(0) {
    data.fill(0);
}

// F8
ArraySTL::~ArraySTL() {
    count = 0;
    data.fill(0);
}

// F2
bool ArraySTL::isEmpty() const {
    return count == 0;
}

// F3
bool ArraySTL::containsElement(int value) const {
    for (size_t i = 0; i < count; i++) {
        if (data[i] == value)
            return true;
    }
    return false;
}

// F4 - добавление только уникальных элементов
bool ArraySTL::add(int value) {
    if (containsElement(value))
        return false;
    if (count >= ARRAY_SIZE)
        return false;
    data[count++] = value;
    return true;
}

// F5
void ArraySTL::create(int cnt, int min, int max, char setChar) {
    if (cnt > (max - min + 1)) {
        std::cout << "–азмер больше диапазона значений" << std::endl;
        return;
    }
    std::srand(std::time(nullptr));
    int currentCount = 0;
    if (setChar == 'A') {
        while (currentCount < cnt) {
            int value = min + std::rand() % (max - min + 1);
            if (value % 10 < 4)
                continue;
            if (add(value))
                currentCount++;
        }
    }
    if (setChar == 'B') {
        while (currentCount < cnt) {
            int value = min + std::rand() % (max - min + 1);
            if (value % 10 > 8)
                continue;
            if (add(value))
                currentCount++;
        }
    }
}

// F6
int ArraySTL::calculatePower() const {
    return static_cast<int>(count);
}

// F7
std::string ArraySTL::out(const std::string& delimiter) const {
    std::string outString;
    for (size_t i = 0; i < count; i++) {
        if (i != 0)
            outString += delimiter;
        outString += std::to_string(data[i]);
    }
    return outString;
}

// F9
bool ArraySTL::isSubset(const ArraySTL& other) const {
    if (isEmpty())
        return true;
    if (other.isEmpty())
        return false;
    for (size_t i = 0; i < count; i++) {
        if (!other.containsElement(data[i]))
            return false;
    }
    return true;
}

// F10
bool ArraySTL::isEqualSet(const ArraySTL& other) const {
    return isSubset(other) && other.isSubset(*this);
}

// F11
ArraySTL ArraySTL::uniteSet(const ArraySTL& other) const {
    ArraySTL newSet;
    for (size_t i = 0; i < count; i++)
        newSet.add(data[i]);
    for (size_t i = 0; i < other.count; i++)
        newSet.add(other.data[i]);
    return newSet;
}

// F12
ArraySTL ArraySTL::intersectionSet(const ArraySTL& other) const {
    ArraySTL newSet;
    for (size_t i = 0; i < count; i++) {
        if (other.containsElement(data[i]))
            newSet.add(data[i]);
    }
    return newSet;
}

// F13
ArraySTL ArraySTL::difference(const ArraySTL& other) const {
    ArraySTL newSet;
    for (size_t i = 0; i < count; i++) {
        if (!other.containsElement(data[i]))
            newSet.add(data[i]);
    }
    return newSet;
}

// F14
ArraySTL ArraySTL::symmetricDifference(const ArraySTL& other) const {
    ArraySTL unite = uniteSet(other);
    ArraySTL intersection = intersectionSet(other);
    return unite.difference(intersection);
}   
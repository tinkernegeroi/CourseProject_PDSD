#include "ListSTL.h"
#include <cstdlib>
#include <ctime>

// F1
ListSTL::ListSTL() {}

// F8
ListSTL::~ListSTL() {
    data.clear();
}

// F2
bool ListSTL::isEmpty() const {
    return data.empty();
}

// F3
bool ListSTL::containsElement(int value) const {
    for (auto it = data.begin(); it != data.end(); ++it) {
        if (*it == value)
            return true;
    }
    return false;
}

// F4 - добавление только уникальных элементов
bool ListSTL::add(int value) {
    if (containsElement(value))
        return false;
    data.push_front(value);
    return true;
}

// F5
void ListSTL::create(int count, int min, int max, char setChar) {
    if (count > (max - min + 1)) {
        std::cout << "–азмер больше диапазона значений" << std::endl;
        return;
    }
    std::srand(std::time(nullptr));
    int currentCount = 0;
    if (setChar == 'A') {
        while (currentCount < count) {
            int value = min + std::rand() % (max - min + 1);
            if (value % 10 < 4)
                continue;
            if (add(value))
                currentCount++;
        }
    }
    if (setChar == 'B') {
        while (currentCount < count) {
            int value = min + std::rand() % (max - min + 1);
            if (value % 10 > 8)
                continue;
            if (add(value))
                currentCount++;
        }
    }
}

// F6
int ListSTL::calculatePower() const {
    return static_cast<int>(data.size());
}

// F7
std::string ListSTL::out(const std::string& delimiter) const {
    std::string outString;
    for (auto it = data.begin(); it != data.end(); ++it) {
        if (it != data.begin())
            outString += delimiter;
        outString += std::to_string(*it);
    }
    return outString;
}

// F9
bool ListSTL::isSubset(const ListSTL& other) const {
    if (isEmpty())
        return true;
    if (other.isEmpty())
        return false;
    for (auto it = data.begin(); it != data.end(); ++it) {
        if (!other.containsElement(*it))
            return false;
    }
    return true;
}

// F10
bool ListSTL::isEqualSet(const ListSTL& other) const {
    return isSubset(other) && other.isSubset(*this);
}

// F11
ListSTL ListSTL::uniteSet(const ListSTL& other) const {
    ListSTL newSet;
    for (auto it = data.begin(); it != data.end(); ++it)
        newSet.add(*it);
    for (auto it = other.data.begin(); it != other.data.end(); ++it)
        newSet.add(*it);
    return newSet;
}

// F12
ListSTL ListSTL::intersectionSet(const ListSTL& other) const {
    ListSTL newSet;
    for (auto it = data.begin(); it != data.end(); ++it) {
        if (other.containsElement(*it))
            newSet.add(*it);
    }
    return newSet;
}

// F13
ListSTL ListSTL::difference(const ListSTL& other) const {
    ListSTL newSet;
    for (auto it = data.begin(); it != data.end(); ++it) {
        if (!other.containsElement(*it))
            newSet.add(*it);
    }
    return newSet;
}

// F14
ListSTL ListSTL::symmetricDifference(const ListSTL& other) const {
    ListSTL unite = uniteSet(other);
    ListSTL intersection = intersectionSet(other);
    return unite.difference(intersection);
}
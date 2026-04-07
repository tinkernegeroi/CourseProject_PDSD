#include "SetSTL.h"
#include <cstdlib>
#include <ctime>

// F1
SetSTL::SetSTL() {}

// F8
SetSTL::~SetSTL() {
    data.clear();
}

// F2
bool SetSTL::isEmpty() const {
    return data.empty();
}

// F3
bool SetSTL::containsElement(int value) const {
    return data.find(value) != data.end();
}

// F4 - std::set сам гарантирует уникальность
bool SetSTL::add(int value) {
    return data.insert(value).second;
}

// F5
void SetSTL::create(int count, int min, int max, char setChar) {
    if (count > (max - min + 1)) {
        std::cout << "Размер больше диапазона значений" << std::endl;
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
int SetSTL::calculatePower() const {
    return static_cast<int>(data.size());
}

// F7
std::string SetSTL::out(const std::string& delimiter) const {
    std::string outString;
    for (auto it = data.begin(); it != data.end(); ++it) {
        if (it != data.begin())
            outString += delimiter;
        outString += std::to_string(*it);
    }
    return outString;
}

// F9
bool SetSTL::isSubset(const SetSTL& other) const {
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
bool SetSTL::isEqualSet(const SetSTL& other) const {
    return data == other.data;
}

// F11
SetSTL SetSTL::uniteSet(const SetSTL& other) const {
    SetSTL newSet;
    for (auto it = data.begin(); it != data.end(); ++it)
        newSet.add(*it);
    for (auto it = other.data.begin(); it != other.data.end(); ++it)
        newSet.add(*it);
    return newSet;
}

// F12
SetSTL SetSTL::intersectionSet(const SetSTL& other) const {
    SetSTL newSet;
    for (auto it = data.begin(); it != data.end(); ++it) {
        if (other.containsElement(*it))
            newSet.add(*it);
    }
    return newSet;
}

// F13
SetSTL SetSTL::difference(const SetSTL& other) const {
    SetSTL newSet;
    for (auto it = data.begin(); it != data.end(); ++it) {
        if (!other.containsElement(*it))
            newSet.add(*it);
    }
    return newSet;
}

// F14
SetSTL SetSTL::symmetricDifference(const SetSTL& other) const {
    SetSTL unite = uniteSet(other);
    SetSTL intersection = intersectionSet(other);
    return unite.difference(intersection);
}
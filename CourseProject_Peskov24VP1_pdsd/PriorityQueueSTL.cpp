#include "PriorityQueueSTL.h"
#include <cstdlib>
#include <ctime>

// F1
PriorityQueueSTL::PriorityQueueSTL() {}

// F8
PriorityQueueSTL::~PriorityQueueSTL() {
    while (!data.empty())
        data.pop();
}

// F2
bool PriorityQueueSTL::isEmpty() const {
    return data.empty();
}

// F3
bool PriorityQueueSTL::containsElement(int value) const {
    std::priority_queue<int> temp = data;
    while (!temp.empty()) {
        if (temp.top() == value)
            return true;
        temp.pop();
    }
    return false;
}

// F4 - добавление только уникальных элементов
bool PriorityQueueSTL::add(int value) {
    if (containsElement(value))
        return false;
    data.push(value);
    return true;
}

// F5
void PriorityQueueSTL::create(int count, int min, int max, char setChar) {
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
int PriorityQueueSTL::calculatePower() const {
    return static_cast<int>(data.size());
}

// F7
std::string PriorityQueueSTL::out(const std::string& delimiter) const {
    std::string outString;
    std::priority_queue<int> temp = data;
    bool first = true;
    while (!temp.empty()) {
        if (!first)
            outString += delimiter;
        outString += std::to_string(temp.top());
        temp.pop();
        first = false;
    }
    return outString;
}

// F9
bool PriorityQueueSTL::isSubset(const PriorityQueueSTL& other) const {
    if (isEmpty())
        return true;
    if (other.isEmpty())
        return false;
    std::priority_queue<int> temp = data;
    while (!temp.empty()) {
        if (!other.containsElement(temp.top()))
            return false;
        temp.pop();
    }
    return true;
}

// F10
bool PriorityQueueSTL::isEqualSet(const PriorityQueueSTL& other) const {
    return isSubset(other) && other.isSubset(*this);
}

// F11
PriorityQueueSTL PriorityQueueSTL::uniteSet(const PriorityQueueSTL& other) const {
    PriorityQueueSTL newSet;
    std::priority_queue<int> temp = data;
    while (!temp.empty()) {
        newSet.add(temp.top());
        temp.pop();
    }
    std::priority_queue<int> tempOther = other.data;
    while (!tempOther.empty()) {
        newSet.add(tempOther.top());
        tempOther.pop();
    }
    return newSet;
}

// F12
PriorityQueueSTL PriorityQueueSTL::intersectionSet(const PriorityQueueSTL& other) const {
    PriorityQueueSTL newSet;
    std::priority_queue<int> temp = data;
    while (!temp.empty()) {
        if (other.containsElement(temp.top()))
            newSet.add(temp.top());
        temp.pop();
    }
    return newSet;
}

// F13
PriorityQueueSTL PriorityQueueSTL::difference(const PriorityQueueSTL& other) const {
    PriorityQueueSTL newSet;
    std::priority_queue<int> temp = data;
    while (!temp.empty()) {
        if (!other.containsElement(temp.top()))
            newSet.add(temp.top());
        temp.pop();
    }
    return newSet;
}

// F14
PriorityQueueSTL PriorityQueueSTL::symmetricDifference(const PriorityQueueSTL& other) const {
    PriorityQueueSTL unite = uniteSet(other);
    PriorityQueueSTL intersection = intersectionSet(other);
    return unite.difference(intersection);
}
#include "MyList.h"
#include <cstdlib>
#include <ctime>

// F1
MyList::MyList() : head(nullptr) {}

// F8
MyList::~MyList() {
    Node* current = head;
    while (current != nullptr) {
        Node* next = current->next;
        delete current;
        current = next;
    }
    head = nullptr;
}

// F2
bool MyList::isEmpty() const {
    return head == nullptr;
}

// F3
bool MyList::containsElement(int value) const {
    Node* current = head;
    while (current != nullptr) {
        if (current->data == value)
            return true;
        current = current->next;
    }
    return false;
}

// F4
bool MyList::add(int value) {
    if (containsElement(value))
        return false;
    Node* newNode = new Node(value);
    newNode->next = head;
    head = newNode;
    return true;
}

// F5
void MyList::create(int count, int min, int max, char setChar) {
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
int MyList::calculatePower() const {
    int count = 0;
    Node* current = head;
    while (current != nullptr) {
        count++;
        current = current->next;
    }
    return count;
}

// F7
std::string MyList::out(const std::string& delimiter) const {
    std::string outString;
    Node* current = head;
    bool first = true;
    while (current != nullptr) {
        if (!first)
            outString += delimiter;
        outString += std::to_string(current->data);
        current = current->next;
        first = false;
    }
    return outString;
}

// F9
bool MyList::isSubset(const MyList& other) const {
    if (isEmpty())
        return true;
    if (other.isEmpty())
        return false;
    Node* current = head;
    while (current != nullptr) {
        if (!other.containsElement(current->data))
            return false;
        current = current->next;
    }
    return true;
}

// F10
bool MyList::isEqualSet(const MyList& other) const {
    return isSubset(other) && other.isSubset(*this);
}

// F11
MyList MyList::uniteSet(const MyList& other) const {
    MyList newSet;
    Node* current = head;
    while (current != nullptr) {
        newSet.add(current->data);
        current = current->next;
    }
    current = other.head;
    while (current != nullptr) {
        newSet.add(current->data);
        current = current->next;
    }
    return newSet;
}

// F12
MyList MyList::intersectionSet(const MyList& other) const {
    MyList newSet;
    Node* current = head;
    while (current != nullptr) {
        if (other.containsElement(current->data))
            newSet.add(current->data);
        current = current->next;
    }
    return newSet;
}

// F13
MyList MyList::difference(const MyList& other) const {
    MyList newSet;
    Node* current = head;
    while (current != nullptr) {
        if (!other.containsElement(current->data))
            newSet.add(current->data);
        current = current->next;
    }
    return newSet;
}

// F14
MyList MyList::symmetricDifference(const MyList& other) const {
    MyList unite = uniteSet(other);
    MyList intersection = intersectionSet(other);
    return unite.difference(intersection);
}
#include "cstdlib"
#include "iostream"
#include "string"
#include "ListStruct.h"

//f1
Set* createEmpty() {
    return NULL;
}

//f2
bool isEmpty(Set* firstElement) {
    return firstElement == NULL;
}

//f3
bool containsElement(Set* firstElement, int value) {
    if (isEmpty(firstElement))
        return false;

    Set* current = firstElement;
    while (current != NULL) {
        if (value == current->value)
            return true;
        current = current->next;
    }

    return false;
}

//f4
Set* add(Set* firstElement, int value) {
    if (containsElement(firstElement, value))
        return firstElement;

    Set* newSet = new Set();
    newSet->value = value;
    newSet->next = firstElement;
    return newSet;
}

//f5
Set* create(int count, int min, int max) {
    if (count > (max - min + 1)) {
        std::cout << "Размер больше диапазона значений" << std::endl;
        return NULL;
    }

    std::srand(std::time(nullptr));
    Set* set = nullptr;
    int currentCount = 0;

    while (currentCount < count) {
        int value = min + std::rand() % (max - min + 1);

        Set* temp = add(set, value);
        if (temp != set) {
            set = temp;
            currentCount++;
        }
    }

    return set;
}

//f6
int calculatePower(Set* firstElement) {
    if (isEmpty(firstElement)) {
        return 0;
    }

    int power = 0;
    Set* current = firstElement;
    while (current != NULL) {
        power++;
        current = current->next;
    }

    return power;
}

//f7
std::string out(Set* firstElement, const std::string& delimiter) {
    std::string outString;

    if (isEmpty(firstElement)) {
        return outString;
    }

    Set* current = firstElement;
    while (current != NULL) {
        outString += std::to_string(current->value) + delimiter;
        current = current->next;
    }

    if (outString.length() > delimiter.length()) {
        outString.erase(outString.length() - delimiter.length());
    }

    return outString;
}

//f8
Set* clear(Set* firstElement) {
    if (isEmpty(firstElement))
        return firstElement;

    Set* current = firstElement;
    while (current != NULL) {
        Set* temp = current->next;
        delete current;
        current = temp;
    }

    return current;
}

bool isSubset(Set* A, Set* B) {
    if (isEmpty(A))
        return true;

    Set* current = A;
    while (current != NULL) {
        if (!containsElement(B, current->value))
            return false;
        current = current->next;
    }
    return true;
}

// F10 - равенство множеств
bool isEqualSet(Set* A, Set* B) {
    return isSubset(A, B) && isSubset(B, A);
}

// F11 - объединение
Set* uniteSet(Set* A, Set* B) {
    Set* result = nullptr;

    // добавляем A
    Set* current = A;
    while (current != NULL) {
        result = add(result, current->value);
        current = current->next;
    }

    // добавляем B
    current = B;
    while (current != NULL) {
        result = add(result, current->value);
        current = current->next;
    }

    return result;
}

// F12 - пересечение
Set* intersectionSet(Set* A, Set* B) {
    Set* result = nullptr;

    Set* current = A;
    while (current != NULL) {
        if (containsElement(B, current->value)) {
            result = add(result, current->value);
        }
        current = current->next;
    }

    return result;
}

// F13 - разность A \ B
Set* difference(Set* A, Set* B) {
    Set* result = nullptr;

    Set* current = A;
    while (current != NULL) {
        if (!containsElement(B, current->value)) {
            result = add(result, current->value);
        }
        current = current->next;
    }

    return result;
}

// F14 - симметрическая разность
Set* symmetricDifference(Set* A, Set* B) {
    Set* unite = uniteSet(A, B);
    Set* inter = intersectionSet(A, B);

    Set* result = difference(unite, inter);

    // очищаем временные множества (важно!)
    clear(unite);
    clear(inter);

    return result;
}
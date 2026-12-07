#include "../include/DynamicArray.h"


CafeDynamicArray::CafeDynamicArray()
    : data(new CafeNode[8]), capacity(8), count(0) {}

CafeDynamicArray::CafeDynamicArray(const CafeDynamicArray& other)
    : data(new CafeNode[other.capacity]),
      capacity(other.capacity),
      count(other.count) {
    for (int i = 0; i < count; i++) {
        data[i] = other.data[i];
    }
}

CafeDynamicArray& CafeDynamicArray::operator=(const CafeDynamicArray& other) {
    if (this != &other) {
        CafeNode* newData = new CafeNode[other.capacity];
        for (int i = 0; i < other.count; i++) {
            newData[i] = other.data[i];
        }

        delete[] data;
        data = newData;
        capacity = other.capacity;
        count = other.count;
    }
    return *this;
}

CafeDynamicArray::~CafeDynamicArray() {
    delete[] data;
}

void CafeDynamicArray::resize(int newCapacity) {
    CafeNode* newData = new CafeNode[newCapacity];

    for (int i = 0; i < count; i++) {
        newData[i] = data[i];
    }

    delete[] data;
    data = newData;
    capacity = newCapacity;
}

void CafeDynamicArray::push_back(const CafeNode& cafe) {
    if (count == capacity) {
        resize(capacity * 2);
    }

    data[count] = cafe;
    count++;
}

CafeNode& CafeDynamicArray::operator[](int index) {
    return data[index];
}

const CafeNode& CafeDynamicArray::operator[](int index) const {
    return data[index];
}

int CafeDynamicArray::size() const {
    return count;
}

int CafeDynamicArray::getCapacity() const {
    return capacity;
}

// Insertion sort prepares the array for binary search.
void CafeDynamicArray::sortByName() {
    for (int i = 1; i < count; i++) {
        CafeNode key = data[i];
        int j = i - 1;

        while (j >= 0 && data[j].getName() > key.getName()) {
            data[j + 1] = data[j];
            j--;
        }

        data[j + 1] = key;
    }
}

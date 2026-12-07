#ifndef DYNAMICARRAY_H
#define DYNAMICARRAY_H

#include "CafeNode.h"


// Hand-built resizable array used by the project.
// It owns a raw CafeNode buffer and grows by doubling its capacity.
class CafeDynamicArray {
private:
    CafeNode* data;
    int capacity;
    int count;

    void resize(int newCapacity);

public:
    CafeDynamicArray();
    CafeDynamicArray(const CafeDynamicArray& other);
    CafeDynamicArray& operator=(const CafeDynamicArray& other);
    ~CafeDynamicArray();

    void push_back(const CafeNode& cafe);

    CafeNode& operator[](int index);
    const CafeNode& operator[](int index) const;

    int size() const;
    int getCapacity() const;

    // Sort the records alphabetically by exact cafe name.
    // This prepares the array for binary search.
    void sortByName();
};

#endif // DYNAMICARRAY_H

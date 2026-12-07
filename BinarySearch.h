
#ifndef BINARYSEARCH_H
#define BINARYSEARCH_H

#include "DynamicArray.h"

using namespace std;

// Binary-search a name-sorted CafeDynamicArray.
// Returns the index of an exact name match, or -1 if not found.
int binarySearchCafe(const CafeDynamicArray& cafes, const string& name);

// Display every cafe in the name-sorted directory.
void displayCafeDirectory(const CafeDynamicArray& cafes);

#endif // BINARYSEARCH_H

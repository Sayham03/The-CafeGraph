#ifndef HEAPSORT_H
#define HEAPSORT_H

#include "DynamicArray.h"


void heapify(CafeDynamicArray& arr, int heapSize, int i);
void buildMaxHeap(CafeDynamicArray& arr);
void heapSort(CafeDynamicArray& arr);

#endif // HEAPSORT_H

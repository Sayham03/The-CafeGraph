#include "../include/HeapSort.h"


void heapify(CafeDynamicArray& arr, int heapSize, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < heapSize &&
        arr[left].getRating() > arr[largest].getRating()) {
        largest = left;
    }

    if (right < heapSize &&
        arr[right].getRating() > arr[largest].getRating()) {
        largest = right;
    }

    if (largest != i) {
        CafeNode temp = arr[i];
        arr[i] = arr[largest];
        arr[largest] = temp;

        heapify(arr, heapSize, largest);
    }
}

void buildMaxHeap(CafeDynamicArray& arr) {
    int n = arr.size();

    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(arr, n, i);
    }
}

void heapSort(CafeDynamicArray& arr) {
    int n = arr.size();

    buildMaxHeap(arr);

    for (int end = n - 1; end > 0; end--) {
        CafeNode temp = arr[0];
        arr[0] = arr[end];
        arr[end] = temp;

        heapify(arr, end, 0);
    }
}

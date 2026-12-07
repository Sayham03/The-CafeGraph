#include <iostream>
#include "../include/BinarySearch.h"

using namespace std;


int binarySearchCafe(const CafeDynamicArray& cafes, const string& name) {
    int low = 0;
    int high = cafes.size() - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        const string midName = cafes[mid].getName();

        if (midName == name) {
            return mid;
        }

        if (midName < name) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    return -1;
}

void displayCafeDirectory(const CafeDynamicArray& cafes) {
    cout << "\n========== CAFE DIRECTORY (Dynamic Array + Binary Search) ==========\n";

    for (int i = 0; i < cafes.size(); i++) {
        cout << "  " << (i + 1) << ". "
                  << cafes[i].getName()
                  << " (" << cafes[i].getCity() << ")"
                  << "  Rating: " << cafes[i].getRating()
                  << "  Price: " << cafes[i].getPrice() << " BDT\n";
    }
}

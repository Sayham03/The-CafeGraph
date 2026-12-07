// ======================================================================
// CafeNode.h
// ----------------------------------------------------------------------
// A single, reusable cafe record used throughout The CafeGraph project.
//
// Implemented as a CLASS with private data members and a public getter
// interface (proper encapsulation), rather than a plain struct. Every
// other DSA modules (BST, HeapSort, DynamicArray, main.cpp) reads
// a cafe's fields only through these getters - never direct member
// access - so CafeNode's internal representation stays fully hidden.
// ======================================================================

#ifndef CAFENODE_H
#define CAFENODE_H

#include <string>

using namespace std;

class CafeNode {
private:
    string name;      // Cafe name, e.g. "Khana's"
    string city;      // City in Bangladesh, e.g. "Dhaka"
    double rating;         // Rating out of 5.0
    double price;          // Approximate price for two people, in BDT
    double latitude;       // Latitude of the cafe (neighbourhood-level)
    double longitude;      // Longitude of the cafe (neighbourhood-level)

public:
    // Default constructor - needed because CafeDynamicArray (see
    // HeapSort.h) allocates arrays of CafeNode with `new CafeNode[n]`.
    CafeNode()
        : name(""), city(""), rating(0.0), price(0.0),
          latitude(0.0), longitude(0.0) {}

    CafeNode(const string& n, const string& c, double r,
             double p, double lat, double lon)
        : name(n), city(c), rating(r), price(p),
          latitude(lat), longitude(lon) {}

    // ---- Public getter interface (const, read-only access) ----
    string getName() const      { return name; }
    string getCity() const      { return city; }
    double      getRating() const    { return rating; }
    double      getPrice() const     { return price; }
    double      getLatitude() const  { return latitude; }
    double      getLongitude() const { return longitude; }
};

#endif // CAFENODE_H

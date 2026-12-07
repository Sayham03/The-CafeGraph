
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cstdlib>

#include "../include/CafeNode.h"
#include "../include/DynamicArray.h"
#include "../include/BinarySearch.h"
#include "../include/BST.h"
#include "../include/HeapSort.h"
#include "../include/Graph.h"
#include "../include/BillSplitter.h"

using namespace std;


bool isDigitChar(char c) {
    return c >= '0' && c <= '9';
}

bool isSpaceChar(char c) {
    return c == ' ' || c == '\t' || c == '\n' ||
           c == '\r' || c == '\f' || c == '\v';
}

const string COLOR_RESET  = "\033[0m";
const string COLOR_CYAN   = "\033[36m";
const string COLOR_GREEN  = "\033[32m";
const string COLOR_RED    = "\033[31m";
const string COLOR_YELLOW = "\033[33m";

const int END_OF_INPUT = -999;

bool loadCafesFromCSV(const string& filename, CafeDynamicArray& cafes);
void buildRoadNetwork(Graph& g);
void addCafesToGraph(Graph& g, const CafeDynamicArray& cafes);

void printBanner();
void printMenu();
int readMenuChoice();
string trim(const string& s);

void handleSearch(const CafeDynamicArray& sortedCafes);
void handleFilter(const BST& bst);
void handleTopTen(const CafeDynamicArray& cafes);
void handleRoute(const Graph& g, const CafeDynamicArray& sortedCafes);
void handleBillSplitter();
void handleDisplayDirectory(const CafeDynamicArray& sortedCafes);
void handleBrowseByCity(const CafeDynamicArray& cafes);

const int CITY_COUNT = 8;
const string KNOWN_CITIES[CITY_COUNT] = {
    "Dhaka", "Chattogram", "Khulna", "Rajshahi",
    "Sylhet", "Barishal", "Rangpur", "Mymensingh"
};

bool equalsIgnoreCase(const string& a, const string& b) {
    if (a.size() != b.size()) return false;

    for (size_t i = 0; i < a.size(); i++) {
        char ca = a[i];
        char cb = b[i];

        if (ca >= 'A' && ca <= 'Z') ca = ca - 'A' + 'a';
        if (cb >= 'A' && cb <= 'Z') cb = cb - 'A' + 'a';

        if (ca != cb) return false;
    }

    return true;
}

int main() {
    CafeDynamicArray cafes;

    if (!loadCafesFromCSV("data/cafes.csv", cafes)) {
        cerr << COLOR_RED
             << "Error: could not load data/cafes.csv\n"
             << COLOR_RESET
             << "Make sure you run this program from the project's root "
                "directory (the folder containing 'data/', 'include/', "
                "and 'src/'), and that data/cafes.csv exists there.\n";
        return 1;
    }

    // Binary search requires the cafe names to be sorted.
    CafeDynamicArray sortedCafes = cafes;
    sortedCafes.sortByName();

    // Build the rating index used by the filter.
    BST ratingTree;
    for (int i = 0; i < cafes.size(); i++) {
        ratingTree.insert(cafes[i]);
    }

    // Build the road graph used by route search.
    Graph roadGraph;
    buildRoadNetwork(roadGraph);
    addCafesToGraph(roadGraph, cafes);

    printBanner();

    bool running = true;

    while (running) {
        printMenu();
        int choice = readMenuChoice();

#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif

        if (choice == END_OF_INPUT) {
            cout << "\nEnd of input reached. Exiting The CafeGraph.\n";
            running = false;
            break;
        }

        switch (choice) {
            case 1: handleSearch(sortedCafes); break;
            case 2: handleFilter(ratingTree); break;
            case 3: handleTopTen(cafes); break;
            case 4: handleRoute(roadGraph, sortedCafes); break;
            case 5: handleBillSplitter(); break;
            case 6: handleDisplayDirectory(sortedCafes); break;
            case 7: handleBrowseByCity(cafes); break;

            case 0:
                cout << "\n" << COLOR_GREEN
                     << "Thank you for using The CafeGraph. Goodbye!\n"
                     << COLOR_RESET;
                running = false;
                break;

            default:
                cout << "\n" << COLOR_RED
                     << "Invalid choice. Please enter a number between 0 and 7.\n"
                     << COLOR_RESET;
        }
    }

    return 0;
}

// Load cafe records from the CSV data file.
bool loadCafesFromCSV(const string& filename, CafeDynamicArray& cafes) {
    ifstream file(filename.c_str());

    if (!file.is_open()) {
        return false;
    }

    string line;
    bool isHeaderRow = true;

    while (getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        if (isHeaderRow) {
            isHeaderRow = false;
            continue;
        }

        if (line.empty()) continue;

        stringstream ss(line);
        string field;
        string values[6];
        int idx = 0;

        while (idx < 6 && getline(ss, field, ',')) {
            values[idx] = field;
            idx++;
        }

        if (idx < 6) continue;

        try {
            CafeNode cafe(
                values[0],
                values[1],
                stod(values[2]),
                stod(values[3]),
                stod(values[4]),
                stod(values[5])
            );

            cafes.push_back(cafe);
        } catch (...) {
            continue;
        }
    }

    file.close();
    return true;
}

// Build the fixed road network used by the route feature.
void buildRoadNetwork(Graph& g) {
    g.addEdge("Dhaka", "Gazipur");
    g.addEdge("Gazipur", "Narsingdi");
    g.addEdge("Narsingdi", "Bhairab");
    g.addEdge("Bhairab", "Sylhet");
    g.addEdge("Dhaka", "Narayanganj");
    g.addEdge("Narsingdi", "Chattogram");
    g.addEdge("Dhaka", "Comilla");
    g.addEdge("Comilla", "Chattogram");
    g.addEdge("Chattogram", "Cox's Bazar");
    g.addEdge("Dhaka", "Manikganj");
    g.addEdge("Manikganj", "Tangail");
    g.addEdge("Tangail", "Mymensingh");
    g.addEdge("Manikganj", "Faridpur");
    g.addEdge("Faridpur", "Barishal");
    g.addEdge("Faridpur", "Jessore");
    g.addEdge("Jessore", "Khulna");
    g.addEdge("Jessore", "Rajshahi");
    g.addEdge("Rajshahi", "Natore");
    g.addEdge("Natore", "Bogura");
    g.addEdge("Bogura", "Rangpur");
}

void addCafesToGraph(Graph& g, const CafeDynamicArray& cafes) {
    for (int i = 0; i < cafes.size(); i++) {
        g.addEdge(cafes[i].getCity(), cafes[i].getName());
    }
}

// Input and menu helpers.
string trim(const string& s) {
    size_t start = 0;

    while (start < s.size() && isSpaceChar(s[start])) {
        start++;
    }

    size_t end = s.size();

    while (end > start && isSpaceChar(s[end - 1])) {
        end--;
    }

    return s.substr(start, end - start);
}

void printBanner() {
    cout << COLOR_CYAN;
    cout << "=================================================\n";
    cout << "                THE CAFEGRAPH\n";
    cout << "     Bangladesh Cafe Discovery System\n";
    cout << "=================================================\n";
    cout << COLOR_RESET;
}

void printMenu() {
    cout << "\n-------------------------------------------------\n";
    cout << "1. Search Cafe\n";
    cout << "2. Filter Cafes by Rating\n";
    cout << "3. Show Top 10 Cafes\n";
    cout << "4. Find Shortest Route\n";
    cout << "5. Split Cafe Bill\n";
    cout << "6. Display Cafe Directory\n";
    cout << "7. Browse Cafes by City\n";
    cout << "0. Exit\n";
    cout << "-------------------------------------------------\n";
    cout << "Enter your choice: ";
}

int readMenuChoice() {
    string line;

    if (!getline(cin, line)) {
        return END_OF_INPUT;
    }

    line = trim(line);

    if (line.empty()) return -1;

    for (size_t i = 0; i < line.size(); i++) {
        if (!isDigitChar(line[i])) return -1;
    }

    try {
        return stoi(line);
    } catch (...) {
        return -1;
    }
}

// Search a sorted dynamic array using binary search.
void handleSearch(const CafeDynamicArray& sortedCafes) {
    cout << "\nEnter cafe name to search: ";

    string name;
    getline(cin, name);
    name = trim(name);

    if (name.empty()) {
        cout << COLOR_YELLOW
             << "Search field cannot be empty.\n"
             << COLOR_RESET;
        return;
    }

    int index = binarySearchCafe(sortedCafes, name);

    if (index != -1) {
        const CafeNode& result = sortedCafes[index];

        cout << COLOR_GREEN << "\n--- Cafe Found ---\n" << COLOR_RESET;
        cout << "Name:     " << result.getName() << "\n";
        cout << "City:     " << result.getCity() << "\n";
        cout << fixed << setprecision(1);
        cout << "Rating:   " << result.getRating() << " / 5.0\n";
        cout << setprecision(2);
        cout << "Price:    " << result.getPrice()
             << " BDT (approx. for two)\n";
        cout << setprecision(4);

    } else {
        cout << COLOR_RED << "\nCafe not found.\n" << COLOR_RESET;
        cout << "Please check the cafe name and try again.\n";
    }
}

// Filter cafes by rating using the BST.
void handleFilter(const BST& bst) {
    double minRating, maxRating;

    cout << "\nEnter minimum rating (0.0 - 5.0): ";

    if (!(cin >> minRating)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << COLOR_RED
             << "Invalid input. Please enter a numeric rating.\n"
             << COLOR_RESET;
        return;
    }

    cout << "Enter maximum rating (0.0 - 5.0): ";

    if (!(cin >> maxRating)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << COLOR_RED
             << "Invalid input. Please enter a numeric rating.\n"
             << COLOR_RESET;
        return;
    }

    cin.ignore(10000, '\n');

    if (minRating < 0.0 || maxRating > 5.0 || minRating > maxRating) {
        cout << COLOR_RED
             << "Invalid rating range. Ratings must be between 0.0 and 5.0, "
                "and the minimum must not exceed the maximum.\n"
             << COLOR_RESET;
        return;
    }

    cout << "\n========== CAFES RATED "
         << minRating << " - " << maxRating << " ==========\n";

    int count = bst.rangeSearch(minRating, maxRating);

    if (count == 0) {
        cout << "No cafes found in this rating range.\n";
    } else {
        cout << "\n" << count << " cafe(s) found.\n";
    }
}

// Display the top-rated cafes using heap sort.
void handleTopTen(const CafeDynamicArray& cafes) {
    CafeDynamicArray sorted = cafes;
    heapSort(sorted);

    int n = sorted.size();
    int topCount = (n < 10) ? n : 10;

    cout << "\n========== TOP " << topCount << " CAFES ==========\n";

    for (int i = 0; i < topCount; i++) {
        const CafeNode& c = sorted[n - 1 - i];

        cout << (i + 1) << ". " << c.getName()
             << "   Rating: " << fixed << setprecision(1)
             << c.getRating()
             << "   City: " << c.getCity() << "\n";
    }
}

// Find the shortest route with graph BFS.
void handleRoute(const Graph& g,
                 const CafeDynamicArray& sortedCafes) {
    cout << "\nEnter starting location/city (e.g. Dhaka): ";

    string start;
    getline(cin, start);
    start = trim(start);

    cout << "Enter destination cafe name: ";

    string destination;
    getline(cin, destination);
    destination = trim(destination);

    if (start.empty() || destination.empty()) {
        cout << COLOR_YELLOW
             << "Start location and destination cannot be empty.\n"
             << COLOR_RESET;
        return;
    }

    // Reuse the sorted cafe index to validate the destination.
    int cafeIndex = binarySearchCafe(sortedCafes, destination);

    if (cafeIndex == -1) {
        cout << COLOR_RED << "\nCafe not found.\n" << COLOR_RESET;
        cout << "Please check the cafe name and try again.\n";
        return;
    }

    string path[MAX_VERTICES];
    int pathLength = g.bfsShortestPath(start, destination, path);

    if (pathLength == 0) {
        cout << COLOR_RED
             << "\nNo route could be found from \"" << start
             << "\" to \"" << destination << "\".\n"
             << COLOR_RESET;

        cout << "Please check that the starting location is a valid city "
                "(e.g. Dhaka, Chattogram, Khulna, Rajshahi, Sylhet, "
                "Barishal, Rangpur, Mymensingh).\n";
        return;
    }

    cout << "\n========== ROUTE ==========\n";
    cout << "Start: " << start << "\n";
    cout << "Destination: " << destination << "\n";
    cout << "Shortest Path:\n";

    for (int i = 0; i < pathLength; i++) {
        cout << "  " << path[i] << "\n";

        if (i != pathLength - 1) {
            cout << "   |\n   v\n";
        }
    }

    cout << "\nNumber of edges: " << (pathLength - 1) << "\n";
}

// Display the sorted cafe directory.
void handleDisplayDirectory(const CafeDynamicArray& sortedCafes) {
    displayCafeDirectory(sortedCafes);
}

// Display cafes belonging to a selected city.
void handleBrowseByCity(const CafeDynamicArray& cafes) {
    cout << "\nAvailable cities:\n";

    for (int i = 0; i < CITY_COUNT; i++) {
        cout << "  " << (i + 1) << ". "
             << KNOWN_CITIES[i] << "\n";
    }

    cout << "Enter a city name (or its number above): ";

    string input;
    getline(cin, input);
    input = trim(input);

    if (input.empty()) {
        cout << COLOR_YELLOW
             << "City field cannot be empty.\n"
             << COLOR_RESET;
        return;
    }

    string chosenCity = input;
    bool isAllDigits = true;

    for (size_t i = 0; i < input.size(); i++) {
        if (!isDigitChar(input[i])) {
            isAllDigits = false;
            break;
        }
    }

    if (isAllDigits) {
        try {
            int choiceNum = stoi(input);

            if (choiceNum >= 1 && choiceNum <= CITY_COUNT) {
                chosenCity = KNOWN_CITIES[choiceNum - 1];
            }
        } catch (...) {
        }
    }

    int matchCount = 0;

    cout << "\n========== CAFES IN "
         << chosenCity << " ==========\n";

    for (int i = 0; i < cafes.size(); i++) {
        if (equalsIgnoreCase(cafes[i].getCity(), chosenCity)) {
            matchCount++;

            cout << "  " << matchCount << ". "
                 << cafes[i].getName()
                 << "   Rating: " << fixed << setprecision(1)
                 << cafes[i].getRating()
                 << "   Price: " << setprecision(0)
                 << cafes[i].getPrice() << " BDT\n";
        }
    }

    if (matchCount == 0) {
        cout << COLOR_RED
             << "No cafes found for \"" << chosenCity << "\".\n"
             << COLOR_RESET;
        cout << "Please check the city name and try again "
                "(see the list above).\n";
    } else {
        cout << "\n" << matchCount
             << " cafe(s) found in " << chosenCity << ".\n";
    }
}

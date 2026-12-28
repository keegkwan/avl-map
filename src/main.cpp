#include <fstream>
#include <sstream>
#include <string>
#include <list>
#include <map>
#include <iostream>
#include <cassert>
#include <vector>
#include <random>
#include <chrono>

#include "avlmap.h"
#include "USCity.h"

std::string stripQuotes(const std::string& s) {
    if (s.size() >= 2 && s.front() == '"' && s.back() == '"') {
        return s.substr(1, s.size() - 2);
    }
    return s;
}

int main(int argc, char** argv) {
    avl_map<int, int> m;

    // Right-Right case
    m.insert(10, 1);
    m.insert(20, 2);
    m.insert(30, 3);

    assert(m.contains(10));
    assert(m.contains(20));
    assert(m.contains(30));

    // Left-Left case
    avl_map<int, int> m2;
    m2.insert(30, 1);
    m2.insert(20, 2);
    m2.insert(10, 3);

    assert(m2.contains(10));
    assert(m2.contains(20));
    assert(m2.contains(30));

    std::cout << "AVL rotations working correctly.\n";

  avl_map<int, std::string> m3;

    m3.insert(10, "ten");
    m3.insert(20, "twenty");
    m3.insert(5, "five");

    auto it = m3.find(20);
    assert(it != m3.end());

    auto [key, value] = *it;
    assert(key == 20);
    assert(value == "twenty");

    assert(m3.find(99) == m3.end());

    std::cout << "find() and iterator working correctly.\n";

avl_map<int, int> d;

d.insert(20, 1);
d.insert(10, 2);
d.insert(30, 3);
d.insert(25, 4);
d.insert(40, 5);

// Delete leaf
d.erase(25);
assert(!d.contains(25));

// Delete node with one child
d.erase(40);
assert(!d.contains(40));

// Delete node with two children
d.erase(20);
assert(!d.contains(20));
assert(d.contains(10));
assert(d.contains(30));

std::cout << "AVL deletion working correctly.\n";
 
//past test functions

avl_map<int, USCity> avlCities;
    std::map<int, USCity> stdCities;
    std::list<int> zipList;

    std::ifstream file(argc > 1 ? argv[1] : "examples/uszips.csv");
    if (!file) { std::cerr << "Could not open ZIP dataset.\n"; return 1; }

    std::string line;
    std::getline(file, line); // read header
    std::stringstream header(line);
    std::string column;
    int countyIndex = -1;
    for (int i = 0; std::getline(header, column, ','); ++i)
        if (stripQuotes(column) == "county_name") countyIndex = i;

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string field;

        // ZIP (column 0)
        std::getline(ss, field, ',');

// skip empty lines
if (field.empty())
    continue;

field = stripQuotes(field);

int zip;
try {
    zip = std::stoi(field);
} catch (...) {
    continue; // skip malformed row
}

        // latitude
        std::getline(ss, field, ',');
        std::string lat = field;

        // longitude
        std::getline(ss, field, ',');
        std::string lng = field;

        // city
        std::getline(ss, field, ',');
        std::string city = field;

        // state_id
        std::getline(ss, field, ',');
        std::string state = field;

        std::string county;
        for (int index = 5; index <= countyIndex && std::getline(ss, field, ','); ++index)
            if (index == countyIndex) county = stripQuotes(field);

        USCity usc(stripQuotes(city), stripQuotes(state), county,
                   stripQuotes(lat), stripQuotes(lng));

        avlCities.insert(zip, usc);
        stdCities.insert({zip, usc});
        zipList.push_back(zip);
    }

    std::cout << "Loaded " << zipList.size() << " ZIP codes.\n";

    // Simple correctness check
    if (zipList.empty()) { std::cerr << "No ZIP records found.\n"; return 1; }
    int testZip = zipList.front();
    assert(avlCities.contains(testZip));
    assert(stdCities.find(testZip) != stdCities.end());

    std::cout << "CSV parsing and map population successful.\n";

// -setup
std::vector<int> zipVector(zipList.begin(), zipList.end());

// Shuffle zip codes
std::random_device rd;
std::mt19937 g(rd());
std::shuffle(zipVector.begin(), zipVector.end(), g);

// Pick first 1000 ZIPs (or fewer if dataset is smaller)
const int NUM_LOOKUPS = 1000;
std::vector<int> testZips;

for (int i = 0; i < NUM_LOOKUPS && i < (int)zipVector.size(); ++i) {
    testZips.push_back(zipVector[i]);
}
// benchmark map
auto avlStart = std::chrono::high_resolution_clock::now();

for (int zip : testZips) {
    auto it = avlCities.find(zip);
    assert(it != avlCities.end());
}

auto avlEnd = std::chrono::high_resolution_clock::now();

auto avlDuration =
    std::chrono::duration_cast<std::chrono::microseconds>(avlEnd - avlStart);

std::cout << "AVL map lookup time: "
          << avlDuration.count() << " microseconds\n";
          // ---------- Benchmark std::map ----------
auto stdStart = std::chrono::high_resolution_clock::now();

for (int zip : testZips) {
    auto it = stdCities.find(zip);
    assert(it != stdCities.end());
}

auto stdEnd = std::chrono::high_resolution_clock::now();

auto stdDuration =
    std::chrono::duration_cast<std::chrono::microseconds>(stdEnd - stdStart);

std::cout << "std::map lookup time: "
          << stdDuration.count() << " microseconds\n";
    return 0;
}
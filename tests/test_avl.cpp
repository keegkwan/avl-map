#include "avlmap.h"
#include <cassert>
#include <map>
#include <random>
#include <string>
#include <vector>

int main() {
    for (auto keys : {std::vector<int>{3,2,1}, {1,2,3}, {3,1,2}, {1,3,2}}) {
        avl_map<int, int> m;
        for (int key : keys) { m.insert(key, key); assert(m.is_balanced()); }
        for (int key : keys) assert(m.contains(key));
        m.erase(2); assert(!m.contains(2)); assert(m.is_balanced());
    }
    avl_map<int, int> tree;
    std::map<int, int> reference;
    std::mt19937 rng(42);
    for (int i = 0; i < 2000; ++i) {
        int key = static_cast<int>(rng() % 200);
        if (rng() % 3 == 0) { tree.erase(key); reference.erase(key); }
        else { tree.insert(key, i); reference[key] = i; }
        assert(tree.is_balanced());
        for (int k = 0; k < 200; ++k) {
            auto it = tree.find(k);
            auto expected = reference.find(k);
            assert((it == tree.end()) == (expected == reference.end()));
            if (it != tree.end()) { auto [actualKey, value] = *it; assert(actualKey == k && value == expected->second); }
        }
    }
}

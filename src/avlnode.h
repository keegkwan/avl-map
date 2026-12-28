#ifndef AVLNODE_H
#define AVLNODE_H

template <typename Key, typename Value>
struct AVLNode {
    Key key;
    Value value;
    int height;
    AVLNode* left;
    AVLNode* right;

    AVLNode(const Key& k, const Value& v)
        : key(k), value(v), height(1), left(nullptr), right(nullptr) {}
};

#endif
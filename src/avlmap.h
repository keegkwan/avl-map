#ifndef AVLMAP_H
#define AVLMAP_H

#include "avlnode.h"
#include <algorithm>
#include <utility>

template <typename Key, typename Value>
class avl_map {
private:
    AVLNode<Key, Value>* root;

    void destroy(AVLNode<Key, Value>* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

    // Check stored heights and balance factors for diagnostics.
    int verifiedHeight(const AVLNode<Key, Value>* node) const {
        if (!node) return 0;
        int left = verifiedHeight(node->left);
        int right = verifiedHeight(node->right);
        if (left < 0 || right < 0 || left - right > 1 || right - left > 1 ||
            node->height != 1 + std::max(left, right))
            return -1;
        return node->height;
    }

    // ---------- Helpers ----------
    int height(AVLNode<Key, Value>* node) const {
        return node ? node->height : 0;
    }

    int balanceFactor(AVLNode<Key, Value>* node) const {
        return node ? height(node->left) - height(node->right) : 0;
    }

    AVLNode<Key, Value>* rotateRight(AVLNode<Key, Value>* y) {
        AVLNode<Key, Value>* x = y->left;
        AVLNode<Key, Value>* T2 = x->right;

        x->right = y;
        y->left = T2;

        y->height = 1 + std::max(height(y->left), height(y->right));
        x->height = 1 + std::max(height(x->left), height(x->right));

        return x;
    }

    AVLNode<Key, Value>* rotateLeft(AVLNode<Key, Value>* x) {
        AVLNode<Key, Value>* y = x->right;
        AVLNode<Key, Value>* T2 = y->left;

        y->left = x;
        x->right = T2;

        x->height = 1 + std::max(height(x->left), height(x->right));
        y->height = 1 + std::max(height(y->left), height(y->right));

        return y;
    }

    AVLNode<Key, Value>* minValueNode(AVLNode<Key, Value>* node) {
        AVLNode<Key, Value>* current = node;
        while (current && current->left)
            current = current->left;
        return current;
    }

    // ---------- Recursive Insert ----------
    AVLNode<Key, Value>* insert(AVLNode<Key, Value>* node,
                                const Key& key,
                                const Value& value) {
        if (!node)
            return new AVLNode<Key, Value>(key, value);

        if (key < node->key)
            node->left = insert(node->left, key, value);
        else if (key > node->key)
            node->right = insert(node->right, key, value);
        else {
            node->value = value;
            return node;
        }

        node->height = 1 + std::max(height(node->left), height(node->right));
        int balance = balanceFactor(node);

        if (balance > 1 && key < node->left->key)
            return rotateRight(node);

        if (balance < -1 && key > node->right->key)
            return rotateLeft(node);

        if (balance > 1 && key > node->left->key) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }

        if (balance < -1 && key < node->right->key) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }

        return node;
    }

    // ---------- Recursive Erase ----------
    AVLNode<Key, Value>* erase(AVLNode<Key, Value>* node, const Key& key) {
        if (!node) return node;

        if (key < node->key)
            node->left = erase(node->left, key);
        else if (key > node->key)
            node->right = erase(node->right, key);
        else {
            if (!node->left || !node->right) {
                AVLNode<Key, Value>* temp =
                    node->left ? node->left : node->right;

                if (!temp) {
                    temp = node;
                    node = nullptr;
                } else {
                    *node = *temp;
                }
                delete temp;
            } else {
                AVLNode<Key, Value>* temp = minValueNode(node->right);
                node->key = temp->key;
                node->value = temp->value;
                node->right = erase(node->right, temp->key);
            }
        }

        if (!node) return node;

        node->height = 1 + std::max(height(node->left), height(node->right));
        int balance = balanceFactor(node);

        if (balance > 1 && balanceFactor(node->left) >= 0)
            return rotateRight(node);

        if (balance > 1 && balanceFactor(node->left) < 0) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }

        if (balance < -1 && balanceFactor(node->right) <= 0)
            return rotateLeft(node);

        if (balance < -1 && balanceFactor(node->right) > 0) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }

        return node;
    }

    AVLNode<Key, Value>* find(AVLNode<Key, Value>* node,
                              const Key& key) const {
        if (!node) return nullptr;
        if (key == node->key) return node;
        if (key < node->key) return find(node->left, key);
        return find(node->right, key);
    }

public:
    avl_map() : root(nullptr) {}
    ~avl_map() { destroy(root); }
    bool is_balanced() const { return verifiedHeight(root) >= 0; }
    avl_map(const avl_map&) = delete;
    avl_map& operator=(const avl_map&) = delete;

    // ---------- Iterator ----------
    class iterator {
        AVLNode<Key, Value>* current;
    public:
        iterator(AVLNode<Key, Value>* node = nullptr)
            : current(node) {}

        std::pair<const Key&, Value&> operator*() const {
            return { current->key, current->value };
        }

        bool operator==(const iterator& other) const {
            return current == other.current;
        }

        bool operator!=(const iterator& other) const {
            return current != other.current;
        }
    };

    iterator end() const { return iterator(nullptr); }

    iterator find(const Key& key) const {
        return iterator(find(root, key));
    }

    bool contains(const Key& key) const {
        return find(key) != end();
    }

    void insert(const Key& key, const Value& value) {
        root = insert(root, key, value);
    }

    void erase(const Key& key) {
        root = erase(root, key);
    }
};

#endif
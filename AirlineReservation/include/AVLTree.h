// AVLTree.h - self-balancing binary search tree
// Stores values using string keys (for example, passenger ID).
#pragma once

#include <string>
using namespace std;

template <typename T>
class AVLTree {
private:
    struct Node {
        string key;
        T value;
        Node* left;
        Node* right;
        int nodeHeight;

        Node(const string& k, const T& v)
            : key(k), value(v), left(nullptr), right(nullptr), nodeHeight(1) {
        }
    };

    Node* root;
    int count;

    int getHeight(Node* node) const {
        return (node == nullptr) ? 0 : node->nodeHeight;
    }

    int maxValue(int a, int b) const {
        return (a > b) ? a : b;
    }

    int balanceFactor(Node* node) const {
        if (node == nullptr) return 0;
        return getHeight(node->left) - getHeight(node->right);
    }

    void updateHeight(Node* node) {
        if (node != nullptr) {
            node->nodeHeight = 1 + maxValue(getHeight(node->left),
                getHeight(node->right));
        }
    }

    Node* rotateRight(Node* y) {
        Node* x = y->left;
        Node* middle = x->right;

        x->right = y;
        y->left = middle;

        updateHeight(y);
        updateHeight(x);

        return x;
    }

    Node* rotateLeft(Node* x) {
        Node* y = x->right;
        Node* middle = y->left;

        y->left = x;
        x->right = middle;

        updateHeight(x);
        updateHeight(y);

        return y;
    }

    Node* balance(Node* node) {
        if (node == nullptr) return nullptr;

        updateHeight(node);
        int bf = balanceFactor(node);

        // Left-heavy tree
        if (bf > 1) {
            if (balanceFactor(node->left) < 0) {
                node->left = rotateLeft(node->left);
            }
            return rotateRight(node);
        }

        // Right-heavy tree
        if (bf < -1) {
            if (balanceFactor(node->right) > 0) {
                node->right = rotateRight(node->right);
            }
            return rotateLeft(node);
        }

        return node;
    }

    Node* insertNode(Node* node, const string& key,
        const T& value, bool& inserted) {
        if (node == nullptr) {
            inserted = true;
            return new Node(key, value);
        }

        if (key < node->key) {
            node->left = insertNode(node->left, key, value, inserted);
        }
        else if (key > node->key) {
            node->right = insertNode(node->right, key, value, inserted);
        }
        else {
            // Duplicate keys are not inserted.
            return node;
        }

        return balance(node);
    }

    Node* minimumNode(Node* node) const {
        while (node != nullptr && node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    Node* removeNode(Node* node, const string& key, bool& removed) {
        if (node == nullptr) return nullptr;

        if (key < node->key) {
            node->left = removeNode(node->left, key, removed);
        }
        else if (key > node->key) {
            node->right = removeNode(node->right, key, removed);
        }
        else {
            removed = true;

            // Node has zero or one child.
            if (node->left == nullptr || node->right == nullptr) {
                Node* child = (node->left != nullptr) ? node->left : node->right;
                delete node;
                return child;
            }

            // Node has two children: copy its in-order successor.
            Node* successor = minimumNode(node->right);
            node->key = successor->key;
            node->value = successor->value;

            bool successorRemoved = false;
            node->right = removeNode(node->right, successor->key,
                successorRemoved);
        }

        return balance(node);
    }

    void destroy(Node* node) {
        if (node == nullptr) return;

        destroy(node->left);
        destroy(node->right);
        delete node;
    }

    Node* findNode(Node* node, const string& key) const {
        while (node != nullptr) {
            if (key == node->key) return node;

            if (key < node->key) node = node->left;
            else node = node->right;
        }

        return nullptr;
    }

    void inOrderNode(Node* node,
        void (*visit)(const string&, const T&)) const {
        if (node == nullptr) return;

        inOrderNode(node->left, visit);
        visit(node->key, node->value);
        inOrderNode(node->right, visit);
    }

public:
    AVLTree() : root(nullptr), count(0) {
    }

    ~AVLTree() {
        destroy(root);
    }

    // Copying is disabled because this tree owns dynamic memory.
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    // Inserts a key/value pair. Returns false if the key already exists.
    bool insert(const string& key, const T& value) {
        bool inserted = false;
        root = insertNode(root, key, value, inserted);

        if (inserted) count++;
        return inserted;
    }

    // Returns a pointer to the value, or nullptr if the key is missing.
    T* find(const string& key) {
        Node* node = findNode(root, key);
        return (node == nullptr) ? nullptr : &node->value;
    }

    // Const version of find.
    const T* find(const string& key) const {
        Node* node = findNode(root, key);
        return (node == nullptr) ? nullptr : &node->value;
    }

    // Removes a key. Returns false if it does not exist.
    bool remove(const string& key) {
        bool removed = false;
        root = removeNode(root, key, removed);

        if (removed) count--;
        return removed;
    }

    // Calls visit(key, value) for each item in ascending key order.
    // Example: tree.inOrder(showPassenger);
    void inOrder(void (*visit)(const string&, const T&)) const {
        if (visit != nullptr) {
            inOrderNode(root, visit);
        }
    }

    // Returns the height of the whole tree. Empty tree has height 0.
    int height() const {
        return getHeight(root);
    }

    int size() const {
        return count;
    }

    bool isEmpty() const {
        return count == 0;
    }

    void clear() {
        destroy(root);
        root = nullptr;
        count = 0;
    }
};

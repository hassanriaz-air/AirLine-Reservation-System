// HashTable.h - hash table with separate chaining, string keys 
// Used for: city name -> index, flight number -> flight, seat key -> passport.
#pragma once
#include <string>
using namespace std;

template <typename V>
class HashTable {
private:
    struct Node {
        string key;
        V value;
        Node* next;
        Node(const string& k, const V& v) : key(k), value(v), next(nullptr) {}
    };

    Node** table;   // array of chain heads
    int buckets;
    int count;

    int hashOf(const string& key) const {
        unsigned long h = 0;
        for (char c : key)
            h = h * 31 + (unsigned char)c;
        return (int)(h % buckets);
    }

public:
    HashTable(int bucketCount) : table(nullptr), buckets(bucketCount), count(0) {
        if (buckets < 1) buckets = 1;
        table = new Node * [buckets];
        for (int i = 0; i < buckets; i++)
            table[i] = nullptr;
    }

    // Delete every node of every chain, then the bucket array
    ~HashTable() {
        for (int i = 0; i < buckets; i++) {
            Node* cur = table[i];
            while (cur != nullptr) {
                Node* next = cur->next;
                delete cur;
                cur = next;
            }
        }
        delete[] table;
    }

    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    // Returns false if the key already exists
    bool insert(const string& key, const V& value) {
        if (find(key) != nullptr) return false;
        int b = hashOf(key);
        Node* node = new Node(key, value);
        node->next = table[b];     // add at the head of the chain
        table[b] = node;
        count++;
        return true;
    }

    // Returns the address of the stored value, or nullptr if missing
    V* find(const string& key) {
        for (Node* cur = table[hashOf(key)]; cur != nullptr; cur = cur->next)
            if (cur->key == key) return &cur->value;
        return nullptr;
    }

    const V* find(const string& key) const {
        for (Node* cur = table[hashOf(key)]; cur != nullptr; cur = cur->next)
            if (cur->key == key) return &cur->value;
        return nullptr;
    }

    bool remove(const string& key) {
        int b = hashOf(key);
        Node* prev = nullptr;
        Node* cur = table[b];
        while (cur != nullptr) {
            if (cur->key == key) {
                if (prev == nullptr) table[b] = cur->next;
                else prev->next = cur->next;
                delete cur;
                count--;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }

    void clear() {
        for (int i = 0; i < buckets; i++) {
            Node* cur = table[i];
            while (cur != nullptr) {
                Node* next = cur->next;
                delete cur;
                cur = next;
            }
            table[i] = nullptr;
        }
        count = 0;
    }

    int size() const { return count; }
};

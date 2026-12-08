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
        return (int)(h % (unsigned long)buckets);
    }

    static bool isPrime(int n) {
        if (n < 2) return false;
        if (n == 2) return true;
        if (n % 2 == 0) return false;
        for (int d = 3; d * d <= n; d += 2) {
            if (n % d == 0) return false;
        }
        return true;
    }

    static int nextPrime(int n) {
        if (n <= 2) return 2;
        if (n % 2 == 0) n++;
        while (!isPrime(n)) n += 2;
        return n;
    }

    void rehash(int newBuckets) {
        if (newBuckets <= buckets) return;

        Node** newTable = new Node * [newBuckets];
        for (int i = 0; i < newBuckets; i++)
            newTable[i] = nullptr;

        int oldBuckets = buckets;
        buckets = newBuckets;

        for (int i = 0; i < oldBuckets; i++) {
            Node* cur = table[i];
            while (cur != nullptr) {
                Node* next = cur->next;
                int b = hashOf(cur->key);
                cur->next = newTable[b];
                newTable[b] = cur;
                cur = next;
            }
        }

        delete[] table;
        table = newTable;
    }

public:
    HashTable(int bucketCount = 17) : table(nullptr), buckets(bucketCount), count(0) {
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
        if (buckets < 100000000 && (count + 1) * 4 > buckets * 3) {
            rehash(nextPrime(buckets * 2 + 1));
        }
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
    int bucketCount() const { return buckets; }
};

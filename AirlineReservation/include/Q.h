// Queue.h - linked-list FIFO queue
// Used for BFS order and for the waitlist inside every Flight.
// contains() and removeValue() need T to have operator==.
#pragma once

template <typename T>
class Queue {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& v) : data(v), next(nullptr) {}
    };

    Node* frontNode;   // next to leave
    Node* rearNode;    // last to arrive
    int count;

public:
    Queue() : frontNode(nullptr), rearNode(nullptr), count(0) {}

    // Delete every node: dequeue until empty
    ~Queue() {
        while (!isEmpty()) dequeue();
    }

    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    void enqueue(const T& x) {
        Node* node = new Node(x);
        if (rearNode == nullptr) {       // empty queue
            frontNode = node;
            rearNode = node;
        }
        else {
            rearNode->next = node;
            rearNode = node;
        }
        count++;
    }

    // Removes and returns the front item. Caller checks isEmpty() first.
    T dequeue() {
        if (frontNode == nullptr) return T();
        Node* old = frontNode;
        T value = old->data;
        frontNode = old->next;
        if (frontNode == nullptr) rearNode = nullptr;   // queue became empty
        delete old;
        count--;
        return value;
    }

    bool isEmpty() const { return count == 0; }
    int size() const { return count; }

    bool contains(const T& x) const {
        for (Node* cur = frontNode; cur != nullptr; cur = cur->next)
            if (cur->data == x) return true;
        return false;
    }

    // Removes the first matching item from anywhere in the line.
    // Returns false if it was not found.
    bool removeValue(const T& x) {
        Node* prev = nullptr;
        Node* cur = frontNode;
        while (cur != nullptr) {
            if (cur->data == x) {
                if (prev == nullptr) frontNode = cur->next;   // it was first
                else prev->next = cur->next;
                if (cur == rearNode) rearNode = prev;         // it was last
                delete cur;
                count--;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }
};

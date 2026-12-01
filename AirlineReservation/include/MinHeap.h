#pragma once
#include "DynArray.h"

template <typename T>
class MinHeap {
private:
    DynArray<T> data;
    int n;

public:
    MinHeap() : n(0) {}

    MinHeap(const MinHeap&) = delete;
    MinHeap& operator=(const MinHeap&) = delete;

    void push(const T& x) {
        if (n == data.size())
            data.push(x);
        else
            data[n] = x;

        int i = n;
        n++;

        while (i > 0) {
            int parent = (i - 1) / 2;

            if (!(data[i] < data[parent]))
                break;

            T temp = data[i];
            data[i] = data[parent];
            data[parent] = temp;

            i = parent;
        }
    }

    T pop() {
        if (isEmpty())
            return T();

        T smallest = data[0];

        n--;

        if (n > 0) {
            data[0] = data[n];

            int i = 0;

            while (true) {
                int left = 2 * i + 1;
                int right = 2 * i + 2;
                int smallestChild = i;

                if (left < n && data[left] < data[smallestChild])
                    smallestChild = left;

                if (right < n && data[right] < data[smallestChild])
                    smallestChild = right;

                if (smallestChild == i)
                    break;

                T temp = data[i];
                data[i] = data[smallestChild];
                data[smallestChild] = temp;

                i = smallestChild;
            }
        }

        return smallest;
    }

    bool isEmpty() const {
        return n == 0;
    }

    int size() const {
        return n;
    }
};

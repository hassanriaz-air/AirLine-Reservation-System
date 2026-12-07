// DynArray.h - growable array, our own replacement for the banned STL one
#pragma once

template <typename T>
class DynArray {
private:
    T* data;     // the storage
    int count;   // items in use
    int cap;     // slots available

    // Replace the storage with one twice as big
    void grow() {
        T* bigger = new T[cap * 2];
        for (int i = 0; i < count; i++)
            bigger[i] = data[i];
        delete[] data;               // free the old one
        data = bigger;
        cap *= 2;
    }

public:
    DynArray() : data(new T[4]), count(0), cap(4) {}

    ~DynArray() { delete[] data; }

    // Copying is disabled: two copies would delete the same memory
    DynArray(const DynArray&) = delete;
    DynArray& operator=(const DynArray&) = delete;

    void push(const T& x) {
        if (count == cap) grow();
        data[count++] = x;
    }

    T& operator[](int i) { return data[i]; }
    const T& operator[](int i) const { return data[i]; }

    int size() const { return count; }

    // Forget all items; the storage is kept for reuse
    void clear() {
        for (int i = 0; i < count; i++)
            data[i] = T();
        count = 0;
    }
};
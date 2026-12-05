#pragma once


// a handmade vector
template <typename T>
class HandMadeVector {
private:
    T* data;
    int size;
    int capacity;
    void claim() {
        capacity *= 2;
        T* newData = new T[capacity];
        for (int i = 0; i < size; i++) {
            newData[i] = data[i];
        }
        delete[]data;
        data = newData;
    }
public:
    HandMadeVector() {
        size = 0;
        capacity = 2;
        data = new T[capacity];
    }
    ~HandMadeVector() {
        delete[] data;
    }
    HandMadeVector(const HandMadeVector& other) : data(new T[other.capacity]), size(other.size), capacity(other.capacity) {
        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
    }
    HandMadeVector& operator=(const HandMadeVector& other) {
        if (this == &other) return *this;

        T* newData = new T[other.capacity];
        for (int i = 0; i < other.size; i++) {
            newData[i] = other.data[i];
        }
        delete[] data;
        data = newData;
        size = other.size;
        capacity = other.capacity;
        return *this;
    }
    void pushBack(T value) {
        if (size == capacity) {
            claim();
        }
        data[size] = value;
        size++;
    }
    void pushFront(T value) {
        if (size == capacity) { claim(); }
        T* newData = new T[capacity];
        newData[0] = value;
        for (int i = 0; i < size; i++) {
            newData[i + 1] = data[i];
        }
        delete[] data;
        data = newData;
        size++;
    }
    int getSize() { return size; }
    int getCapacity() { return capacity; }
    T& operator[](int index) { return data[index]; }

};


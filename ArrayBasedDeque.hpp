#pragma once

#include <stdexcept>

// a deque based on a normal array
template<typename T>
class ArrayBasedDeque {
private:
    int size;
    int capacity;
    T* array;

public:
    explicit ArrayBasedDeque(int cap) : size(0), capacity(cap) {
        if (capacity <= 0) {
            throw std::invalid_argument("Capacity must be positive");
        }
        array = new T[capacity];
    }

    ~ArrayBasedDeque() {
        delete[] array;
    }
    
    ArrayBasedDeque(const ArrayBasedDeque& other)
        : size(0), capacity(other.capacity), array(new T[other.capacity]) {
        for (int i = 0; i < other.size; i++) {
            array[i] = other.array[i];
            size++;
        }
    }

    ArrayBasedDeque& operator=(const ArrayBasedDeque& other) {
        if (this == &other) {
            return *this;
        }

        T* newArray = new T[other.capacity];
        for (int i = 0; i < other.size; i++) {
            newArray[i] = other.array[i];
        }

        delete[] array;
        array = newArray;
        size = other.size;
        capacity = other.capacity;

        return *this;
    }

    bool isEmpty() const {
        return (size == 0);
    }

    bool isFull() const {
        return (size == capacity);
    }

    void pushFront(T value) {
        if (isFull()) {
            throw std::overflow_error("The deque is full");
        }
        if (isEmpty()) {
            array[0] = value;
            size++;
            return;
        }
        for (int i = size - 1; i >= 0; i--) {
            array[i + 1] = array[i];
        }
        array[0] = value;
        size++;
    }

    void pushBack(T value) {
        if (isFull()) {
            throw std::overflow_error("The deque is full");
        }
        if (isEmpty()) {
            array[0] = value;
            size++;
            return;
        }
        array[size++] = value;
    }

    T popBack() {
        if (isEmpty()) {
            throw std::runtime_error("The deque is empty");
        }
        T data = array[size - 1];
        size--;
        return data;
    }

    T popFront() {
        if (isEmpty()) {
            throw std::runtime_error("The deque is empty");
        }
        T data = array[0];
        size--;
        for (int i = 0; i < size; i++) {
            array[i] = array[i + 1];
        }
        return data;
    }

    T peekFront() const {
        if (isEmpty()) {
            throw std::runtime_error("The deque is empty");
        }
        return array[0];
    }

    T peekBack() const {
        if (isEmpty()) {
            throw std::runtime_error("The deque is empty");
        }
        return array[size - 1];
    }

    int getSize() const {
        return size;
    }
};
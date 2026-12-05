#pragma once

#include <stdexcept>

// a priority queue based on a dynamic array (smaller value = higher priority)
template<typename T>
class ArrayBasedPriorityQueue {
private:
    int size;
    int capacity;
    T* array;

public:
    explicit ArrayBasedPriorityQueue(int cap) : size(0), capacity(cap), array(nullptr) {
        if (capacity <= 0) {
            throw std::invalid_argument("Capacity must be positive");
        }
        array = new T[capacity];
    }

    ~ArrayBasedPriorityQueue() {
        delete[] array;
    }

    ArrayBasedPriorityQueue(const ArrayBasedPriorityQueue&) = delete;
    ArrayBasedPriorityQueue& operator=(const ArrayBasedPriorityQueue&) = delete;

    void enqueue(T value) {
        if (size == capacity) {
            throw std::overflow_error("The queue is full");
        }
        if (size == 0) {
            array[0] = value;
            size++;
            return;
        }
        int i;
        for (i = size - 1; i >= 0; i--) {
            if (value < array[i]) {
                array[i + 1] = array[i];
            }
            else {
                break;
            }
        }
        array[i + 1] = value;
        size++;
    }

    T dequeue() {
        if (size == 0) {
            throw std::runtime_error("The queue is empty");
        }
        T data = array[0];
        for (int i = 0; i < size - 1; i++) {
            array[i] = array[i + 1];
        }
        size--;
        return data;
    }

    T peek() const {
        if (size == 0) {
            throw std::runtime_error("The queue is empty");
        }
        return array[0];
    }

    bool isEmpty() const {
        return (size == 0);
    }

    bool isFull() const {
        return (size == capacity);
    }

    int getSize() const {
        return size;
    }
};
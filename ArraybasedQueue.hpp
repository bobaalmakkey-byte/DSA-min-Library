#pragma once

#include <stdexcept>

// a circular queue based on a dynamic array
template<typename T>
class ArrayBasedQueue {
private:
    int front;
    int rear;
    int size;
    int capacity;
    T* array;

public:
    explicit ArrayBasedQueue(int cap) : front(0), rear(0), size(0), capacity(cap), array(nullptr) {
        if (capacity <= 0) {
            throw std::invalid_argument("Capacity must be positive");
        }
        array = new T[capacity];
    }

    ~ArrayBasedQueue() {
        delete[] array;
    }

    ArrayBasedQueue(const ArrayBasedQueue& other)
        : front(0), rear(other.size% other.capacity), size(other.size), capacity(other.capacity), array(new T[other.capacity]) {
        for (int i = 0; i < size; i++) {
            array[i] = other.array[(other.front + i) % other.capacity];
        }
        if (size == capacity) {
            rear = 0;
        }
    }

    ArrayBasedQueue& operator=(const ArrayBasedQueue& other) {
        if (this == &other) {
            return *this;
        }

        T* newArray = new T[other.capacity];
        for (int i = 0; i < other.size; i++) {
            newArray[i] = other.array[(other.front + i) % other.capacity];
        }

        delete[] array;
        array = newArray;
        capacity = other.capacity;
        size = other.size;
        front = 0;
        rear = (size == capacity) ? 0 : size;

        return *this;
    }

    void enqueue(T value) {
        if (isFull()) {
            throw std::overflow_error("Queue is full");
        }
        array[rear] = value;
        rear = (rear + 1) % capacity;
        size++;
    }

    T dequeue() {
        if (isEmpty()) {
            throw std::runtime_error("Queue is empty");
        }
        T data = array[front];
        front = (front + 1) % capacity;
        size--;
        return data;
    }

    T peek() const {
        if (isEmpty()) {
            throw std::runtime_error("Queue is empty");
        }
        return array[front];
    }

    bool isEmpty() const {
        return (size == 0);
    }

    bool isFull() const {
        return (size == capacity);
    }
};
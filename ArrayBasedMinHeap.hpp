#pragma once

#include <iostream>
#include <stdexcept>

template<typename T>
class ArrayBasedMinHeap {
private:
    T* heap;
    int capacity;
    int size;

    int getParent(int index) const {
        return (index - 1) / 2;
    }

    bool hasParent(int index) const {
        return index > 0;
    }

    int compareChilds(int index) const {
        int left = 2 * index + 1;
        int right = left + 1;

        if (left >= size) {
            return -1;
        }
        if (right >= size) {
            return left;
        }
        return (heap[left] < heap[right]) ? left : right;
    }

    void resize() {
        int newCapacity = capacity * 2;
        T* newHeap = new T[newCapacity];

        for (int i = 0; i < size; i++) {
            newHeap[i] = heap[i];
        }

        delete[] heap;
        heap = newHeap;
        capacity = newCapacity;
    }

    void heapifyUp(int index) {
        while (hasParent(index) && heap[index] < heap[getParent(index)]) {
            T temp = heap[index];
            heap[index] = heap[getParent(index)];
            heap[getParent(index)] = temp;
            index = getParent(index);
        }
    }

    void heapifyDown(int index) {
        int childIndex = compareChilds(index);
        while (childIndex != -1 && heap[index] > heap[childIndex]) {
            T temp = heap[index];
            heap[index] = heap[childIndex];
            heap[childIndex] = temp;
            index = childIndex;
            childIndex = compareChilds(index);
        }
    }

public:
    ArrayBasedMinHeap() : heap(new T[1]), capacity(1), size(0) {}

    ~ArrayBasedMinHeap() {
        delete[] heap;
    }

    ArrayBasedMinHeap(const ArrayBasedMinHeap& other)
        : heap(new T[other.capacity]), capacity(other.capacity), size(other.size) {
        for (int i = 0; i < size; i++) {
            heap[i] = other.heap[i];
        }
    }

    ArrayBasedMinHeap& operator=(const ArrayBasedMinHeap& other) {
        if (this == &other) return *this;

        T* newHeap = new T[other.capacity];
        for (int i = 0; i < other.size; i++) {
            newHeap[i] = other.heap[i];
        }

        delete[] heap;
        heap = newHeap;
        capacity = other.capacity;
        size = other.size;

        return *this;
    }

    void insert(T value) {
        if (size == capacity) resize();
        heap[size] = value;
        size++;
        heapifyUp(size - 1);
    }

    void pop() {
        if (size == 0) return;
        heap[0] = heap[size - 1];
        size--;
        if (size > 0) {
            heapifyDown(0);
        }
    }

    void deleteAt(int index) {
        if (index < 0 || index >= size) return;

        if (index == size - 1) {
            size--;
            return;
        }

        heap[index] = heap[size - 1];
        size--;

        if (index > 0 && heap[index] < heap[getParent(index)]) {
            heapifyUp(index);
        }
        else {
            heapifyDown(index);
        }
    }

    const T& peek() const {
        if (size == 0) {
            throw std::runtime_error("Heap is empty");
        }
        return heap[0];
    }

    int getSize() const {
        return size;
    }

    void print() const {
        for (int i = 0; i < size; i++) {
            std::cout << heap[i] << " ";
        }
        if (size > 0) {
            std::cout << std::endl;
        }
    }
};
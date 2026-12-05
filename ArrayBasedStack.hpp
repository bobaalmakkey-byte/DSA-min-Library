#pragma once

#include <iostream>
#include <stdexcept>

template <typename T>
class arrayBasedStack {
private:
    int maxSize;
    int top;
    T* stackArray;

public:
    explicit arrayBasedStack(int size) : maxSize(size), top(-1), stackArray(nullptr) {
        if (maxSize <= 0) {
            throw std::invalid_argument("Stack size must be positive");
        }
        stackArray = new T[maxSize];
    }

    ~arrayBasedStack() {
        delete[] stackArray;
    }

    arrayBasedStack(const arrayBasedStack& other)
        : maxSize(other.maxSize), top(other.top), stackArray(new T[other.maxSize]) {
        for (int i = 0; i <= top; i++) {
            stackArray[i] = other.stackArray[i];
        }
    }

    arrayBasedStack& operator=(const arrayBasedStack& other) {
        if (this == &other) {
            return *this;
        }

        T* newArray = new T[other.maxSize];
        for (int i = 0; i <= other.top; i++) {
            newArray[i] = other.stackArray[i];
        }

        delete[] stackArray;
        stackArray = newArray;
        maxSize = other.maxSize;
        top = other.top;

        return *this;
    }

    void push(T value) {
        if (isFull()) {
            std::cout << "the stack is already filled" << std::endl;
            return;
        }
        top++;
        stackArray[top] = value;
    }

    T pop() {
        if (isEmpty()) {
            std::cout << "There is no element to delete" << std::endl;
            return T();
        }
        return stackArray[top--];
    }

    T peek() const {
        if (isEmpty()) {
            std::cout << "There is no element in the array" << std::endl;
            return T();
        }
        return stackArray[top];
    }

    bool isFull() const {
        return (top == maxSize - 1);
    }

    bool isEmpty() const {
        return (top == -1);
    }
};
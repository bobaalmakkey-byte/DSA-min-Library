#pragma once

#include <iostream>
#include "Node.hpp"

template<typename T>
class LinkedListBasedStack {
private:
    Node<T>* topNode;

    void copyFrom(const LinkedListBasedStack& other) {
        if (other.topNode == nullptr) {
            topNode = nullptr;
            return;
        }

        topNode = new Node<T>(other.topNode->data);
        Node<T>* currCopy = topNode;
        Node<T>* currOther = other.topNode->next;

        while (currOther != nullptr) {
            currCopy->next = new Node<T>(currOther->data);
            currCopy = currCopy->next;
            currOther = currOther->next;
        }
    }

public:
    LinkedListBasedStack() : topNode(nullptr) {}

    ~LinkedListBasedStack() {
        clear();
    }

    LinkedListBasedStack(const LinkedListBasedStack& other) : topNode(nullptr) {
        copyFrom(other);
    }

    LinkedListBasedStack& operator=(const LinkedListBasedStack& other) {
        if (this == &other) {
            return *this;
        }

        clear();
        copyFrom(other);
        return *this;
    }

    void clear() {
        while (!isEmpty()) {
            pop();
        }
    }

    void push(T value) {
        Node<T>* newNode = new Node<T>(value);
        newNode->next = topNode;
        topNode = newNode;
    }

    T pop() {
        if (isEmpty()) {
            std::cout << "Stack is empty" << std::endl;
            return T();
        }
        Node<T>* temp = topNode;
        T value = temp->data;
        topNode = topNode->next;
        delete temp;
        return value;
    }

    T peek() const {
        if (isEmpty()) {
            std::cout << "Stack is empty" << std::endl;
            return T();
        }
        return topNode->data;
    }

    bool isEmpty() const {
        return topNode == nullptr;
    }
};
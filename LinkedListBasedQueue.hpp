#pragma once

#include <stdexcept>
#include "Node.hpp"

template<typename T>
class LinkedListBasedQueue {
private:
    Node<T>* front;
    Node<T>* rear;

    void clear() {
        while (front != nullptr) {
            Node<T>* temp = front;
            front = front->next;
            delete temp;
        }
        rear = nullptr;
    }

public:
    LinkedListBasedQueue() : front(nullptr), rear(nullptr) {}

    ~LinkedListBasedQueue() {
        clear();
    }

    LinkedListBasedQueue(const LinkedListBasedQueue& other) : front(nullptr), rear(nullptr) {
        Node<T>* current = other.front;
        while (current != nullptr) {
            enqueue(current->data);
            current = current->next;
        }
    }

    LinkedListBasedQueue& operator=(const LinkedListBasedQueue& other) {
        if (this == &other) {
            return *this;
        }

        clear();

        Node<T>* current = other.front;
        while (current != nullptr) {
            enqueue(current->data);
            current = current->next;
        }

        return *this;
    }

    void enqueue(const T& value) {
        Node<T>* newNode = new Node<T>(value);
        if (front == nullptr) {
            front = newNode;
            rear = newNode;
            return;
        }
        rear->next = newNode;
        rear = newNode;
    }

    T dequeue() {
        if (front == nullptr) {
            throw std::runtime_error("the Queue is empty!!");
        }

        Node<T>* oldFront = front;
        T data = oldFront->data;
        front = front->next;

        if (front == nullptr) {
            rear = nullptr;
        }

        delete oldFront;
        return data;
    }

    T peek() const {
        if (front == nullptr) {
            throw std::runtime_error("the Queue is empty!!");
        }
        return front->data;
    }

    bool isEmpty() const {
        return front == nullptr;
    }
};
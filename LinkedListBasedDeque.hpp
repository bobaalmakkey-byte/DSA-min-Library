#pragma once

#include <stdexcept>
#include "Node.hpp"

// A deque based on a singly linked list
template<typename T>
class LinkedListBasedDeque {
public:
    Node<T>* head;
    Node<T>* tail;

    LinkedListBasedDeque() : head(nullptr), tail(nullptr) {}

    ~LinkedListBasedDeque() {
        clear();
    }

    LinkedListBasedDeque(const LinkedListBasedDeque& other) : head(nullptr), tail(nullptr) {
        Node<T>* curr = other.head;
        while (curr != nullptr) {
            pushBack(curr->data);
            curr = curr->next;
        }
    }

    LinkedListBasedDeque& operator=(const LinkedListBasedDeque& other) {
        if (this == &other) {
            return *this;
        }

        clear();

        Node<T>* curr = other.head;
        while (curr != nullptr) {
            pushBack(curr->data);
            curr = curr->next;
        }

        return *this;
    }


    void clear() {
        Node<T>* current = head;
        while (current != nullptr) {
            Node<T>* temp = current;
            current = current->next;
            delete temp;
        }
        head = nullptr;
        tail = nullptr;
    }

    bool isEmpty() const {
        return (head == nullptr);
    }

    void pushFront(T value) {
        Node<T>* newNode = new Node<T>(value);
        if (isEmpty()) {
            head = newNode;
            tail = newNode;
            return;
        }
        newNode->next = head;
        head = newNode;
    }

    void pushBack(T value) {
        Node<T>* newNode = new Node<T>(value);
        if (isEmpty()) {
            head = newNode;
            tail = newNode;
            return;
        }
        tail->next = newNode;
        tail = newNode;
    }

    T popBack() {
        if (isEmpty()) {
            throw std::runtime_error("The deque is empty");
        }
        if (head == tail) {
            T data = head->data;
            delete head;
            head = nullptr;
            tail = nullptr;
            return data;
        }
        Node<T>* temp = head;
        while (temp->next != tail) {
            temp = temp->next;
        }

        T data = tail->data;
        delete tail;
        temp->next = nullptr;
        tail = temp;
        return data;
    }

    T popFront() {
        if (isEmpty()) {
            throw std::runtime_error("The deque is empty");
        }
        if (head == tail) {
            T data = head->data;
            delete head;
            head = nullptr;
            tail = nullptr;
            return data;
        }
        Node<T>* temp = head;
        T data = temp->data;
        head = head->next;
        delete temp;
        return data;
    }

    T peekFront() const {
        if (isEmpty()) {
            throw std::runtime_error("The deque is empty");
        }
        return head->data;
    }

    T peekBack() const {
        if (isEmpty()) {
            throw std::runtime_error("The deque is empty");
        }
        return tail->data;
    }
};

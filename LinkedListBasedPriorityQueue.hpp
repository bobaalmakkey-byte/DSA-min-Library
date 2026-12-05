#pragma once
 
#include <stdexcept>
#include "Node.hpp"

// a priority queue based on a singly linked list (smaller value = higher priority)
template <typename T>
class LinkedListBasedPriorityQueue {
public:
    Node<T>* head;
    int size;

    LinkedListBasedPriorityQueue() : head(nullptr), size(0) {}

    ~LinkedListBasedPriorityQueue() {
        clear();
    }
    LinkedListBasedPriorityQueue(const LinkedListBasedPriorityQueue& other) : head(nullptr), size(0) {
        Node<T>* curr = other.head;
        while (curr != nullptr) {
            enqueue(curr->data);
            curr = curr->next;
        }
    }

    LinkedListBasedPriorityQueue& operator=(const LinkedListBasedPriorityQueue& other) {
        if (this == &other) {
            return *this;
        }

        clear();

        Node<T>* curr = other.head;
        while (curr != nullptr) {
            enqueue(curr->data);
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
        size = 0;
    }

    bool isEmpty() const {
        return (head == nullptr);
    }

    void enqueue(T value) {
        if (head == nullptr || head->data > value) {
            Node<T>* newNode = new Node<T>(value);
            newNode->next = head;
            head = newNode;
            size++;
            return;
        }

        Node<T>* temp = head;
        while (temp->next != nullptr && temp->next->data < value) {
            temp = temp->next;
        }

        Node<T>* newNode = new Node<T>(value);
        newNode->next = temp->next;
        temp->next = newNode;
        size++;
    }

    T dequeue() {
        if (isEmpty()) {
            throw std::runtime_error("The queue is empty");
        }
        Node<T>* temp = head;
        T data = temp->data;
        head = head->next;
        delete temp;
        size--;
        return data;
    }

    T peek() const {
        if (isEmpty()) {
            throw std::runtime_error("The queue is empty");
        }
        return head->data;
    }

    int getSize() const {
        return size;
    }
};
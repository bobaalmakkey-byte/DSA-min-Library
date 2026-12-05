#pragma once
#include <iostream>
#include <utility>
#include "Node.hpp"

template <typename T>
class LinkedList {
public:
    Node<T>* head;
    Node<T>* tail;
    LinkedList() {
        head = nullptr;
        tail = nullptr;
    }
    ~LinkedList() {
        clear();
    }
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;
    LinkedList(LinkedList&& other) noexcept : head(other.head), tail(other.tail) {
        other.head = nullptr;
        other.tail = nullptr;
    }
    LinkedList& operator=(LinkedList&& other) noexcept {
        if (this == &other) {
            return *this;
        }

        clear();

        head = other.head;
        tail = other.tail;

        other.head = nullptr;
        other.tail = nullptr;

        return *this;

    }
    class Iterator {
    private:
        Node<T>* current;
    public:
        explicit Iterator(Node<T>* node) : current(node) {}

        T& operator*() const { return current->data; }
        T* operator->() const { return &(current->data); }

        Iterator& operator++() {
            if (current) current = current->next;
            return *this;
        }

        bool operator!=(const Iterator& other) const {
            return current != other.current;
        }

        bool operator==(const Iterator& other) const {
            return current == other.current;
        }

        Node<T>* getCurrent() { return current; }
    };
    Iterator begin() { return Iterator(head); }
    Iterator end() { return Iterator(nullptr); }
    Iterator begin() const { return Iterator(head); }
    Iterator end() const { return Iterator(nullptr); }
    Iterator erase(Iterator pos) {
        Node<T>* target = pos.getCurrent();
        if (target == nullptr) return end();

        Node<T>* nextNode = target->next;

        if (target == head) {
            head = head->next;
            if (target == tail) tail = nullptr;
        }
        else {
            Node<T>* prev = head;
            while (prev != nullptr && prev->next != target) {
                prev = prev->next;
            }

            if (prev != nullptr) {
                prev->next = nextNode;
                if (target == tail) tail = prev;
            }
        }
        delete target;
        return Iterator(nextNode);
    }
    T& back() { return tail->data; }
    const T& back() const { return tail->data; }
    void add(T data) {
        Node<T>* newNode = new Node<T>(data);
        if (head == nullptr) {
            head = newNode;
            tail = newNode;
        }
        else {
            tail->next = newNode;
            tail = newNode;
        }
    }
    void printList() {
        Node<T>* temp = head;
        while (temp != nullptr) {
            std::cout << temp->data << " ";
            temp = temp->next;
        }
        std::cout << std::endl;
    }
    int  countNodes() {
        int count = 0;
        Node<T>* temp = head;
        while (temp != nullptr) {
            temp = temp->next;
            count++;
        }
        return count;
    }
    void pushFront(T value) {
        Node<T>* newNode = new Node<T>(value);
        if (head == nullptr) {
            head = newNode;
            tail = newNode;
        }
        else {
            newNode->next = head;
            head = newNode;
        }
    }
    void pushBack(const T& value) {
        Node<T>* newNode = new Node<T>(value);
        if (head == nullptr) {
            head = newNode;
            tail = newNode;
        }
        else {
            tail->next = newNode;
            tail = newNode;
        }
    }
    void pushBack(T&& value) {
        Node<T>* newNode = new Node<T>(std::move(value));
        if (head == nullptr) {
            head = newNode;
            tail = newNode;
        }
        else {
            tail->next = newNode;
            tail = newNode;
        }
    }
    Node<T>* findNode(T value) {
        Node<T>* temp = head;
        while (temp != nullptr) {
            if (temp->data == value)
                return temp;
            temp = temp->next;
        }
        return nullptr;
    }
    void clear() noexcept {
        Node<T>* curr = head;
        while (curr != nullptr) {
            Node<T>* temp = curr;
            curr = curr->next;
            delete temp;
        }
        head = tail = nullptr;
    }
    void deleteNode(T value) {
        Node<T>* temp = head;
        Node<T>* prev = nullptr;
        if (temp != nullptr && temp->data == value) {
            head = head->next;
            delete temp;
            if (head == nullptr) tail = nullptr;
            return;

        }
        while (temp != nullptr) {
            if (temp->data == value) {
                break;
            }
            else {
                prev = temp;
                temp = temp->next;
            }
        }
        if (temp == nullptr) {
            return;
        }
        else {
            if (temp != tail) {
                prev->next = temp->next;
                delete temp;
            }
            else {
                prev->next = nullptr;
                tail = prev;
                delete temp;
            }
        }
    }
};

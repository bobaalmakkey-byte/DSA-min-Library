#pragma once

#include <iostream>
#include "Node2.hpp"

// a circular doubly linked list
template<typename T>
class CircularList {
public:
    Node2<T>* head;
    Node2<T>* tail;

    CircularList() : head(nullptr), tail(nullptr) {}

    ~CircularList() {
        clear();
    }

    CircularList(const CircularList&) = delete;
    CircularList& operator=(const CircularList&) = delete;

    void clear() {
        if (head == nullptr) return;

        tail->next = nullptr;
        Node2<T>* curr = head;
        while (curr != nullptr) {
            Node2<T>* nextNode = curr->next;
            delete curr;
            curr = nextNode;
        }
        head = nullptr;
        tail = nullptr;
    }

    void printList() const {
        if (head == nullptr) {
            std::cout << "Empty" << std::endl;
            return;
        }
        Node2<T>* temp = head;
        do {
            std::cout << temp->data << " ";
            temp = temp->next;
        } while (temp != head);

        std::cout << std::endl;
    }

    void pushBack(T value) {
        Node2<T>* newNode = new Node2<T>(value);
        if (head == nullptr) {
            head = newNode;
            tail = newNode;
            newNode->next = newNode;
            newNode->prev = newNode;
            return;
        }
        newNode->next = head;
        newNode->prev = tail;
        head->prev = newNode;
        tail->next = newNode;
        tail = newNode;
    }

    void pushFront(T value) {
        Node2<T>* newNode = new Node2<T>(value);
        if (head == nullptr) {
            head = newNode;
            tail = newNode;
            newNode->next = newNode;
            newNode->prev = newNode;
            return;
        }
        newNode->next = head;
        newNode->prev = tail;
        head->prev = newNode;
        tail->next = newNode;
        head = newNode;
    }

    void pushAt(T value, int place) {
        if (place <= 1 || head == nullptr) {
            pushFront(value);
            return;
        }

        Node2<T>* temp = head;
        int count = 1;
        while (count < place) {
            count++;
            temp = temp->next;
            if (temp == head) {
                pushBack(value);
                return;
            }
        }

        Node2<T>* newNode = new Node2<T>(value);
        newNode->next = temp;
        newNode->prev = temp->prev;
        temp->prev->next = newNode;
        temp->prev = newNode;
    }

    void popBack() {
        if (head == nullptr)
            return;

        if (head == tail) {
            delete head;
            head = nullptr;
            tail = nullptr;
            return;
        }

        Node2<T>* temp = tail;
        tail = tail->prev;
        tail->next = head;
        head->prev = tail;
        delete temp;
    }

    void popFront() {
        if (head == nullptr)
            return;

        if (head == tail) {
            delete head;
            head = nullptr;
            tail = nullptr;
            return;
        }

        Node2<T>* temp = head;
        head = head->next;
        head->prev = tail;
        tail->next = head;
        delete temp;
    }

    void deleteAt(int place) {
        if (head == nullptr || place < 1)
            return;

        if (place == 1) {
            popFront();
            return;
        }

        Node2<T>* temp = head;
        int count = 1;
        while (count < place) {
            count++;
            temp = temp->next;
            if (temp == head) { 
                return;
            }
        }

        if (temp == tail) {
            popBack();
            return;
        }

        temp->prev->next = temp->next;
        temp->next->prev = temp->prev;
        delete temp;
    }

    Node2<T>* findNode(T value) const {
        if (head == nullptr) {
            std::cout << "Not founded....." << std::endl;
            return nullptr;
        }

        Node2<T>* temp = head;
        do {
            if (temp->data == value)
                return temp;
            temp = temp->next;
        } while (temp != head);

        std::cout << "Not founded....." << std::endl;
        return nullptr;
    }
};
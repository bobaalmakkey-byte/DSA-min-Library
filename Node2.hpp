#pragma once
#include<utility>

// a node with a previous pointer to use with doubley linked lists
template<typename T>
class Node2 {
public:
    T data;
    Node2* next;
    Node2* prev;
    Node2(T data) : data(data), next(nullptr), prev(nullptr) {}
    explicit Node2(T&& val, Node2* nxt = nullptr) : data(std::move(val)), next(nxt) {}

};



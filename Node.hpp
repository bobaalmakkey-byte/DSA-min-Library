#pragma once
#include<utility>

template<typename T>
class Node {
public:
    T data;
    Node* next;
    Node(const T& data) : data(data), next(nullptr) {}
    Node() :next(nullptr) {}
    explicit Node(T&& val, Node* nxt = nullptr) : data(std::move(val)), next(nxt) {}
};

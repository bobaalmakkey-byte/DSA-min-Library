#pragma once

template<typename T>
class TreeNode {
public:
    T data;
    TreeNode* right;
    TreeNode* left;

    explicit TreeNode(T data) : data(data), right(nullptr), left(nullptr) {}

}; 
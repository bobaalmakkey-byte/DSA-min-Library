#pragma once

#include <iostream>
#include <queue>
#include <algorithm>
#include <stdexcept>
#include "TreeNode.hpp"

template<typename T>
class BinarySearchTree {
private:
    TreeNode<T>* root;

    TreeNode<T>* copyTree(const TreeNode<T>* node) const {
        if (node == nullptr) return nullptr;
        TreeNode<T>* newNode = new TreeNode<T>(node->data);
        newNode->left = copyTree(node->left);
        newNode->right = copyTree(node->right);
        return newNode;
    }

    TreeNode<T>* insertHelper(TreeNode<T>* node, const T& value) {
        if (node == nullptr) {
            return new TreeNode<T>(value);
        }

        if (value < node->data) {
            node->left = insertHelper(node->left, value);
        }
        else if (value > node->data) {
            node->right = insertHelper(node->right, value);
        }
        else {
            throw std::runtime_error("Duplicate value is not allowed in BST");
        }

        return node;
    }

    void destroyTree(TreeNode<T>* node) {
        if (node == nullptr) return;
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }

public:
    BinarySearchTree() : root(nullptr) {}

    ~BinarySearchTree() {
        destroyTree(root);
    }

    BinarySearchTree(const BinarySearchTree& other) : root(nullptr) {
        root = copyTree(other.root);
    }

    BinarySearchTree& operator=(const BinarySearchTree& other) {
        if (this == &other) return *this;

        TreeNode<T>* newRoot = copyTree(other.root);
        destroyTree(root);
        root = newRoot;

        return *this;
    }

    void insert(const T& value) {
        root = insertHelper(root, value);
    }

    TreeNode<T>* getRoot() const {
        return root;
    }

    void preOrderTraversal(const TreeNode<T>* start) const {
        if (start != nullptr) {
            std::cout << start->data << " -> ";
            preOrderTraversal(start->left);
            preOrderTraversal(start->right);
        }
    }

    void inOrderTraversal(const TreeNode<T>* start) const {
        if (start != nullptr) {
            inOrderTraversal(start->left);
            std::cout << start->data << " -> ";
            inOrderTraversal(start->right);
        }
    }

    void outOrderTraversal(const TreeNode<T>* start) const {
        if (start != nullptr) {
            outOrderTraversal(start->right);
            std::cout << start->data << " -> ";
            outOrderTraversal(start->left);
        }
    }

    void postOrderTraversal(const TreeNode<T>* start) const {
        if (start != nullptr) {
            postOrderTraversal(start->left);
            postOrderTraversal(start->right);
            std::cout << start->data << " -> ";
        }
    }

    TreeNode<T>* minValue(TreeNode<T>* node) const {
        if (node == nullptr) {
            return nullptr;
        }
        while (node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    TreeNode<T>* deleteNode(TreeNode<T>* node, const T& value) {
        if (node == nullptr) return nullptr;

        if (value < node->data) {
            node->left = deleteNode(node->left, value);
        }
        else if (value > node->data) {
            node->right = deleteNode(node->right, value);
        }
        else {
            if (node->left == nullptr) {
                TreeNode<T>* temp = node->right;
                delete node;
                return temp;
            }
            if (node->right == nullptr) {
                TreeNode<T>* temp = node->left;
                delete node;
                return temp;
            }

            TreeNode<T>* successor = minValue(node->right);
            node->data = successor->data;
            node->right = deleteNode(node->right, successor->data);
        }

        return node;
    }

    void printLevels(TreeNode<T>* node) const {
        if (node == nullptr) {
            std::cout << "The tree is empty" << std::endl;
            return;
        }

        std::queue<TreeNode<T>*> queue;
        queue.push(node);

        int level = 0;

        while (!queue.empty()) {
            int size = static_cast<int>(queue.size());
            std::cout << "Level " << level << ": ";
            level++;

            for (int i = 0; i < size; i++) {
                TreeNode<T>* currentNode = queue.front();
                queue.pop();

                std::cout << currentNode->data << " ";

                if (currentNode->left != nullptr) queue.push(currentNode->left);
                if (currentNode->right != nullptr) queue.push(currentNode->right);
            }

            std::cout << std::endl;
        }
    }

    int maxDepth(const TreeNode<T>* node) const {
        if (node == nullptr) return 0;
        int leftDepth = maxDepth(node->left);
        int rightDepth = maxDepth(node->right);
        return std::max(leftDepth, rightDepth) + 1;
    }

    bool hasPathSum(const TreeNode<T>* node, T sum) const {
        if (node == nullptr) return false;
        if (node->left == nullptr && node->right == nullptr) return (node->data == sum);
        return hasPathSum(node->left, sum - node->data) || hasPathSum(node->right, sum - node->data);
    }

    TreeNode<T>* findLCA(TreeNode<T>* node, const TreeNode<T>* p, const TreeNode<T>* q) const {
        if (node == nullptr || node == p || node == q) return node;

        TreeNode<T>* left = findLCA(node->left, p, q);
        TreeNode<T>* right = findLCA(node->right, p, q);

        if (left != nullptr && right != nullptr) return node;

        return (left != nullptr) ? left : right;
    }

    int minDepth(TreeNode<T>* node) const {
        if (node == nullptr) {
            return 0;
        }
        int depth = 0;
        std::queue<TreeNode<T>*> queue;
        queue.push(node);

        while (!queue.empty()) {
            int size = static_cast<int>(queue.size());
            depth++;
            for (int i = 0; i < size; i++) {
                TreeNode<T>* currentNode = queue.front();
                queue.pop();
                if (currentNode->left == nullptr && currentNode->right == nullptr) return depth;
                if (currentNode->left != nullptr) queue.push(currentNode->left);
                if (currentNode->right != nullptr) queue.push(currentNode->right);
            }
        }
        return depth;
    }
};
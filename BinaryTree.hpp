#pragma once

#include <iostream>
#include "TreeNode.hpp"
#include "LinkedListBasedQueue.hpp"

template<typename T>
class BinaryTree {
private:
    TreeNode<T>* root;

    TreeNode<T>* copyTree(const TreeNode<T>* node) const {
        if (node == nullptr) return nullptr;
        TreeNode<T>* newNode = new TreeNode<T>(node->data);
        newNode->left = copyTree(node->left);
        newNode->right = copyTree(node->right);
        return newNode;
    }

    void destroyTree(TreeNode<T>* node) {
        if (node == nullptr) return;
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }

public:
    BinaryTree() : root(nullptr) {}

    ~BinaryTree() {
        destroyTree(root);
    }

    BinaryTree(const BinaryTree& other) : root(nullptr) {
        root = copyTree(other.root);
    }

    BinaryTree& operator=(const BinaryTree& other) {
        if (this == &other) return *this;

        TreeNode<T>* newRoot = copyTree(other.root);
        destroyTree(root);
        root = newRoot;

        return *this;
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

    void dfsTraversal(const TreeNode<T>* start) const {
        if (start == nullptr) return;
        std::cout << start->data << " ";
        dfsTraversal(start->left);
        dfsTraversal(start->right);
    }

    void bfsTraversal(TreeNode<T>* start) const {
        if (start == nullptr) return;

        LinkedListBasedQueue<TreeNode<T>*> q;
        q.enqueue(start);
        while (!q.isEmpty()) {
            TreeNode<T>* currentNode = q.dequeue();
            std::cout << currentNode->data << " ";
            if (currentNode->left != nullptr) q.enqueue(currentNode->left);
            if (currentNode->right != nullptr) q.enqueue(currentNode->right);
        }
    }

    void insert(T value) {
        if (root == nullptr) {
            root = new TreeNode<T>(value);
            return;
        }

        LinkedListBasedQueue<TreeNode<T>*> q;
        q.enqueue(root);

        while (!q.isEmpty()) {
            TreeNode<T>* currentNode = q.dequeue();

            if (currentNode->left == nullptr) {
                currentNode->left = new TreeNode<T>(value);
                return;
            }
            if (currentNode->right == nullptr) {
                currentNode->right = new TreeNode<T>(value);
                return;
            }

            q.enqueue(currentNode->left);
            q.enqueue(currentNode->right);
        }
    }

    bool search(const T& value) const {
        if (root == nullptr) return false;

        LinkedListBasedQueue<TreeNode<T>*> q;
        q.enqueue(root);

        while (!q.isEmpty()) {
            TreeNode<T>* currentNode = q.dequeue();
            if (currentNode->data == value) return true;
            if (currentNode->left != nullptr) q.enqueue(currentNode->left);
            if (currentNode->right != nullptr) q.enqueue(currentNode->right);
        }
        return false;
    }

    int countNodes() const {
        if (root == nullptr) return 0;

        LinkedListBasedQueue<TreeNode<T>*> q;
        q.enqueue(root);
        int count = 0;
        while (!q.isEmpty()) {
            TreeNode<T>* currentNode = q.dequeue();
            count++;
            if (currentNode->left != nullptr) q.enqueue(currentNode->left);
            if (currentNode->right != nullptr) q.enqueue(currentNode->right);
        }
        return count;
    }

    TreeNode<T>* getRoot() const {
        return root;
    }
};
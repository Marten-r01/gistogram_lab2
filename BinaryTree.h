#pragma once
#include <cstddef>
#include <vector>
#include <stdexcept>
#include <algorithm>
#include <limits>

template <typename K, typename V>
class BinarySearchTree {
private:
    struct Node {
        K key;        // Ключ (индекс бина)
        V value;      // Значение (объект Bin)
        Node* left;
        Node* right;
        Node* parent; // Для удобства удаления

        Node(const K& k, const V& v, Node* p = nullptr)
            : key(k), value(v), parent(p), left(nullptr), right(nullptr) {}
    };

    Node* root_;
    int nodeCount_;
    mutable size_t comparison_count_ = 0; // Для бенчмарка

    // Вспомогательные методы
    Node* findNode(const K& key) const {
        Node* cur = root_;
        while (cur != nullptr) {
            ++comparison_count_;
            if (key == cur->key) return cur;
            cur = (key < cur->key) ? cur->left : cur->right;
        }
        return nullptr;
    }

    void clearRecursive(Node* node) {
        if (!node) return;
        clearRecursive(node->left);
        clearRecursive(node->right);
        delete node;
        --nodeCount_;
    }

    Node* findMinNode(Node* node) const {
        while (node && node->left) node = node->left;
        return node;
    }

    void getAllRecursive(Node* node, std::vector<std::pair<K, V>>& out) const {
        if (!node) return;
        getAllRecursive(node->left, out);
        out.emplace_back(node->key, node->value);
        getAllRecursive(node->right, out);
    }

    bool isBSTRecursive(Node* node, const K& minVal, const K& maxVal) const {
        if (!node) return true;
        if (node->key <= minVal || node->key >= maxVal) return false;
        return isBSTRecursive(node->left, minVal, node->key) &&
            isBSTRecursive(node->right, node->key, maxVal);
    }

public:
    BinarySearchTree() : root_(nullptr), nodeCount_(0) {}
    ~BinarySearchTree() { clear(); }

    // === Ключевые методы для лабы ===
    void insert(const K& key, const V& value) {
        if (contains(key)) return; // Или обновить value

        Node* newNode = new Node(key, value);
        if (!root_) {
            root_ = newNode;
            ++nodeCount_;
            return;
        }

        Node* cur = root_;
        Node* parent = nullptr;
        while (cur) {
            parent = cur;
            if (key < cur->key) cur = cur->left;
            else cur = cur->right;
        }

        if (key < parent->key) parent->left = newNode;
        else parent->right = newNode;
        newNode->parent = parent;
        ++nodeCount_;
    }

    V* find(const K& key) {
        Node* found = findNode(key);
        return found ? &(found->value) : nullptr;
    }

    bool contains(const K& key) const {
        return findNode(key) != nullptr;
    }

    void remove(const K& key) {
        Node* del = findNode(key);
        if (!del) throw std::runtime_error("Element not found");

        // Случай 1: 0 или 1 потомок
        if (!del->left || !del->right) {
            Node* child = (del->left) ? del->left : del->right;

            if (del == root_) root_ = child;
            else if (del->parent->left == del) del->parent->left = child;
            else del->parent->right = child;

            if (child) child->parent = del->parent;

            delete del;
            --nodeCount_;
        }
        // Случай 2: 2 потомка
        else {
            Node* successor = findMinNode(del->right);
            del->key = successor->key;
            del->value = successor->value;

            // Удаляем successor
            if (successor->parent->left == successor) {
                successor->parent->left = successor->right;
                if (successor->right) successor->right->parent = successor->parent;
            }
            else {
                successor->parent->right = successor->right;
                if (successor->right) successor->right->parent = successor->parent;
            }
            delete successor;
            --nodeCount_;
        }
    }

    // === Методы для бенчмарка ===
    size_t size() const { return nodeCount_; }
    size_t getComparisonCount() const { return comparison_count_; }
    void resetComparisonCount() { comparison_count_ = 0; }

    // === Вспомогательные методы ===
    void clear() {
        clearRecursive(root_);
        root_ = nullptr;
        nodeCount_ = 0;
    }

    std::vector<std::pair<K, V>> getAll() const {
        std::vector<std::pair<K, V>> result;
        getAllRecursive(root_, result);
        return result;
    }

    // Для отладки
    bool isBinarySearchTree() const {
        return isBSTRecursive(root_, std::numeric_limits<K>::lowest(),
            std::numeric_limits<K>::max());
    }
};
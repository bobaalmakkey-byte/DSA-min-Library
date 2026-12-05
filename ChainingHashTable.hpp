#pragma once

#include <vector>
#include <functional>
#include <cstddef>
#include <utility>
#include <cmath>
#include "LinkedList.hpp"

template <typename Key, typename Value, typename Hash = std::hash<Key>>
class ChainingHashTable {
private:
    struct Entry {
        Key key;
        Value value;
        Entry(const Key& k, const Value& v) : key(k), value(v) {}
        Entry(Key&& k, Value&& v) noexcept : key(std::move(k)), value(std::move(v)) {}
    };

    std::vector<LinkedList<Entry>> table;
    std::size_t currentSize;
    std::size_t maxSize;
    Hash hasher;
    static constexpr double LOAD_FACTOR_THRESHOLD = 0.75;

    std::size_t hashFunction(const Key& key) const {
        return hasher(key) % maxSize;
    }

    template <typename K, typename V>
    void insertInternal(K&& key, V&& value) {
        std::size_t idx = hashFunction(key);
        for (auto& item : table[idx]) {
            if (item.key == key) {
                item.value = std::forward<V>(value);
                return;
            }
        }
        table[idx].pushBack(Entry(std::forward<K>(key), std::forward<V>(value)));
        ++currentSize;
    }

    void rehash() {
        std::size_t newSize = maxSize * 2;
        rehashTo(newSize);
    }

    void rehashTo(std::size_t newSize) {
        if (newSize <= maxSize) return;

        std::vector<LinkedList<Entry>> newTable(newSize);
        std::vector<LinkedList<Entry>> oldTable = std::move(table);
        table = std::move(newTable);
        maxSize = newSize;
        currentSize = 0;

        for (auto& bucket : oldTable) {
            for (auto& entry : bucket) {
                insertInternal(std::move(entry.key), std::move(entry.value));
            }
        }
    }

public:
    explicit ChainingHashTable(int size = 8)
        : table(size > 0 ? static_cast<std::size_t>(size) : 1),
        currentSize(0),
        maxSize(size > 0 ? static_cast<std::size_t>(size) : 1) {
    }

    ~ChainingHashTable() = default;

    ChainingHashTable(const ChainingHashTable&) = delete;
    ChainingHashTable& operator=(const ChainingHashTable&) = delete;

    ChainingHashTable(ChainingHashTable&& other) noexcept
        : table(std::move(other.table)),
        currentSize(other.currentSize),
        maxSize(other.maxSize),
        hasher(std::move(other.hasher)) {
        other.currentSize = 0;
        other.maxSize = 1;
        other.table = std::vector<LinkedList<Entry>>(other.maxSize);
    }

    ChainingHashTable& operator=(ChainingHashTable&& other) noexcept {
        if (this == &other) return *this;

        table = std::move(other.table);
        hasher = std::move(other.hasher);
        maxSize = other.maxSize;
        currentSize = other.currentSize;

        other.maxSize = 1;
        other.currentSize = 0;
        other.table = std::vector<LinkedList<Entry>>(other.maxSize);

        return *this;
    }

    template <typename K, typename V>
    void insert(K&& key, V&& value) {
        insertInternal(std::forward<K>(key), std::forward<V>(value));
        if (static_cast<double>(currentSize) / static_cast<double>(maxSize) > LOAD_FACTOR_THRESHOLD) {
            rehash();
        }
    }

    bool get(const Key& key, Value& outValue) const {
        if (maxSize == 0) return false;
        std::size_t idx = hashFunction(key);
        for (const auto& item : table[idx]) {
            if (item.key == key) {
                outValue = item.value;
                return true;
            }
        }
        return false;
    }

    bool remove(const Key& key) {
        std::size_t idx = hashFunction(key);
        for (auto it = table[idx].begin(); it != table[idx].end(); ++it) {
            if ((*it).key == key) {
                table[idx].erase(it);
                --currentSize;
                return true;
            }
        }
        return false;
    }

    bool contains(const Key& key) const {
        std::size_t idx = hashFunction(key);
        for (const auto& item : table[idx]) {
            if (item.key == key) return true;
        }
        return false;
    }

    Value& operator[](const Key& key) {
        if (maxSize == 0) {
            maxSize = 1;
            table = std::vector<LinkedList<Entry>>(maxSize);
        }
        std::size_t idx = hashFunction(key);
        for (auto& item : table[idx]) {
            if (item.key == key) {
                return item.value;
            }
        }
        table[idx].pushBack(Entry(key, Value{}));
        ++currentSize;
        if (static_cast<double>(currentSize) / static_cast<double>(maxSize) > LOAD_FACTOR_THRESHOLD) {
            rehash();
            idx = hashFunction(key);
            for (auto& item : table[idx]) {
                if (item.key == key) {
                    return item.value;
                }
            }
        }
        return table[idx].back().value;
    }

    std::size_t size() const { return currentSize; }
    bool empty() const { return currentSize == 0; }
    static constexpr double loadFactor() { return LOAD_FACTOR_THRESHOLD; }

    void reserve(std::size_t count) {
        if (count == 0) return;
        std::size_t newSize = static_cast<std::size_t>(std::ceil(static_cast<double>(count) / LOAD_FACTOR_THRESHOLD));
        if (newSize > maxSize) {
            rehashTo(newSize);
        }
    }

    void clear() noexcept {
        for (auto& bucket : table) {
            bucket.clear();
        }
        currentSize = 0;
    }
};
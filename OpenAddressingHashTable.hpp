#pragma once

#include <vector>
#include <optional>
#include <functional>
#include <cstddef>
#include <utility>
#include <stdexcept>

enum class State { EMPTY, OCCUPIED, DELETED };
enum class ProbeType { LINEAR, QUADRATIC, DOUBLE };

template <typename K, typename V>
class Entry {
public:
    K key{};
    V value{};
    State state = State::EMPTY;
};

// Open addressing hash table
template<typename Key, typename Value, typename Hash = std::hash<Key>>
class OpenAddressingHashTable {
private:
    std::size_t maxSize;
    std::size_t size_ = 0;
    std::vector<Entry<Key, Value>> table;
    ProbeType probeType;
    Hash hasher;

    std::size_t hashFunction(const Key& key) const {
        return hasher(key) % maxSize;
    }

    static std::size_t nextPrime(std::size_t n) {
        if (n <= 2) return 2;
        if (n % 2 == 0) ++n;
        for (;; n += 2) {
            bool prime = true;
            for (std::size_t d = 3; d * d <= n; d += 2) {
                if (n % d == 0) { prime = false; break; }
            }
            if (prime) return n;
        }
    }

    void insertNoRehash(const Key& key, const Value& value) {
        std::size_t base = hashFunction(key);
        std::size_t i = 0;
        std::optional<std::size_t> firstTombstone;
        std::size_t idx = base;

        while (table[idx].state != State::EMPTY) {
            if (table[idx].state == State::OCCUPIED && table[idx].key == key) {
                table[idx].value = value;
                return;
            }
            if (table[idx].state == State::DELETED && !firstTombstone)
                firstTombstone = idx;

            idx = nextIndex(base, ++i);

            if (i >= maxSize) {
                if (firstTombstone) { idx = *firstTombstone; break; }
                throw std::overflow_error("Hash table is full");
            }
        }

        std::size_t target = firstTombstone.value_or(idx);
        table[target].key = key;
        table[target].value = value;
        table[target].state = State::OCCUPIED;
        ++size_;
    }

    std::size_t nextIndex(std::size_t base, std::size_t i) const {
        switch (probeType) {
        case ProbeType::LINEAR:
            return (base + i) % maxSize;
        case ProbeType::QUADRATIC:
            return (base + (i + i * i) / 2) % maxSize;
        case ProbeType::DOUBLE: {
            std::size_t h2 = 1 + (base % (maxSize - 1));
            if (h2 == maxSize) h2 = 1;
            return (base + i * h2) % maxSize;
        }
        }
        return base;
    }

    void maybeRehash() {
        if ((size_ + 1) * 4 > maxSize * 3)
            rehash();
    }

public:
    explicit OpenAddressingHashTable(std::size_t size, ProbeType type = ProbeType::LINEAR)
        : maxSize(nextPrime(size)), table(maxSize), probeType(type) {
    }

    void insert(const Key& key, const Value& value) {
        maybeRehash();
        insertNoRehash(key, value);
    }

    bool remove(const Key& key) {
        std::size_t base = hashFunction(key);
        std::size_t i = 0;
        std::size_t idx = base;

        while (table[idx].state != State::EMPTY) {
            if (table[idx].state == State::OCCUPIED && table[idx].key == key) {
                table[idx].state = State::DELETED;
                --size_;
                return true;
            }
            idx = nextIndex(base, ++i);
            if (i >= maxSize) break;
        }
        return false;
    }

    std::optional<Value> find(const Key& key) const {
        std::size_t base = hashFunction(key);
        std::size_t probesCount = 0;
        std::size_t idx = base;

        while (table[idx].state != State::EMPTY) {
            if (table[idx].state == State::OCCUPIED && table[idx].key == key)
                return table[idx].value;

            idx = nextIndex(base, ++probesCount);
            if (probesCount > maxSize) break;
        }

        return std::nullopt;
    }

    std::size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }

    void rehash() {
        std::size_t newSize = nextPrime(maxSize * 2);
        std::vector<Entry<Key, Value>> old = std::move(table);
        table.assign(newSize, Entry<Key, Value>{});
        maxSize = newSize;
        size_ = 0;

        for (auto& item : old)
            if (item.state == State::OCCUPIED)
                insertNoRehash(item.key, item.value);
    }
};
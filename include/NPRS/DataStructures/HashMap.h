#pragma once
#include "LinkedList.h"
#include <functional>
#include <stdexcept>

namespace nprs {

// Separate-chaining hash map. Bucket array of LinkedList<Entry>, resizes when
// load factor passes 0.75. Used for router lookup and routing tables, so K is
// usually int (router id) or std::string.
template <typename K, typename V>
class HashMap {
    struct Entry { K key; V value; };

public:
    explicit HashMap(size_t buckets = 16) : bucketCount_(buckets), count_(0) {
        buckets_ = new LinkedList<Entry>[bucketCount_];
    }
    ~HashMap() { delete[] buckets_; }
    HashMap(const HashMap&) = delete;
    HashMap& operator=(const HashMap&) = delete;

    void put(const K& key, const V& value) {
        size_t idx = bucketFor(key);
        for (auto& e : buckets_[idx]) {
            if (e.key == key) { e.value = value; return; }
        }
        buckets_[idx].pushBack({key, value});
        ++count_;
        if (count_ > bucketCount_ * 3 / 4) rehash();
    }

    bool contains(const K& key) const {
        size_t idx = bucketFor(key);
        for (auto& e : buckets_[idx]) if (e.key == key) return true;
        return false;
    }

    V& get(const K& key) {
        size_t idx = bucketFor(key);
        for (auto& e : buckets_[idx]) if (e.key == key) return e.value;
        throw std::out_of_range("HashMap::get - key not found");
    }
    const V& get(const K& key) const {
        size_t idx = bucketFor(key);
        for (auto& e : buckets_[idx]) if (e.key == key) return e.value;
        throw std::out_of_range("HashMap::get - key not found");
    }

    bool remove(const K& key) {
        size_t idx = bucketFor(key);
        // LinkedList::removeIf only takes a free-function predicate (no key to
        // capture), so rebuild the bucket manually, skipping the matching entry.
        LinkedList<Entry> kept;
        bool found = false;
        for (auto& e : buckets_[idx]) {
            if (!found && e.key == key) { found = true; continue; }
            kept.pushBack(e);
        }
        if (found) { buckets_[idx] = kept; --count_; }
        return found;
    }

    void clear() {
        for (size_t i = 0; i < bucketCount_; ++i) buckets_[i].clear();
        count_ = 0;
    }

    size_t size() const { return count_; }
    bool empty() const { return count_ == 0; }

    template <typename Fn>
    void forEach(Fn fn) const {
        for (size_t i = 0; i < bucketCount_; ++i)
            for (auto& e : buckets_[i]) fn(e.key, e.value);
    }

private:
    LinkedList<Entry>* buckets_;
    size_t bucketCount_;
    size_t count_;

    size_t bucketFor(const K& key) const {
        return std::hash<K>{}(key) % bucketCount_;
    }

    void rehash() {
        size_t newCount = bucketCount_ * 2;
        LinkedList<Entry>* fresh = new LinkedList<Entry>[newCount];
        for (size_t i = 0; i < bucketCount_; ++i) {
            for (auto& e : buckets_[i]) {
                size_t idx = std::hash<K>{}(e.key) % newCount;
                fresh[idx].pushBack(e);
            }
        }
        delete[] buckets_;
        buckets_ = fresh;
        bucketCount_ = newCount;
    }
};

} // namespace nprs

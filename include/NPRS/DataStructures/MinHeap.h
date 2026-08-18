#pragma once
#include "DynamicArray.h"
#include <stdexcept>

namespace nprs {

// Binary min-heap keyed by an externally supplied priority. Dijkstra pushes
// (routerId, distance) pairs here; stale entries left behind by a relax are
// just skipped on pop rather than removed in place (cheaper than decrease-key
// with a plain array-backed heap, and the asymptotics stay the same since
// each edge relax adds at most one extra entry).
template <typename T>
struct HeapItem {
    T value;
    double priority;
};

template <typename T>
class MinHeap {
public:
    void push(const T& value, double priority) {
        items_.pushBack({value, priority});
        siftUp(items_.size() - 1);
    }

    bool empty() const { return items_.empty(); }
    size_t size() const { return items_.size(); }

    HeapItem<T> popMin() {
        if (items_.empty()) throw std::out_of_range("MinHeap::popMin on empty heap");
        HeapItem<T> top = items_[0];
        size_t last = items_.size() - 1;
        items_[0] = items_[last];
        items_.popBack();
        if (!items_.empty()) siftDown(0);
        return top;
    }

private:
    DynamicArray<HeapItem<T>> items_;

    void siftUp(size_t i) {
        while (i > 0) {
            size_t parent = (i - 1) / 2;
            if (items_[parent].priority <= items_[i].priority) break;
            swapAt(parent, i);
            i = parent;
        }
    }

    void siftDown(size_t i) {
        size_t n = items_.size();
        while (true) {
            size_t left = 2 * i + 1, right = 2 * i + 2, smallest = i;
            if (left < n && items_[left].priority < items_[smallest].priority) smallest = left;
            if (right < n && items_[right].priority < items_[smallest].priority) smallest = right;
            if (smallest == i) break;
            swapAt(i, smallest);
            i = smallest;
        }
    }

    void swapAt(size_t a, size_t b) {
        HeapItem<T> tmp = items_[a];
        items_[a] = items_[b];
        items_[b] = tmp;
    }
};

} // namespace nprs

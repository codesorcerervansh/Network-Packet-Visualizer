#pragma once
#include <stdexcept>

namespace nprs {

// Simple FIFO queue, own linked nodes rather than reusing LinkedList so pop
// from the front stays O(1) without needing a "remove first" special case.
template <typename T>
class Queue {
    struct Node {
        T value;
        Node* next;
        Node(const T& v) : value(v), next(nullptr) {}
    };

public:
    Queue() : head_(nullptr), tail_(nullptr), count_(0) {}
    ~Queue() { while (!empty()) pop(); }

    void push(const T& val) {
        Node* n = new Node(val);
        if (!head_) head_ = tail_ = n;
        else { tail_->next = n; tail_ = n; }
        ++count_;
    }

    T pop() {
        if (!head_) throw std::out_of_range("Queue::pop on empty queue");
        Node* n = head_;
        T val = n->value;
        head_ = head_->next;
        if (!head_) tail_ = nullptr;
        delete n;
        --count_;
        return val;
    }

    const T& front() const {
        if (!head_) throw std::out_of_range("Queue::front on empty queue");
        return head_->value;
    }

    bool empty() const { return count_ == 0; }
    size_t size() const { return count_; }

private:
    Node* head_;
    Node* tail_;
    size_t count_;
};

} // namespace nprs

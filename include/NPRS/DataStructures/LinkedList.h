#pragma once
#include <stdexcept>

namespace nprs {

// Singly linked list. Used for adjacency chains and HashMap bucket chaining.
template <typename T>
class LinkedList {
    struct Node {
        T value;
        Node* next;
        Node(const T& v) : value(v), next(nullptr) {}
    };

public:
    LinkedList() : head_(nullptr), tail_(nullptr), count_(0) {}
    LinkedList(const LinkedList& other) : head_(nullptr), tail_(nullptr), count_(0) {
        for (Node* n = other.head_; n; n = n->next) pushBack(n->value);
    }
    LinkedList& operator=(const LinkedList& other) {
        if (this != &other) {
            clear();
            for (Node* n = other.head_; n; n = n->next) pushBack(n->value);
        }
        return *this;
    }
    ~LinkedList() { clear(); }

    void pushBack(const T& val) {
        Node* n = new Node(val);
        if (!head_) head_ = tail_ = n;
        else { tail_->next = n; tail_ = n; }
        ++count_;
    }

    bool removeIf(bool (*pred)(const T&)) {
        Node* prev = nullptr;
        Node* cur = head_;
        while (cur) {
            if (pred(cur->value)) {
                if (prev) prev->next = cur->next; else head_ = cur->next;
                if (cur == tail_) tail_ = prev;
                delete cur;
                --count_;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }

    void clear() {
        Node* cur = head_;
        while (cur) { Node* nx = cur->next; delete cur; cur = nx; }
        head_ = tail_ = nullptr;
        count_ = 0;
    }

    size_t size() const { return count_; }
    bool empty() const { return count_ == 0; }

    // minimal forward iterator support
    class Iterator {
    public:
        Iterator(Node* n) : node_(n) {}
        T& operator*() { return node_->value; }
        Iterator& operator++() { node_ = node_->next; return *this; }
        bool operator!=(const Iterator& o) const { return node_ != o.node_; }
    private:
        Node* node_;
    };
    Iterator begin() { return Iterator(head_); }
    Iterator end() { return Iterator(nullptr); }
    Iterator begin() const { return Iterator(head_); }
    Iterator end() const { return Iterator(nullptr); }

private:
    Node* head_;
    Node* tail_;
    size_t count_;
};

} // namespace nprs

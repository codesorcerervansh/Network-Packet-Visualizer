#pragma once
#include <stdexcept>
#include <cstddef>

namespace nprs {

// Plain resizable array, stand-in for std::vector. Doubles capacity on growth.
template <typename T>
class DynamicArray {
public:
    DynamicArray() : data_(nullptr), size_(0), cap_(0) {}
    explicit DynamicArray(size_t initialCap) : size_(0), cap_(initialCap) {
        data_ = cap_ ? new T[cap_] : nullptr;
    }
    DynamicArray(const DynamicArray& other) { copyFrom(other); }
    DynamicArray& operator=(const DynamicArray& other) {
        if (this != &other) { delete[] data_; copyFrom(other); }
        return *this;
    }
    ~DynamicArray() { delete[] data_; }

    void pushBack(const T& val) {
        if (size_ == cap_) grow();
        data_[size_++] = val;
    }

    void popBack() {
        if (size_ == 0) throw std::out_of_range("DynamicArray::popBack on empty array");
        --size_;
    }

    T& operator[](size_t idx) {
        if (idx >= size_) throw std::out_of_range("DynamicArray index out of range");
        return data_[idx];
    }
    const T& operator[](size_t idx) const {
        if (idx >= size_) throw std::out_of_range("DynamicArray index out of range");
        return data_[idx];
    }

    size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }
    void clear() { size_ = 0; }

    T* begin() { return data_; }
    T* end() { return data_ + size_; }
    const T* begin() const { return data_; }
    const T* end() const { return data_ + size_; }

private:
    T* data_;
    size_t size_;
    size_t cap_;

    void grow() {
        size_t newCap = cap_ == 0 ? 4 : cap_ * 2;
        T* fresh = new T[newCap];
        for (size_t i = 0; i < size_; ++i) fresh[i] = data_[i];
        delete[] data_;
        data_ = fresh;
        cap_ = newCap;
    }

    void copyFrom(const DynamicArray& other) {
        size_ = other.size_;
        cap_ = other.cap_;
        data_ = cap_ ? new T[cap_] : nullptr;
        for (size_t i = 0; i < size_; ++i) data_[i] = other.data_[i];
    }
};

} // namespace nprs

#ifndef SJTU_VECTOR_HPP
#define SJTU_VECTOR_HPP
#include "exceptions.hpp"
#include <iostream>

namespace sjtu {
template<typename T> class vector {
    T *data_ = nullptr;
    size_t size_ = 0, capacity_ = 0;
    static T *allocate(size_t n) {
        if (n > size_t(-1) / sizeof(T)) throw runtime_error();
        return n ? static_cast<T *>(::operator new(n * sizeof(T))) : nullptr;
    }
    static void destroy(T *p, size_t n) { while (n) p[--n].~T(); }
    size_t growth() const {
        if (capacity_ > size_t(-1) / sizeof(T) / 2) throw runtime_error();
        return capacity_ ? capacity_ * 2 : 1;
    }
public:
    class const_iterator;
    class iterator {
        friend class vector;
        friend class const_iterator;
        vector *owner_ = nullptr;
        std::ptrdiff_t index_ = 0;
        iterator(vector *owner, std::ptrdiff_t index) : owner_(owner), index_(index) {}
    public:
        using difference_type = std::ptrdiff_t;
        using value_type = T;
        using pointer = T *;
        using reference = T &;
        using iterator_category = std::output_iterator_tag;
        iterator() = default;
        iterator operator+(const int &n) const { iterator r = *this; r += n; return r; }
        iterator operator-(const int &n) const { iterator r = *this; r -= n; return r; }
        int operator-(const iterator &rhs) const {
            if (owner_ != rhs.owner_) throw invalid_iterator();
            return static_cast<int>(index_ - rhs.index_);
        }
        iterator &operator+=(const int &n) { index_ += n; return *this; }
        iterator &operator-=(const int &n) { index_ -= n; return *this; }
        iterator operator++(int) { iterator r = *this; ++*this; return r; }
        iterator &operator++() { ++index_; return *this; }
        iterator operator--(int) { iterator r = *this; --*this; return r; }
        iterator &operator--() { --index_; return *this; }
        T &operator*() const {
            if (!owner_ || index_ < 0 || size_t(index_) >= owner_->size_) throw invalid_iterator();
            return owner_->data_[index_];
        }
        T *operator->() const { return &operator*(); }
        bool operator==(const iterator &rhs) const { return owner_ == rhs.owner_ && index_ == rhs.index_; }
        bool operator==(const const_iterator &rhs) const { return owner_ == rhs.owner_ && index_ == rhs.index_; }
        bool operator!=(const iterator &rhs) const { return !(*this == rhs); }
        bool operator!=(const const_iterator &rhs) const { return !(*this == rhs); }
    };
    class const_iterator {
        friend class vector;
        friend class iterator;
        const vector *owner_ = nullptr;
        std::ptrdiff_t index_ = 0;
        const_iterator(const vector *owner, std::ptrdiff_t index) : owner_(owner), index_(index) {}
    public:
        using difference_type = std::ptrdiff_t;
        using value_type = T;
        using pointer = const T *;
        using reference = const T &;
        using iterator_category = std::output_iterator_tag;
        const_iterator() = default;
        const_iterator(const iterator &rhs) : owner_(rhs.owner_), index_(rhs.index_) {}
        const_iterator operator+(const int &n) const { const_iterator r = *this; r += n; return r; }
        const_iterator operator-(const int &n) const { const_iterator r = *this; r -= n; return r; }
        int operator-(const const_iterator &rhs) const {
            if (owner_ != rhs.owner_) throw invalid_iterator();
            return static_cast<int>(index_ - rhs.index_);
        }
        const_iterator &operator+=(const int &n) { index_ += n; return *this; }
        const_iterator &operator-=(const int &n) { index_ -= n; return *this; }
        const_iterator operator++(int) { const_iterator r = *this; ++*this; return r; }
        const_iterator &operator++() { ++index_; return *this; }
        const_iterator operator--(int) { const_iterator r = *this; --*this; return r; }
        const_iterator &operator--() { --index_; return *this; }
        const T &operator*() const {
            if (!owner_ || index_ < 0 || size_t(index_) >= owner_->size_) throw invalid_iterator();
            return owner_->data_[index_];
        }
        const T *operator->() const { return &operator*(); }
        bool operator==(const iterator &rhs) const { return owner_ == rhs.owner_ && index_ == rhs.index_; }
        bool operator==(const const_iterator &rhs) const { return owner_ == rhs.owner_ && index_ == rhs.index_; }
        bool operator!=(const iterator &rhs) const { return !(*this == rhs); }
        bool operator!=(const const_iterator &rhs) const { return !(*this == rhs); }
    };
    vector() = default;
    vector(const vector &other) : data_(allocate(other.size_)), capacity_(other.size_) {
        try {
            for (; size_ < other.size_; ++size_)
                ::new (static_cast<void *>(data_ + size_)) T(other.data_[size_]);
        } catch (...) {
            destroy(data_, size_); ::operator delete(data_); throw;
        }
    }
    ~vector() { destroy(data_, size_); ::operator delete(data_); }
    vector &operator=(const vector &other) {
        if (this == &other) return *this;
        vector copy(other);
        T *p = data_; data_ = copy.data_; copy.data_ = p;
        size_t n = size_; size_ = copy.size_; copy.size_ = n;
        n = capacity_; capacity_ = copy.capacity_; copy.capacity_ = n;
        return *this;
    }
    T &at(const size_t &pos) {
        if (pos >= size_) throw index_out_of_bound();
        return data_[pos];
    }
    const T &at(const size_t &pos) const {
        if (pos >= size_) throw index_out_of_bound();
        return data_[pos];
    }
    T &operator[](const size_t &pos) { return at(pos); }
    const T &operator[](const size_t &pos) const { return at(pos); }
    const T &front() const {
        if (empty()) throw container_is_empty();
        return data_[0];
    }
    const T &back() const {
        if (empty()) throw container_is_empty();
        return data_[size_ - 1];
    }
    iterator begin() { return iterator(this, 0); }
    const_iterator begin() const { return cbegin(); }
    const_iterator cbegin() const { return const_iterator(this, 0); }
    iterator end() { return iterator(this, size_); }
    const_iterator end() const { return cend(); }
    const_iterator cend() const { return const_iterator(this, size_); }
    bool empty() const { return size_ == 0; }
    size_t size() const { return size_; }
    void clear() { destroy(data_, size_); size_ = 0; }
    iterator insert(iterator pos, const T &value) {
        if (pos.owner_ != this || pos.index_ < 0 || size_t(pos.index_) > size_) throw invalid_iterator();
        return insert(size_t(pos.index_), value);
    }
    iterator insert(const size_t &ind, const T &value) {
        if (ind > size_) throw index_out_of_bound();
        if (ind == size_) { push_back(value); return iterator(this, ind); }
        // Save first because value may refer to an element shifted below.
        T saved(value);
        if (size_ == capacity_) {
            size_t capacity = growth(), built = 0;
            T *fresh = allocate(capacity);
            try {
                for (; built < ind; ++built)
                    ::new (static_cast<void *>(fresh + built)) T(data_[built]);
                ::new (static_cast<void *>(fresh + built)) T(saved);
                ++built;
                for (; built <= size_; ++built)
                    ::new (static_cast<void *>(fresh + built)) T(data_[built - 1]);
            } catch (...) {
                destroy(fresh, built); ::operator delete(fresh); throw;
            }
            destroy(data_, size_); ::operator delete(data_);
            data_ = fresh; capacity_ = capacity; ++size_;
        } else {
            ::new (static_cast<void *>(data_ + size_)) T(data_[size_ - 1]);
            try {
                for (size_t i = size_ - 1; i > ind; --i) data_[i] = data_[i - 1];
                data_[ind] = saved;
            } catch (...) { data_[size_].~T(); throw; }
            ++size_;
        }
        return iterator(this, ind);
    }
    iterator erase(iterator pos) {
        if (pos.owner_ != this || pos.index_ < 0 || size_t(pos.index_) >= size_) throw invalid_iterator();
        return erase(size_t(pos.index_));
    }
    iterator erase(const size_t &ind) {
        if (ind >= size_) throw index_out_of_bound();
        for (size_t i = ind; i + 1 < size_; ++i) data_[i] = data_[i + 1];
        data_[--size_].~T();
        return iterator(this, ind);
    }
    void push_back(const T &value) {
        if (size_ < capacity_) {
            ::new (static_cast<void *>(data_ + size_)) T(value);
            ++size_; return;
        }
        size_t capacity = growth(), built = 0;
        T *fresh = allocate(capacity);
        try {
            // Keep the old allocation alive until an aliased value is copied.
            for (; built < size_; ++built)
                ::new (static_cast<void *>(fresh + built)) T(data_[built]);
            ::new (static_cast<void *>(fresh + built)) T(value);
            ++built;
        } catch (...) {
            destroy(fresh, built); ::operator delete(fresh); throw;
        }
        destroy(data_, size_); ::operator delete(data_);
        data_ = fresh; capacity_ = capacity; ++size_;
    }
    void pop_back() {
        if (empty()) throw container_is_empty();
        data_[--size_].~T();
    }
};
}
#endif

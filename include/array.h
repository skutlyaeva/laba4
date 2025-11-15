#ifndef ARRAY_H
#define ARRAY_H

#include <iostream>
#include <memory>
#include <stdexcept>
#include <concepts>

template <typename T>
class Array {
private:
    std::shared_ptr<T[]> data_;
    size_t size_;
    size_t capacity_;

    void resize(size_t new_capacity) {
        auto new_data = std::shared_ptr<T[]>(new T[new_capacity]);
        
        for (size_t i = 0; i < size_; ++i) {
            new_data[i] = std::move(data_[i]);
        }

        data_ = std::move(new_data);
        capacity_ = new_capacity;
    }

public:
    Array() : size_(0), capacity_(2) {
        data_ = std::shared_ptr<T[]>(new T[capacity_]);
    }
    
    Array(size_t initial_capacity) : size_(0), capacity_(initial_capacity) {
        data_ = std::shared_ptr<T[]>(new T[capacity_]);
    }

    Array(const Array& other) : size_(other.size_), capacity_(other.capacity_) {
        data_ = std::shared_ptr<T[]>(new T[capacity_]);
        for (size_t i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
    }

    Array& operator=(const Array& other) {
        if (this != &other) {
            auto new_data = std::shared_ptr<T[]>(new T[other.capacity_]);
            for (size_t i = 0; i < other.size_; ++i) {
                new_data[i] = other.data_[i];
            }
            data_ = std::move(new_data);
            size_ = other.size_;
            capacity_ = other.capacity_;
        }
        return *this;
    }

    Array(Array&& other) noexcept 
        : data_(std::move(other.data_)), size_(other.size_), capacity_(other.capacity_) {
        other.size_ = 0;
        other.capacity_ = 0;
    }

    Array& operator=(Array&& other) noexcept {
        if (this != &other) {
            data_ = std::move(other.data_);
            size_ = other.size_;
            capacity_ = other.capacity_;
            other.size_ = 0;
            other.capacity_ = 0;
        }
        return *this;
    }

    ~Array() = default;

    void add(const T& element) {
        if (size_ >= capacity_) {
            resize(capacity_ * 2);
        }
        data_[size_++] = element;
    }

    void add(T&& element) {
        if (size_ >= capacity_) {
            resize(capacity_ * 2);
        }
        data_[size_++] = std::move(element);
    }

    void remove(size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Index out of range");
        }

        for (size_t i = index; i < size_ - 1; ++i) {
            data_[i] = std::move(data_[i + 1]);
        }
        
        --size_;
    }
  
    T& operator[](size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Index out of range");
        }
        return data_[index];
    }

    const T& operator[](size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("Index out of range");
        }
        return data_[index];
    }

    const T* get(size_t index) const {
        return (index < size_) ? &data_[index] : nullptr;
    }
    size_t getSize() const {
        return size_;
    }
};

#endif
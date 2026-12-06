#include "vector_impl.h"

#include <algorithm>
#include <stdexcept>

Vector::Vector(size_t size) : size_(size), capacity_(size) {
    if (size_ > 0) {
        data_ = new int[size_]();
    }
}

Vector::Vector(std::initializer_list<int> list) : size_(list.size()), capacity_(list.size()) {
    if (size_ > 0) {
        data_ = new int[size_];
        std::copy(list.begin(), list.end(), data_);
    }
}

Vector::Vector(const Vector& other) : size_(other.size_), capacity_(other.capacity_) {
    if (capacity_ > 0) {
        data_ = new int[capacity_];
        std::copy(other.data_, other.data_ + size_, data_);
    }
}

Vector& Vector::operator=(Vector other) {
    Swap(other);
    return *this;
}

Vector::~Vector() {
    delete[] data_;
}

void Vector::Swap(Vector& other) {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

int& Vector::operator[](size_t index) {
    return data_[index];
}

const int& Vector::operator[](size_t index) const {
    return data_[index];
}

int& Vector::At(size_t index) {
    if (index >= size_) {
        throw std::out_of_range("Index out of range");
    }
    return data_[index];
}

const int& Vector::At(size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Index out of range");
    }
    return data_[index];
}

size_t Vector::Size() const {
    return size_;
}

size_t Vector::Capacity() const {
    return capacity_;
}

void Vector::Reserve(size_t new_capacity) {
    if (new_capacity <= capacity_) {
        return;
    }
    int* new_data = new int[new_capacity];
    if (data_ != nullptr) {
        std::copy(data_, data_ + size_, new_data);
        delete[] data_;
    }
    data_ = new_data;
    capacity_ = new_capacity;
}

void Vector::PushBack(int value) {
    if (size_ == capacity_) {
        Reserve(capacity_ == 0 ? 1 : capacity_ * 2);
    }
    data_[size_++] = value;
}

void Vector::PopBack() {
    if (size_ > 0) {
        --size_;
    }
}

void Vector::Clear() {
    size_ = 0;
}

std::ostream& operator<<(std::ostream& out, const Vector& vec) {
    out << '[';
    for (size_t i = 0; i < vec.Size(); ++i) {
        if (i > 0) {
            out << ", ";
        }
        out << vec[i];
    }
    out << ']';
    return out;
}

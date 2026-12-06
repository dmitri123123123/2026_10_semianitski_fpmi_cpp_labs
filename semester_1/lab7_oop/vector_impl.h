#pragma once

#include <cstddef>
#include <initializer_list>
#include <ostream>

class Vector {
public:
    Vector() = default;
    explicit Vector(size_t size);
    Vector(std::initializer_list<int> list);
    Vector(const Vector& other);
    Vector& operator=(Vector other);
    ~Vector();

    void Swap(Vector& other);

    int& operator[](size_t index);
    const int& operator[](size_t index) const;

    int& At(size_t index);
    const int& At(size_t index) const;

    size_t Size() const;
    size_t Capacity() const;

    void PushBack(int value);
    void PopBack();
    void Clear();
    void Reserve(size_t new_capacity);

private:
    int* data_ = nullptr;
    size_t size_ = 0;
    size_t capacity_ = 0;
};

std::ostream& operator<<(std::ostream& out, const Vector& vec);

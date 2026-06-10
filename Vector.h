#ifndef VECTOR_H
#define VECTOR_H

#include <cstddef>

template <typename T>
class Vector {
private:
    T* data;
    size_t capacity;
    size_t length;

    void resize() {
        size_t newCapacity = capacity == 0 ? 1 : capacity * 2;
        T* newData = static_cast<T*>(::operator new(newCapacity * sizeof(T)));
        
        // Use placement new and copy assignment instead of default construction
        for (size_t i = 0; i < length; i++) {
            new (newData + i) T(data[i]);
        }
        
        // Destroy old objects
        for (size_t i = 0; i < length; i++) {
            data[i].~T();
        }
        
        ::operator delete(data);
        data = newData;
        capacity = newCapacity;
    }

public:
    
    Vector() : data(nullptr), capacity(0), length(0) {}

    
    ~Vector() {
        for (size_t i = 0; i < length; i++) {
            data[i].~T();
        }
        ::operator delete(data);
    }

    Vector(const Vector& other) : capacity(other.capacity), length(other.length) {
        if (capacity > 0) {
            data = static_cast<T*>(::operator new(capacity * sizeof(T)));
            for (size_t i = 0; i < length; i++) {
                new (data + i) T(other.data[i]);
            }
        } else {
            data = nullptr;
        }
    }


    Vector& operator=(const Vector& other) {
        if (this != &other) {
            // Destroy old objects
            for (size_t i = 0; i < length; i++) {
                data[i].~T();
            }
            ::operator delete(data);
            
            capacity = other.capacity;
            length = other.length;
            if (capacity > 0) {
                data = static_cast<T*>(::operator new(capacity * sizeof(T)));
                for (size_t i = 0; i < length; i++) {
                    new (data + i) T(other.data[i]);
                }
            } else {
                data = nullptr;
            }
        }
        return *this;
    }

    // Add element to the end
    void push_back(const T& value) {
        if (length >= capacity) {
            resize();
        }
        new (data + length) T(value);
        length++;
    }

    // Remove last element
    void pop_back() {
        if (length > 0) {
            length--;
            data[length].~T();
        }
    }

    // Access element at index
    T& operator[](size_t index) {
        return data[index];
    }

    const T& operator[](size_t index) const {
        return data[index];
    }

    // Get size
    size_t size() const {
        return length;
    }

    // Check if empty
    bool empty() const {
        return length == 0;
    }

    // Clear all elements
    void clear() {
        for (size_t i = 0; i < length; i++) {
            data[i].~T();
        }
        length = 0;
    }

    // Iterator support for range-based for loops
    T* begin() {
        return data;
    }

    const T* begin() const {
        return data;
    }

    T* end() {
        return data + length;
    }

    const T* end() const {
        return data + length;
    }

    // Reserve capacity
    void reserve(size_t newCapacity) {
        if (newCapacity > capacity) {
            T* newData = static_cast<T*>(::operator new(newCapacity * sizeof(T)));
            for (size_t i = 0; i < length; i++) {
                new (newData + i) T(data[i]);
            }
            // Destroy old objects
            for (size_t i = 0; i < length; i++) {
                data[i].~T();
            }
            ::operator delete(data);
            data = newData;
            capacity = newCapacity;
        }
    }
};

#endif // VECTOR_H

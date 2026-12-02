#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <cstddef>
#include <initializer_list>
#include <algorithm>

template <typename T>
class DynamicArray {
private:
    T* data;
    std::size_t size;
    std::size_t capacity;

    static T* allocate(std::size_t n);
    static void uninitialized(T* newDt, const T* dt, std::size_t n);
    static T* new_data(std::size_t cap, const T* dt, std::size_t n);
    static void deallocate(T* p);
    static void destroy_n(T* p, std::size_t n);
public:
    DynamicArray();
    explicit DynamicArray(std::size_t n);
    DynamicArray(std::initializer_list<T> init);
    DynamicArray(const DynamicArray& other);
    DynamicArray(DynamicArray&& other) noexcept;

    void swap(DynamicArray& other) noexcept;
    DynamicArray& operator=(DynamicArray other);
    ~DynamicArray();
    
    const T* begin() const;
    const T* cbegin() const;
    T* begin();
    T* end();
    const T* end() const;
    const T* cend() const;

    T& operator[](std::size_t n);
    const T& operator[](std::size_t n) const;
    T& front();
    const T& front() const;
    T& back();
    const T& back() const;
    T& at(std::size_t n);
    const T& at(std::size_t n) const;
    bool empty() const;

    std::size_t getsize() const;
    std::size_t getcapacity() const;

    void push_back(const T& elem);
    void pop_back();
    void clear();
    void reserve(std::size_t newCap);
    template <typename... Args>
    T& emplace_back(Args&&... args);
    void resize(std::size_t n);
    void resize(std::size_t n, const T& value);    
    void shrink_to_fit();

    friend bool operator==(const DynamicArray& a, const DynamicArray& b) {
        if (a.size != b.size) return false;
        return std::equal(a.data, a.data + a.size, b.data);}
    friend bool operator!=(const DynamicArray& a, const DynamicArray& b) {return !(a == b);}
    friend bool operator<(const DynamicArray& a, const DynamicArray& b) {
        return std::lexicographical_compare(a.data, a.data + a.size, b.data, b.data + b.size);}
    friend bool operator>(const DynamicArray& a, const DynamicArray& b)  {return b < a;}
    friend bool operator<=(const DynamicArray& a, const DynamicArray& b) {return !(b < a);}
    friend bool operator>=(const DynamicArray& a, const DynamicArray& b) {return !(a < b);}

};  

#include "DynamicArray.tpp"

#endif
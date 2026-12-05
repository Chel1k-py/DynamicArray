#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <cstddef>
#include <initializer_list>
#include <algorithm>
#include <memory>

template <typename T>
struct Alloc {
    T* allocate(std::size_t n) {
        return static_cast<T*>(::operator new(n * sizeof(T)));
    }
    void deallocate(T* p, size_t n) {
        ::operator delete(p, sizeof(T) * n);
    }
};

template <typename T, typename Alloc = std::allocator<T>>
class DynamicArray {
private:
    [[no_unique_address]] Alloc alloc;
    T* data;
    std::size_t size;
    std::size_t capacity;

    T* allocate(std::size_t n);
    void deallocate(T* p, std::size_t cap);
    void extension(std::size_t min = 0);
    template <typename... Args>
    T* insert_(std::size_t idx, Args&&... args);
    static void uninitialized(T* newDt, const T* dt, std::size_t n);
    T* new_data(std::size_t cap, const T* dt, std::size_t n);
    static void destroy_n(T* p, std::size_t n);
public:
    DynamicArray();
    explicit DynamicArray(std::size_t n);
    DynamicArray(std::initializer_list<T> init);
    DynamicArray(const DynamicArray& other);
    DynamicArray(DynamicArray&& other) noexcept;
    DynamicArray(const Alloc& alloc);
    explicit DynamicArray(std::size_t n, const Alloc& alloc);
    DynamicArray(std::initializer_list<T> init, const Alloc& alloc);
    DynamicArray(const DynamicArray& other, const Alloc& alloc);
    DynamicArray(DynamicArray&& other, const Alloc& alloc);

    void swap(DynamicArray& other) noexcept;
    DynamicArray& operator=(DynamicArray other);
    ~DynamicArray();
    
    const T* begin() const;
    const T* cbegin() const;
    T* begin();
    T* end();
    const T* end() const;
    const T* cend() const;
    T* insert(const T* pos, const T& value);
    T* insert(const T* pos, T&& value);
    template <typename InputIt>
    T* insert(const T* pos, InputIt posl, InputIt posr);
    T* insert(const T* pos, std::size_t vat, const T& value);
    T* erase(const T* pos);
    T* erase(const T* posl, const T* posr);
    

    T& operator[](std::size_t n);
    const T& operator[](std::size_t n) const;
    T& front();
    const T& front() const;
    T& back();
    const T& back() const;
    T& at(std::size_t n);
    const T& at(std::size_t n) const;
    template <typename... Args>
    T& emplace_back(Args&&... args);

    std::size_t getsize() const;
    std::size_t getcapacity() const;

    void push_back(const T& elem);
    void pop_back();
    void clear();
    void reserve(std::size_t newCap);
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

    bool empty() const;
};  

#include "DynamicArray.tpp"

#endif
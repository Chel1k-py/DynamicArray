#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <cstddef>
#include <initializer_list>
#include <algorithm>
#include <memory>
#include <type_traits>
#include <optional>

template <typename T>
struct Alloc {
    T* allocate(std::size_t n) {
        return static_cast<T*>(::operator new(n * sizeof(T)));
    }
    void deallocate(T* p, size_t n) {
        ::operator delete(p, sizeof(T) * n);
    }
};

template <std::size_t N, typename T>
struct SBOBufer{
    alignas(T) unsigned char buf[N * sizeof(T)];
    T* ptr() noexcept {return reinterpret_cast<T*>(buf);}
    const T* ptr() const noexcept {return reinterpret_cast<const T*>(buf);}
    static constexpr std::size_t capacity_ = N;
};

template <typename T>  
struct SBOBufer<0, T>{
    T* ptr() noexcept {return nullptr;}
    const T* ptr() const noexcept {return nullptr;}
    static constexpr std::size_t capacity_ = 0;
};
    

template <typename T, typename Alloc = std::allocator<T>, std::size_t SBOSize = 0>
class DynamicArray {
private:
    [[no_unique_address]] Alloc alloc_;
    [[no_unique_address]] SBOBufer<SBOSize, T> sbo_;
    T* data_;
    std::size_t size_;
    std::size_t capacity_;
    T* sboptr() noexcept {return sbo_.ptr();}
    const T* sboptr() const noexcept {return sbo_.ptr();}

    bool be_ptr(const T* p) const noexcept {
        if constexpr (SBOSize == 0) return false;
        return (p == sboptr());
    }

    T* allocate(std::size_t n);
    void deallocate(T* p, std::size_t cap);
    void extension(std::size_t min = 0);
    template <typename... Args>
    T* insert_(std::size_t idx, Args&&... args);
    static void uninitialized(T* newDt, const T* dt, std::size_t n);
    T* new_data(std::size_t cap, const T* dt, std::size_t n);
    static void destroy_n(T* p, std::size_t n);
    std::size_t initialize(std::size_t);
public:
    DynamicArray();
    explicit DynamicArray(std::size_t n);
    DynamicArray(std::initializer_list<T> init);
    DynamicArray(const DynamicArray& other);
    DynamicArray(DynamicArray&& other);

    DynamicArray(const Alloc& alloc_);    
    explicit DynamicArray(std::size_t n, const Alloc& alloc_);
    DynamicArray(std::initializer_list<T> init, const Alloc& alloc_);
    DynamicArray(const DynamicArray& other, const Alloc& alloc_);
    DynamicArray(DynamicArray&& other, const Alloc& alloc_);

    void swap(DynamicArray& other);
    DynamicArray& operator=(const DynamicArray& other);
    DynamicArray& operator=(DynamicArray&& other);
    ~DynamicArray();
    DynamicArray slice(
        std::optional<std::ptrdiff_t> begin = std::nullopt,
        std::optional<std::ptrdiff_t> end = std::nullopt,
        std::ptrdiff_t step = 1) const;
    
    T pop(std::size_t idx);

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
    std::size_t index_of(const T& value) const;
    std::size_t count(const T& value) const;
    std::size_t remove_all(const T& value);

    void push_back(const T& elem);
    void pop_back();
    void clear();
    void reserve(std::size_t newCap);
    void resize(std::size_t n);
    void resize(std::size_t n, const T& value);    
    void shrink_to_fit();
    void reverse();
    void sort();

    friend bool operator==(const DynamicArray& a, const DynamicArray& b) {
        if (a.size_ != b.size_) return false;
        return std::equal(a.data_, a.data_ + a.size_, b.data_);}
    friend bool operator!=(const DynamicArray& a, const DynamicArray& b) {return !(a == b);}
    friend bool operator<(const DynamicArray& a, const DynamicArray& b) {
        return std::lexicographical_compare(a.data_, a.data_ + a.size_, b.data_, b.data_ + b.size_);}
    friend bool operator>(const DynamicArray& a, const DynamicArray& b)  {return b < a;}
    friend bool operator<=(const DynamicArray& a, const DynamicArray& b) {return !(b < a);}
    friend bool operator>=(const DynamicArray& a, const DynamicArray& b) {return !(a < b);}

    bool empty() const;
    bool contains(const T& value) const;
    bool remove(const T& value);

};  

template <typename T, std::size_t SBOSize = 0>
using RecDynamicArray = DynamicArray<T, std::allocator<T>, SBOSize>;

#include "DynamicArray.tpp"

#endif
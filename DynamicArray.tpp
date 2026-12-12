#ifndef DYNAMIC_ARRAY_TPP
#define DYNAMIC_ARRAY_TPP

#include <cstddef>
#include <iostream>
#include <initializer_list>
#include <stdexcept>
#include <new>
#include <utility>
#include <memory>

template <typename T, typename Alloc, std::size_t SBOSize>
std::size_t DynamicArray<T, Alloc, SBOSize>::initialize(std::size_t n) {return n <= SBOSize ? SBOSize : n; }

template <typename T, typename Alloc, std::size_t SBOSize>
T* DynamicArray<T, Alloc, SBOSize>::allocate(std::size_t n) {
    if (n <= SBOSize) return sboptr();
    return std::allocator_traits<Alloc>::allocate(alloc_, n);
}

template <typename T, typename Alloc, std::size_t SBOSize>
void DynamicArray<T, Alloc, SBOSize>::deallocate(T* p, std::size_t cap) {
    if (be_ptr(p)) return;
    return std::allocator_traits<Alloc>::deallocate(alloc_, p, cap);
}

template <typename T, typename Alloc, std::size_t SBOSize>
void DynamicArray<T, Alloc, SBOSize>::extension(std::size_t min) {
        std::size_t newCap = capacity_ + capacity_ / 2 + 1;
        if (newCap < min) newCap = min;

        if (be_ptr(data_) && newCap <= SBOSize){
            capacity_ = newCap;
            return;
        }

        T* newData = allocate(newCap);
        std::size_t i = 0;
        try {
            for (; i < size_; ++i) 
                new (&newData[i]) T(std::move_if_noexcept(data_[i]));
        } catch(...) {
            destroy_n(newData, i);
            deallocate(newData, newCap);
            throw;
        }
        destroy_n(data_, size_);
        deallocate(data_, capacity_);
        data_ = newData;
        capacity_ = newCap;
}

template <typename T, typename Alloc, std::size_t SBOSize>
void DynamicArray<T, Alloc, SBOSize>::uninitialized(T* newDt, const T* dt, std::size_t n) {
        std::size_t i = 0;
        try {
            for (; i < n; ++i) new (&newDt[i]) T(dt[i]);
        } catch (...) {
            destroy_n(newDt, i);
            throw;
        }
    }

template <typename T, typename Alloc, std::size_t SBOSize>
T* DynamicArray<T, Alloc, SBOSize>::new_data(std::size_t cap, const T* dt, std::size_t n) {
        T* newDt = allocate(cap);
        try {
            uninitialized(newDt, dt, n);
            return newDt;
        } catch (...) {
            deallocate(newDt, cap);
            throw;
        }
    }


template <typename T, typename Alloc, std::size_t SBOSize>
void DynamicArray<T, Alloc, SBOSize>::destroy_n(T* p, std::size_t n) {
        for (std::size_t i = 0; i < n; ++i) p[i].~T();
    }

template <typename T, typename Alloc, std::size_t SBOSize>
DynamicArray<T, Alloc, SBOSize>::DynamicArray() : 
    alloc_(Alloc{}), sbo_(), data_(sboptr()), size_(0), capacity_(SBOSize) {}

template <typename T, typename Alloc, std::size_t SBOSize>
DynamicArray<T, Alloc, SBOSize>::DynamicArray(const Alloc& al) : 
    alloc_(al), sbo_(), data_(sboptr()), size_(0), capacity_(SBOSize) {}

template <typename T, typename Alloc, std::size_t SBOSize>
DynamicArray<T, Alloc, SBOSize>::DynamicArray(std::size_t n): 
    alloc_(Alloc{}), sbo_(), data_(allocate(n)), size_(n), capacity_(initialize(n))
    {
    std::size_t i = 0;
    try{
        for (; i < n; ++i) new (&data_[i]) T();
    } 
    catch(...){
        destroy_n(data_, i); 
        deallocate(data_, capacity_); 
        throw;
        }
    }

template <typename T, typename Alloc, std::size_t SBOSize>
DynamicArray<T, Alloc, SBOSize>::DynamicArray(std::size_t n, const Alloc& alloc_): 
    alloc_(alloc_), sbo_(), data_(allocate(n)), size_(n), capacity_(initialize(n))
    {
    std::size_t i = 0;
    try{
        for (; i < n; ++i) new (&data_[i]) T();
    } 
    catch(...){
        destroy_n(data_, i); 
        deallocate(data_, capacity_); 
        throw;
        }
    }

template <typename T, typename Alloc, std::size_t SBOSize>
DynamicArray<T, Alloc, SBOSize>::DynamicArray(std::initializer_list<T> init): 
    alloc_(Alloc{}), sbo_(), data_(allocate(init.size())), size_(init.size()), 
    capacity_(initialize(init.size()))
    {
    std::size_t i = 0;
    try{
        for (const T& it : init) new (&data_[i++]) T(it);
    }
    catch(...){
        destroy_n(data_, i); 
        deallocate(data_, capacity_); 
        throw;
        }
    }

template <typename T, typename Alloc, std::size_t SBOSize>
DynamicArray<T, Alloc, SBOSize>::DynamicArray(std::initializer_list<T> init, const Alloc& alloc_): 
    alloc_(alloc_), sbo_(), data_(allocate(init.size())), size_(init.size()), 
    capacity_(initialize(init.size()))
    {
    std::size_t i = 0;
    try{
        for (const T& it : init) new (&data_[i++]) T(it);
    }
    catch(...){
        destroy_n(data_, i); 
        deallocate(data_, capacity_); 
        throw;
        }
    }

template <typename T, typename Alloc, std::size_t SBOSize>
DynamicArray<T, Alloc, SBOSize>::DynamicArray(const DynamicArray& other): 
    alloc_(std::allocator_traits<Alloc>::select_on_container_copy_construction(other.alloc_)),
    sbo_(), data_(allocate(other.size_)), size_(other.size_), capacity_(initialize(other.size_))
    {
        std::size_t i = 0;
        try{
            for (; i < other.size_; ++i){
                new (&data_[i]) T(other.data_[i]);
            }
        } catch (...) {
            destroy_n(data_, i);
            deallocate(data_, capacity_);
            throw;
        }
    }

template <typename T, typename Alloc, std::size_t SBOSize>
DynamicArray<T, Alloc, SBOSize>::DynamicArray(const DynamicArray& other, const Alloc& a)
    : alloc_(a), sbo_(), data_(allocate(other.size_)), size_(other.size_), 
    capacity_(initialize(other.size_))
    {
        std::size_t i = 0;
        try {
            for (; i < other.size_; ++i)
                new (&data_[i]) T(other.data_[i]);
        } catch (...) {
            destroy_n(data_, i);
            deallocate(data_, capacity_);
            throw;
        }
    }

template <typename T, typename Alloc, std::size_t SBOSize>
DynamicArray<T, Alloc, SBOSize>::DynamicArray(DynamicArray&& other): 
    alloc_(std::move(other.alloc_)), sbo_(), data_(sboptr()), size_(0), capacity_(SBOSize)
    {
        if (other.be_ptr(other.data_)){
            std::size_t i = 0;
            try {
                for (; i < other.size_; ++i){
                    new (&data_[i]) T(std::move_if_noexcept(other.data_[i]));
                }
            } catch (...) {
                destroy_n(data_, i);
                throw;
            }
        } else {
            data_ = other.data_;
            capacity_ = other.capacity_;
        }
        size_ = other.size_;
        destroy_n(other.data_, other.size_);  
        other.data_ = other.sboptr();
        other.size_ = 0;
        other.capacity_ = SBOSize;            
    }

template <typename T, typename Alloc, std::size_t SBOSize>
DynamicArray<T, Alloc, SBOSize>::DynamicArray(DynamicArray&& other, const Alloc& a) : 
    alloc_(a), sbo_(), data_(sboptr()), size_(0), capacity_(SBOSize)
    {
        if (other.be_ptr(other.data_)) {
            std::size_t i = 0;
            try {
                for (; i < other.size_; ++i){
                    new (&data_[i]) T(std::move(other.data_[i]));
                }
            } catch (...) {
                destroy_n(data_, i);
                throw;
            }
            destroy_n(other.data_, other.size_);
            size_ = other.size_;
        } else {
            if (a == other.alloc_) {
                data_ = other.data_;
                size_ = other.size_;
                capacity_ = other.capacity_;
            } else {
                data_ = allocate(other.size_);
                capacity_ = other.size_;
                std::size_t i = 0;
                try {
                    for (; i < other.size_; ++i) {
                        new (&data_[i]) T(std::move(other.data_[i]));
                    }
                } catch(...) {
                    destroy_n(data_, i);
                    deallocate(data_, other.size_);
                    throw;
                }
                size_ = other.size_;
                destroy_n(other.data_, other.size_);
            }
        }
        other.data_ = other.sboptr();
        other.size_ = 0;
        other.capacity_ = SBOSize;
    }

template <typename T, typename Alloc, std::size_t SBOSize>
void DynamicArray<T, Alloc, SBOSize>::swap(DynamicArray& other) {
        if (this == &other) return;

        if (!be_ptr(data_) && !other.be_ptr(other.data_)) {
            constexpr bool e = std::allocator_traits<Alloc>::propagate_on_container_swap::value;
            constexpr bool s = std::allocator_traits<Alloc>::is_always_equal::value;
            if (s || e || (alloc_ == other.alloc_)) {
                std::swap(data_, other.data_);
                std::swap(size_, other.size_);
                std::swap(capacity_, other.capacity_);
                if constexpr (e) {
                   std::swap(alloc_, other.alloc_);
                } 
            return;
            }
        }
        else if (be_ptr(data_) && other.be_ptr(other.data_)) {
            std::size_t common = std::min(size_, other.size_);
            for (std::size_t i = 0; i < common; ++i) {
                using std::swap;
                swap(data_[i], other.data_[i]);
            }
            if (size_ < other.size_) {
                for (std::size_t i = size_; i < other.size_; ++i) {
                    new (&data_[i]) T(std::move_if_noexcept(other.data_[i]));
                    other.data_[i].~T();
                }
            } else if (size_ > other.size_) {
                for (std::size_t i = other.size_; i < size_; ++i) {
                    new (&other.data_[i]) T(std::move_if_noexcept(data_[i]));
                    data_[i].~T();
                }
            }
            std::swap(size_, other.size_);
            std::swap(capacity_, other.capacity_);
            return;
        }
        DynamicArray tmp(std::move(*this));
        *this = std::move(other);
        other = std::move(tmp);
    }

template <typename T, typename Alloc, std::size_t SBOSize>
DynamicArray<T, Alloc, SBOSize>& DynamicArray<T, Alloc, SBOSize>::operator=(const DynamicArray& other) {
    if (this == &other) return *this;

    if constexpr (std::allocator_traits<Alloc>::propagate_on_container_copy_assignment::value) {
        DynamicArray tmp(other);
        swap(tmp);
    } else {
        destroy_n(data_, size_);

        if (other.size_ > capacity_) {
            deallocate(data_, capacity_);
            data_ = allocate(other.size_);
            capacity_ = other.size_;
        }

        std::size_t i = 0;
        try {
            for (; i < other.size_; ++i)
                new (&data_[i]) T(other.data_[i]);
        } catch (...) {
            destroy_n(data_, i);
            size_ = 0;
            throw;
        }
        size_ = other.size_;
    }
    return *this;
    }

template <typename T, typename Alloc, std::size_t SBOSize>
DynamicArray<T, Alloc, SBOSize>& DynamicArray<T, Alloc, SBOSize>::operator=(DynamicArray&& other) {
    if (this == &other) return *this;

    destroy_n(data_, size_);
    deallocate(data_, capacity_);

    constexpr bool propagate = std::allocator_traits<Alloc>::propagate_on_container_move_assignment::value;
    if constexpr (propagate) alloc_ = std::move(other.alloc_);

    if (!(other.be_ptr(other.data_)) && (propagate || alloc_ == other.alloc_)){
        data_ = other.data_;
        size_ = other.size_;
        capacity_ = other.capacity_;

    } else {
        if (other.size_ > SBOSize) {
            data_ = allocate(other.capacity_);
            capacity_ = other.capacity_;
        } else {
            data_ = sboptr();
            capacity_ = SBOSize;
        }
        std::size_t i = 0;
        try {
            for (; i < other.size_; ++i) 
                new (data_ + i) T(std::move(other.data_[i]));
        } catch(...) {
            destroy_n(data_, i);
            deallocate(data_, capacity_);
            data_ = sboptr();
            size_ = 0;
            capacity_ = SBOSize;
            throw;
        }
        size_ = other.size_;
        destroy_n(other.data_, other.size_);
        deallocate(other.data_, other.capacity_);
    }
    other.data_ = other.sboptr();
    other.size_ = 0;
    other.capacity_ = SBOSize;
    return *this;
}

template <typename T, typename Alloc, std::size_t SBOSize>
DynamicArray<T, Alloc, SBOSize>::~DynamicArray() {destroy_n(data_, size_); deallocate(data_, capacity_);}

template <typename T, typename Alloc, std::size_t SBOSize>
T* DynamicArray<T, Alloc, SBOSize>::begin() {return data_;}

template <typename T, typename Alloc, std::size_t SBOSize>
const T* DynamicArray<T, Alloc, SBOSize>::begin() const {return data_;}

template <typename T, typename Alloc, std::size_t SBOSize>
const T* DynamicArray<T, Alloc, SBOSize>::cbegin() const {return data_;}

template <typename T, typename Alloc, std::size_t SBOSize>
T* DynamicArray<T, Alloc, SBOSize>::end() {return data_ + size_; }

template <typename T, typename Alloc, std::size_t SBOSize>
const T* DynamicArray<T, Alloc, SBOSize>::end() const {return data_ + size_; }

template <typename T, typename Alloc, std::size_t SBOSize>
const T* DynamicArray<T, Alloc, SBOSize>::cend() const {return data_ + size_; }

template <typename T, typename Alloc, std::size_t SBOSize>
T& DynamicArray<T, Alloc, SBOSize>::operator[](std::size_t n) {return *(data_ + n); }

template <typename T, typename Alloc, std::size_t SBOSize>
const T& DynamicArray<T, Alloc, SBOSize>::operator[](std::size_t n) const {return *(data_ + n); }

template <typename T, typename Alloc, std::size_t SBOSize>
T& DynamicArray<T, Alloc, SBOSize>::front() {return *data_; }

template <typename T, typename Alloc, std::size_t SBOSize>
const T& DynamicArray<T, Alloc, SBOSize>::front() const {return *data_; }

template <typename T, typename Alloc, std::size_t SBOSize>
T& DynamicArray<T, Alloc, SBOSize>::back() {return *(data_ + size_ - 1); }

template <typename T, typename Alloc, std::size_t SBOSize>
const T& DynamicArray<T, Alloc, SBOSize>::back() const {return *(data_ + size_ - 1); }

template <typename T, typename Alloc, std::size_t SBOSize>
T& DynamicArray<T, Alloc, SBOSize>::at(std::size_t i) {
        if (i < size_) return *(data_ + i);
        throw std::out_of_range("DynamicArray::at::out_of_range");
    }

template <typename T, typename Alloc, std::size_t SBOSize>
const T& DynamicArray<T, Alloc, SBOSize>::at(std::size_t i) const {
        if (i < size_) return *(data_ + i);
        throw std::out_of_range("DynamicArray::at::out_of_range");
    }

template <typename T, typename Alloc, std::size_t SBOSize>
bool DynamicArray<T, Alloc, SBOSize>::empty() const {return size_ == 0; }

template <typename T, typename Alloc, std::size_t SBOSize>
std::size_t DynamicArray<T, Alloc, SBOSize>::getsize() const {return size_; }

template <typename T, typename Alloc, std::size_t SBOSize>
std::size_t DynamicArray<T, Alloc, SBOSize>::getcapacity() const {return capacity_; }

template <typename T, typename Alloc, std::size_t SBOSize>
void DynamicArray<T, Alloc, SBOSize>::push_back(const T& elem) {
        if (size_ == capacity_) extension();
        new (data_ + size_) T(elem);
        ++size_;
    }

template <typename T, typename Alloc, std::size_t SBOSize>
void DynamicArray<T, Alloc, SBOSize>::pop_back() {if (size_) data_[--size_].~T();}

template <typename T, typename Alloc, std::size_t SBOSize>
void DynamicArray<T, Alloc, SBOSize>::clear() {while (size_) data_[--size_].~T();}

template <typename T, typename Alloc, std::size_t SBOSize>
void DynamicArray<T, Alloc, SBOSize>::reserve(std::size_t newCap) {
        if (newCap <= capacity_) return; 
        if (be_ptr(data_) && newCap <= SBOSize) {
            capacity_ = newCap;
            return;
        }

        T* newData = new_data(newCap, data_, size_);
        destroy_n(data_, size_);
        deallocate(data_, capacity_);
        data_ = newData;
        capacity_ = newCap;
    }

template <typename T, typename Alloc, std::size_t SBOSize>
template <typename... Args>
T& DynamicArray<T, Alloc, SBOSize>::emplace_back(Args&&... args) {
    if (size_ == capacity_) extension();
    new (&data_[size_]) T(std::forward<Args>(args)...);    
    return data_[size_++];
}   

template <typename T, typename Alloc, std::size_t SBOSize>
void DynamicArray<T, Alloc, SBOSize>::resize(std::size_t n, const T& value) {
    if (n == size_) return;

    if (n < size_) {
        destroy_n(data_ + n, size_ - n);
        size_ = n;
        return;
    }
    
    if (n > capacity_) extension(n);

    std::size_t i = size_;
    try {
        for (; i < n; ++i) new (&data_[i]) T(value);
    } catch (...) {
        destroy_n(data_ + size_, i - size_);
        throw;
    }
    size_ = n;
}

template <typename T, typename Alloc, std::size_t SBOSize>
void DynamicArray<T, Alloc, SBOSize>::resize(std::size_t n) {
    if (n == size_) return;

    if (n < size_) {
        destroy_n(data_ + n, size_ - n);
        size_ = n;
        return;
    }
    
    if (n > capacity_) extension(n);

    std::size_t i = size_;
    try {
        for (; i < n; ++i) new (&data_[i]) T();
    } catch (...) {
        destroy_n(data_ + size_, i - size_);
        throw;
    }
    size_ = n;
}

template <typename T, typename Alloc, std::size_t SBOSize>
void DynamicArray<T, Alloc, SBOSize>::shrink_to_fit(){
    if (size_ == capacity_) return;
    
    if (be_ptr(data_)){
        capacity_ = size_;
        return;
    }

    if (!size_){
        deallocate(data_, capacity_);
        data_ = sboptr();
        capacity_ = 0;
        return;
    }

    if (size_ <= SBOSize) {
        T* newData = sboptr();
        std::size_t i = 0;
        try {
            for (; i < size_; ++i) {
                new (&newData[i]) T(std::move_if_noexcept(data_[i]));
            }
        } catch(...) {
            destroy_n(newData, i);
            throw;
        }
        destroy_n(data_, size_);
        deallocate(data_, capacity_);
        data_ = newData;
        capacity_ = size_;
        return;    
    }

    T* newData = new_data(size_, data_, size_);
    destroy_n(data_, size_);
    deallocate(data_, capacity_);
    data_ = newData;
    capacity_ = size_;
}

template <typename T, typename Alloc, std::size_t SBOSize>
template <typename... Args>
T* DynamicArray<T, Alloc, SBOSize>::insert_(std::size_t idx, Args&&... args) {
    if (size_ == capacity_) extension();
    for (std::size_t i = size_; i > idx; --i) {
        new (&data_[i]) T(std::move(data_[i - 1]));
        data_[i - 1].~T();
    }
    new (&data_[idx]) T(std::forward<Args>(args)...);
    ++size_;
    return begin() + idx;
}

template <typename T, typename Alloc, std::size_t SBOSize>
T* DynamicArray<T, Alloc, SBOSize>::insert(const T* pos, const T& value){
    if (pos < cbegin() || pos > cend()) throw std::out_of_range("insert::po::out of range");
    return insert_(static_cast<std::size_t>(pos - cbegin()), value);
}

template <typename T, typename Alloc, std::size_t SBOSize>
T* DynamicArray<T, Alloc, SBOSize>::insert(const T* pos, T&& value){
    if (pos < cbegin() || pos > cend()) throw std::out_of_range("insert::pos::out of range");
    return insert_(static_cast<std::size_t>(pos - cbegin()), std::move(value));
}

template <typename T, typename Alloc, std::size_t SBOSize>
template <typename InputIt>
T* DynamicArray<T, Alloc, SBOSize>::insert(const T* pos, InputIt posl, InputIt posr) {
    if (pos < cbegin() || pos > cend() || posl > posr) throw std::out_of_range("DynamicArray::insert: pos out of range");

    std::size_t idx = static_cast<std::size_t>(pos - cbegin());
    std::size_t count = static_cast<std::size_t>(posr - posl);
    if (count == 0) return begin() + idx;
    if (size_ + count > capacity_) extension(size_ + count);

    std::size_t i = size_;
    try {
        for (; i > idx; --i) {
            new (&data_[i + count - 1]) T(std::move(data_[i - 1]));
            data_[i - 1].~T();
        }
    } catch (...) {
        for (std::size_t j = i; j < size_; ++j) {
            new (&data_[j]) T(std::move_if_noexcept(data_[j + count]));
            data_[j + count].~T();
        }
        throw;
    }
    
    std::size_t t = idx;
    for (auto q = posl; q != posr; ++q, ++t) {
        new (&data_[t]) T(*q);
    }

    size_ += count;
    return begin() + idx;
}

template <typename T, typename Alloc, std::size_t SBOSize>
T* DynamicArray<T, Alloc, SBOSize>::insert(const T* pos, std::size_t vat, const T& value) {
    if (pos < cbegin() || pos > cend()) throw std::out_of_range("DynamicArray::insert: pos out of range");

    std::size_t idx = static_cast<std::size_t>(pos - cbegin());
    if (vat == 0) return begin() + idx;
    if (size_ + vat > capacity_) extension(size_ + vat);

    for (std::size_t i = size_; i > idx; --i) {
        new (&data_[i + vat - 1]) T(std::move(data_[i - 1]));
        data_[i - 1].~T();
    }
    for (std::size_t i = 0; i < vat; ++i) {
        new (&data_[idx + i]) T(value);
    }

    size_ += vat;
    return begin() + idx;
}

template <typename T, typename Alloc, std::size_t SBOSize>
T* DynamicArray<T, Alloc, SBOSize>::erase(const T* pos) {
    if (cbegin() > pos || pos >= cend()) throw std::out_of_range("erase::pos::out_of_range");
    std::size_t idx = static_cast<std::size_t>(pos - cbegin());
    data_[idx].~T();
    for (std::size_t i = idx; i + 1 < size_; ++i) {
        new (&data_[i]) T(std::move(data_[i + 1]));
        data_[i + 1].~T();
    }
    size_--;
    return begin() + idx;
}

template <typename T, typename Alloc, std::size_t SBOSize>
T* DynamicArray<T, Alloc, SBOSize>::erase(const T* posl, const T* posr) {
    if (posl < cbegin() || posr > cend() || posl > posr) throw std::out_of_range("DynamicArray::erase::out_of_range");

    std::size_t idx = static_cast<std::size_t>(posl - cbegin());
    std::size_t vat = static_cast<std::size_t>(std::distance(posl, posr));
    if (vat == 0) return begin() + idx;
    destroy_n(data_ + idx, vat);
    for (std::size_t i = idx; i + vat < size_; ++i) {
        new (&data_[i]) T(std::move(data_[i + vat]));
        data_[i + vat].~T();
    }
    size_ -= vat;
    return begin() + idx;
}

template <typename T, typename Alloc, std::size_t SBOSize>
bool DynamicArray<T, Alloc, SBOSize>::contains(const T& value) const {
    return std::find(data_, data_ + size_, value) != data_ + size_;
}

template <typename T, typename Alloc, std::size_t SBOSize>
std::size_t DynamicArray<T, Alloc, SBOSize>::index_of(const T& value) const {
    const T* p = std::find(data_, data_ + size_, value);
    if (p == data_ + size_) throw std::out_of_range("DynamicArray::index_of::out_of_range");
    return static_cast<std::size_t>(p - data_);
}

template <typename T, typename Alloc, std::size_t SBOSize>
std::size_t DynamicArray<T, Alloc, SBOSize>::count(const T& value) const {
    return static_cast<std::size_t>(std::count(data_, data_ + size_, value));
}

template <typename T, typename Alloc, std::size_t SBOSize>
bool DynamicArray<T, Alloc, SBOSize>::remove(const T& value) {
    T* p = std::find(data_, data_ + size_, value);
    if (p == data_ + size_) return false;

    std::size_t idx = static_cast<std::size_t>(p - data_);
    data_[idx].~T();
    std::size_t i = idx;
    for (; i + 1 < size_; ++i) {
        new (&data_[i]) T(std::move(data_[i + 1]));
        data_[i + 1].~T();
    }
    --size_;
    return true;
}

template <typename T, typename Alloc, std::size_t SBOSize>
std::size_t DynamicArray<T, Alloc, SBOSize>::remove_all(const T& value) {
    T* p = std::remove(data_, data_ + size_, value);
    for (T* i = p; i != data_ + size_; ++i) i->~T();
    std::size_t removed = static_cast<std::size_t>(data_ + size_ - p);
    size_ = static_cast<std::size_t>(p - data_);
    return removed;
}

template <typename T, typename Alloc, std::size_t SBOSize>
T DynamicArray<T, Alloc, SBOSize>::pop(std::size_t idx) {
    if (idx >= size_) throw std::out_of_range("DynamicArray::pop::out_of_range");
    T res = std::move(data_[idx]);
    data_[idx].~T();
    for (std::size_t i = idx; i < size_ - 1; ++i) {
        new (&data_[i]) T(std::move(data_[i + 1]));
        data_[i + 1].~T();
    }
    --size_;
    return res;
}

template <typename T, typename Alloc, std::size_t SBOSize>
void DynamicArray<T, Alloc, SBOSize>::reverse() {
    std::reverse(data_, data_ + size_);
}

template <typename T, typename Alloc, std::size_t SBOSize>
void DynamicArray<T, Alloc, SBOSize>::sort() {
    std::sort(data_, data_ + size_);
}

template <typename T, typename Alloc, std::size_t SBOSize>
DynamicArray<T, Alloc, SBOSize> DynamicArray<T, Alloc, SBOSize>::slice(
    std::optional<std::ptrdiff_t> begin,
    std::optional<std::ptrdiff_t> end,
    std::ptrdiff_t step) const {
    if (step == 0) throw std::invalid_argument("DynamicArray::slice::step=0");
    
    std::ptrdiff_t size = static_cast<std::ptrdiff_t>(size_);
    std::ptrdiff_t b, e;

    if (step > 0) {
        b = begin.has_value() ? *begin : 0;
        e = end.has_value() ? *end : size;

        if (b < 0) b = std::max(b + size, std::ptrdiff_t{0});
        if (e < 0) e = std::max(e + size, std::ptrdiff_t{0});
        b = std::min(b, size);
        e = std::min(e, size);
    } else {
        b = begin.has_value() ? *begin : size - 1;
        e = end.has_value() ? *end : -1;

        if (begin.has_value() && b < 0) b = std::max(b + size, std::ptrdiff_t{-1});
        if (end.has_value() && e < 0) e = std::max(e + size, std::ptrdiff_t{-1});

        b = std::min(b, size - 1);
    }

    DynamicArray res;
    if (step > 0) {
        for (std::ptrdiff_t i = b; i < e; i += step)
            res.push_back(data_[i]);
    } else {
        for (std::ptrdiff_t i = b; i > e; i += step)
            res.push_back(data_[i]);
    }
    
    return res;
}
#endif
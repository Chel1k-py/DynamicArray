#ifndef DYNAMIC_ARRAY_TPP
#define DYNAMIC_ARRAY_TPP

#include <cstddef>
#include <iostream>
#include <initializer_list>
#include <stdexcept>
#include <new>
#include <utility>

template <typename T>
void DynamicArray<T>::extension(std::size_t min) {
        std::size_t newCap = capacity + capacity / 2 + 1;
        if (newCap < min) newCap = min;
        T* newData = allocate(newCap);
        std::size_t i = 0;
        try {
            for (; i < size; ++i) 
                new (&newData[i]) T(std::move_if_noexcept(data[i]));
        } catch(...) {
            destroy_n(newData, i);
            deallocate(newData); 
            throw;
        }
        destroy_n(data, size);
        deallocate(data);
        data = newData;
        capacity = newCap;
}

template <typename T>
T* DynamicArray<T>::allocate(std::size_t n) {
        return static_cast<T*>(::operator new(sizeof(T) * n));
}

template <typename T>
void DynamicArray<T>::uninitialized(T* newDt, const T* dt, std::size_t n) {
        size_t i = 0;
        try {
            for (; i < n; ++i) new (&newDt[i]) T(dt[i]);
        } catch (...) {
            destroy_n(newDt, i);
            throw;
        }
    }

template <typename T>
T* DynamicArray<T>::new_data(std::size_t cap, const T* dt, std::size_t n) {
        T* newDt = allocate(cap);
        try {
            uninitialized(newDt, dt, n);
            return newDt;
        } catch (...) {
            deallocate(newDt);
            throw;
        }
    }

template <typename T>
void DynamicArray<T>::deallocate(T* p) {
        ::operator delete(p);
    }

template <typename T>
void DynamicArray<T>::destroy_n(T* p, std::size_t n) {
        for (size_t i = 0; i < n; ++i) p[i].~T();
    }

template <typename T>
DynamicArray<T>::DynamicArray() : data(nullptr), size(0), capacity(0) {}

template <typename T>
DynamicArray<T>::DynamicArray(std::size_t n): data(allocate(n)), size(n), capacity(n)
    {std::size_t i = 0;
    try{
        for (; i < n; ++i) new (&data[i]) T();
    } 
    catch(...){
        destroy_n(data, i); 
        deallocate(data); 
        throw;
        }
    }

template <typename T>
DynamicArray<T>::DynamicArray(std::initializer_list<T> init): data(allocate(init.size())), size(init.size()), capacity(init.size())
    {std::size_t i = 0;
    try{
        for (const T& it : init) new (&data[i++]) T(it);
    }
    catch(...){
        destroy_n(data, i); 
        deallocate(data); 
        throw;}}

template <typename T>
DynamicArray<T>::DynamicArray(const DynamicArray& other): 
    data(new_data(other.size, other.data, other.size)),
    size(other.size),
    capacity(other.size){}

template <typename T>
DynamicArray<T>::DynamicArray(DynamicArray&& other) noexcept: 
        data(other.data), size(other.size), capacity(other.capacity)
        {
            other.data = nullptr; 
            other.size = 0; 
            other.capacity = 0;
        }

template <typename T>
void DynamicArray<T>::swap(DynamicArray& other) noexcept {
        std::swap(data, other.data);
        std::swap(size, other.size);
        std::swap(capacity, other.capacity);
    }

template <typename T>
DynamicArray<T>& DynamicArray<T>::operator=(DynamicArray other) {
        swap(other);
        return *this;
    }

template <typename T>
DynamicArray<T>::~DynamicArray() {destroy_n(data, size); deallocate(data);}

template <typename T>
T* DynamicArray<T>::begin() {return data;}

template <typename T>
const T* DynamicArray<T>::begin() const {return data;}

template <typename T>
const T* DynamicArray<T>::cbegin() const {return data;}

template <typename T>
T* DynamicArray<T>::end() {return data + size; }

template <typename T>
const T* DynamicArray<T>::end() const {return data + size; }

template <typename T>
const T* DynamicArray<T>::cend() const {return data + size; }

template <typename T>
T& DynamicArray<T>::operator[](std::size_t n) {return data[n]; }

template <typename T>
const T& DynamicArray<T>::operator[](std::size_t n) const {return data[n]; }

template <typename T>
T& DynamicArray<T>::front() {return data[0]; }

template <typename T>
const T& DynamicArray<T>::front() const {return data[0]; }

template <typename T>
T& DynamicArray<T>::back() {return data[size - 1]; }

template <typename T>
const T& DynamicArray<T>::back() const {return data[size - 1]; }

template <typename T>
T& DynamicArray<T>::at(std::size_t i) {
        if (i < size) return data[i];
        throw std::out_of_range("DynamicArray::at::out_of_range");
    }

template <typename T>
const T& DynamicArray<T>::at(std::size_t i) const {
        if (i < size) return data[i];
        throw std::out_of_range("DynamicArray::at::out_of_range");
    }

template <typename T>
bool DynamicArray<T>::empty() const {return size == 0; }

template <typename T>
std::size_t DynamicArray<T>::getsize() const {return size; }

template <typename T>
std::size_t DynamicArray<T>::getcapacity() const {return capacity; }

template <typename T>
void DynamicArray<T>::push_back(const T& elem) {
        if (size == capacity) extension();
        new (&data[size]) T(elem);
        ++size;
    }

template <typename T>
void DynamicArray<T>::pop_back() {if (size) data[--size].~T();}

template <typename T>
void DynamicArray<T>::clear() {while (size) data[--size].~T();}

template <typename T>
void DynamicArray<T>::reserve(std::size_t newCap) {
        if (newCap <= capacity) return; 
        T* newData = new_data(newCap, data, size);
        destroy_n(data, size);
        deallocate(data);
        data = newData;
        capacity = newCap;
    }

template <typename T>
template <typename... Args>
T& DynamicArray<T>::emplace_back(Args&&... args) {
    if (size == capacity) {
        extension();
        new (&data[size]) T(std::forward<Args>(args)...);
    } else {
        new (&data[size]) T(std::forward<Args>(args)...);
    }
    return data[size++];
}   

template <typename T>
void DynamicArray<T>::resize(std::size_t n, const T& value) {
    if (n == size) return;
    if (n < size) {
        destroy_n(data + n, size - n);
        size = n;
        return;
    }
    if (n <= capacity) {
        std::size_t i = size;
        try {
            for (; i < n; ++i) new (&data[i]) T(value);
        } catch (...) {
            destroy_n(data + size, i - size);
            throw;
        }
        size = n;
        return;
    }
    
    std::size_t newCap = capacity + capacity / 2 + 1;
    if (newCap < n) newCap = n;

    T* newData = allocate(newCap);

    std::size_t i = 0;
    try {
        for (; i < size; ++i) new (&newData[i]) T(std::move_if_noexcept(data[i]));
        for (; i < n; ++i) new (&newData[i]) T(value);
    } catch(...) {
        destroy_n(newData, i);
        deallocate(newData);
        throw;
    }
    
    destroy_n(data, size);
    deallocate(data);
    data = newData;
    capacity = newCap;
    size = n;
}

template <typename T>
void DynamicArray<T>::resize(std::size_t n) {
    if (n == size) return;
    if (n < size) {
        destroy_n(data + n, size - n);
        size = n;
        return;
    }
    if (n <= capacity) {
        std::size_t i = size;
        try {
            for (; i < n; ++i) new (&data[i]) T();
        } catch (...) {
            destroy_n(data + size, i - size);
            throw;
        }
        size = n;
        return;
    }
    
    std::size_t newCap = capacity + capacity / 2 + 1;
    if (newCap < n) newCap = n;

    T* newData = allocate(newCap);

    std::size_t i = 0;
    try {
        for (; i < size; ++i) new (&newData[i]) T(std::move_if_noexcept(data[i]));
        for (; i < n; ++i) new (&newData[i]) T();
    } catch(...) {
        destroy_n(newData, i);
        deallocate(newData);
        throw;
    }
    
    destroy_n(data, size);
    deallocate(data);
    data = newData;
    capacity = newCap;
    size = n;
}

template <typename T>
void DynamicArray<T>::shrink_to_fit(){
    if (size == capacity) return;

    if (!size){
        deallocate(data);
        data = nullptr;
        capacity = 0;
        return;
    }

    T* newData = new_data(size, data, size);
    destroy_n(data, size);
    deallocate(data);
    data = newData;
    capacity = size;
}

template <typename T>
template <typename... Args>
T* DynamicArray<T>::insert_(std::size_t idx, Args&&... args) {
    if (size == capacity) extension();
    for (std::size_t i = size; i > idx; --i) {
        new (&data[i]) T(std::move(data[i - 1]));
        data[i - 1].~T();
    }
    new (&data[idx]) T(std::forward<Args>(args)...);
    ++size;
    return begin() + idx;
}

template <typename T>
T* DynamicArray<T>::insert(const T* pos, const T& value){
    if (pos < cbegin() || pos > cend()) throw std::out_of_range("insert::po::out of range");
    return insert_(static_cast<std::size_t>(pos - cbegin()), value);
}

template <typename T>
T* DynamicArray<T>::insert(const T* pos, T&& value){
    if (pos < cbegin() || pos > cend()) throw std::out_of_range("insert::pos::out of range");
    return insert_(static_cast<std::size_t>(pos - cbegin()), std::move(value));
}

template <typename T>
template <typename InputIt>
T* DynamicArray<T>::insert(const T* pos, InputIt posl, InputIt posr) {
    if (pos < cbegin() || pos > cend()) throw std::out_of_range("DynamicArray::insert: pos out of range");

    std::size_t idx   = static_cast<std::size_t>(pos - cbegin());
    std::size_t count = static_cast<std::size_t>(std::distance(posl, posr));
    if (count == 0) return begin() + idx;
    if (size + count > capacity) extension(size + count);

    for (std::size_t i = size; i > idx; --i) {
        new (&data[i + count - 1]) T(std::move(data[i - 1]));
        data[i - 1].~T();
    }
    std::size_t i = idx;
    for (auto q = posl; q != posr; ++q, ++i) {
        new (&data[i]) T(*q);
    }

    size += count;
    return begin() + idx;
}

template <typename T>
T* DynamicArray<T>::insert(const T* pos, std::size_t vat, const T& value) {
    if (pos < cbegin() || pos > cend()) throw std::out_of_range("DynamicArray::insert: pos out of range");

    std::size_t idx = static_cast<std::size_t>(pos - cbegin());
    if (vat == 0) return begin() + idx;
    if (size + vat > capacity) extension(size + vat);

    for (std::size_t i = size; i > idx; --i) {
        new (&data[i + vat - 1]) T(std::move(data[i - 1]));
        data[i - 1].~T();
    }
    for (std::size_t i = 0; i < vat; ++i) {
        new (&data[idx + i]) T(value);
    }

    size += vat;
    return begin() + idx;
}

template <typename T>
T* DynamicArray<T>::erase(const T* pos) {
    if (cbegin() > pos || pos >= cend()) throw std::out_of_range("erase::pos::out_of_range");
    std::size_t idx = static_cast<std::size_t>(pos - cbegin());
    data[idx].~T();
    for (std::size_t i = idx; i + 1 < size; ++i) {
        new (&data[i]) T(std::move(data[i + 1]));
        data[i + 1].~T();
    }
    size--;
    return begin() + idx;
}

template <typename T>
T* DynamicArray<T>::erase(const T* posr, const T* posl) {
    if (posr < cbegin() || posl > cend() || posr > posl) throw std::out_of_range("DynamicArray::erase::out_of_range");

    std::size_t idx = static_cast<std::size_t>(posr - cbegin());
    std::size_t vat = static_cast<std::size_t>(posl - posr);
    if (vat == 0) return begin() + idx;
    destroy_n(data + idx, vat);
    for (std::size_t i = idx; i + vat < size; ++i) {
        new (&data[i]) T(std::move(data[i + vat]));
        data[i + vat].~T();
    }
    size -= vat;
    return begin() + idx;
}


#endif
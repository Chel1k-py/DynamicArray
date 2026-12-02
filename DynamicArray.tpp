#ifndef DYNAMIC_ARRAY_TPP
#define DYNAMIC_ARRAY_TPP

#include <cstddef>
#include <iostream>
#include <initializer_list>
#include <stdexcept>
#include <new>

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
        if (size == capacity) {
            std::size_t newCap = capacity + capacity / 2 + 1;
            T* newData = allocate(newCap);
            std::size_t i = 0;
            try {
                for (; i < size; i++) {
                    new (&newData[i]) T(std::move_if_noexcept(data[i]));
                } 
                new (&newData[size]) T(elem);
            } 
            catch(...){
                destroy_n(newData, i);
                deallocate(newData);
                throw;
            }
            destroy_n(data, size);
            deallocate(data);
            data = newData;capacity = newCap;++size;
        }
        else {
            new (&data[size]) T(elem);
             ++size;
        }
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
        std::size_t newCap = capacity + capacity / 2 + 1;
        T* newData = allocate(newCap);
        std::size_t i = 0;
        try {
            for (; i < size; ++i) 
                new (&newData[i]) T(std::move_if_noexcept(data[i]));
            new (&newData[size]) T(std::forward<Args>(args)...);
        } catch(...) {
            destroy_n(newData, i);
            deallocate(newData); 
            throw;
        }
        destroy_n(data, size);
        deallocate(data);
        data = newData;
        capacity = newCap;
    } else {
        new (&data[size]) T(std::forward<Args>(args)...);
    }
    return data[size++];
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


#endif
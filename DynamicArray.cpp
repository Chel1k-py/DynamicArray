#include <cstddef>
#include <iostream>
#include <initializer_list>
#include <stdexcept>
#include <new>
#include <algorithm>
using namespace std;

template <typename T>
class DynamicArray {
private:
    T* data;          
    size_t size;
    size_t capacity;

    //пямять под массив
    static T* allocate(size_t n) {
        return static_cast<T*>(::operator new(sizeof(T) * n));
    }

    //я хуй его знает че за хуета, но работает
    //пямять gil структуру
    static void uninitialized(T* newDt, const T* dt, size_t n) {
        size_t i = 0;
        try {
            for (; i < n; ++i) new (&newDt[i]) T(dt[i]);
        } catch (...) {
            destroy_n(newDt, i);
            throw;
        }
    }
    static T* new_data(size_t cap, const T* dt, size_t n) {
        T* newDt = allocate(cap);
        try {
            uninitialized(newDt, dt, n);
            return newDt;
        } catch (...) {
            deallocate(newDt);
            throw;
        }
    }
    //отчистка памяти
    static void deallocate(T* p) {
        ::operator delete(p);
    }
    //уничтожение объектов
    static void destroy_n(T* p, size_t n) {
        for (size_t i = 0; i < n; ++i) p[i].~T();
    }

public:
    //пустой массив
    DynamicArray() : data(nullptr), size(0), capacity(0) {}

    //создание с кол-вом жлементов
    explicit DynamicArray(size_t n): 
        data(allocate(n)), size(n), capacity(n)
    {
        size_t i = 0;
        try{
            for (; i < n; ++i) new (&data[i]) T();
            }
        catch(...){
            destroy_n(data, i);
            deallocate(data);
            throw;
        }    

    }

    //присваивание списка
    DynamicArray(initializer_list<T> init): 
        data(allocate(init.size())), size(init.size()), capacity(init.size())
    {
        size_t i = 0;
        try{
            for (const T& it : init) new (&data[i++]) T(it);
        }
        catch(...){
            destroy_n(data, i);
            deallocate(data);
            throw;
        }    
    }

    //copy(lvalue)
    DynamicArray(const DynamicArray& other): 
    data(new_data(other.size, other.data, other.size)),
    size(other.size),
    capacity(other.size){}

    //move(rvalue)
    DynamicArray(DynamicArray&& other) noexcept: 
        data(other.data), size(other.size), capacity(other.capacity)
        {
            other.data = nullptr;
            other.size = 0;
            other.capacity = 0;

        }

    //присваивание
    void swap(DynamicArray& other) noexcept {
        std::swap(data, other.data);
        std::swap(size, other.size);
        std::swap(capacity, other.capacity);
    }

    DynamicArray& operator=(DynamicArray other) {
        swap(other);
        return *this;
    }

    //уничтожение
    ~DynamicArray() {
        destroy_n(data, size);
        deallocate(data);
    }

    //первый
    const T* begin() const {return data; }
    const T* begin() const {return data; }
    T* begin() {return data; }

    //последний
    T* end() {return data + size; }
    const T* end() const {return data + size; }
    const T* cend() const {return data + size; }

    //получение значений
    T& operator[](size_t n) {return data[n]; }
    const T& operator[](size_t n) const {return data[n]; }

    //первый элемент
    T& front() {return data[0]; }
    const T& front() const {return data[0]; }
    //ласт элемент
    T& back() {return data[size - 1]; }
    const T& back() const {return data[size - 1]; }

    //я-ая проверка
    T& at(size_t i) {
        if (i < size) return data[i];
        throw out_of_range("DynamicArray::at::out_of_range");
    }
    const T& at(size_t i) const {
        if (i < size) return data[i];
        throw out_of_range("DynamicArray::at::out_of_range");
    }
    bool empty() const {return size == 0; }

    // получение базы
    size_t getsize() const {return size; }
    size_t getcapacity() const {return capacity; }

    //доб-ие в конец
    void push_back(const T& elem) {
        if (size == capacity) {
            size_t newCap = capacity + capacity / 2 + 1;
            T* newData = allocate(newCap);
            
            size_t i = 0;
            try {
                for (; i < size; i++) {
                    new (&newData[i]) T(move_if_noexcept(data[i]));

                }
                new (&newData[size]) T(elem);
            } catch(...){
                destroy_n(newData, i);
                deallocate(newData);
                throw;
            }
            
            destroy_n(data, size);
            deallocate(data);

            data = newData;
            capacity = newCap;
            ++size;

        } else {
            new (&data[size]) T(elem);
            ++size;
        }
    }

    //уд-ие ласт 
    void pop_back() {
        if (size) data[--size].~T();
    }

    //отчистка
    void clear() {
        while (size) data[--size].~T();
    }

    //выделение памяти
    void reserve(size_t newCap) {
        if (newCap <= capacity) return;
        T* newData = new_data(newCap, data, size);
        destroy_n(data, size);
        deallocate(data);
        data = newData;
        capacity = newCap;
    }

    //все ебучие операторы сравнения
    friend bool operator==(const DynamicArray& a, const DynamicArray& b) {
        if (a.size != b.size) return false;
        return std::equal(a.data, a.data + a.size, b.data);
    }

    friend bool operator!=(const DynamicArray& a, const DynamicArray& b) {
        return !(a == b);
    }

    friend bool operator<(const DynamicArray& a, const DynamicArray& b) {
        return std::lexicographical_compare(a.data, a.data + a.size, b.data, b.data + b.size);
    }
    //бля, как же я хорош
    friend bool operator>(const DynamicArray& a, const DynamicArray& b)  {return b < a; }
    friend bool operator<=(const DynamicArray& a, const DynamicArray& b) {return !(b < a); }
    friend bool operator>=(const DynamicArray& a, const DynamicArray& b) {return !(a < b); }

};



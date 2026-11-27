#include <iostream>
#include <initializer_list>
#include <stdexcept>
#include <new>
using namespace std;

template <typename T>
class DynamicArray {
private:
    T* data;          
    size_t size;
    size_t capacity;

    static T* allocate(size_t n) {
        return static_cast<T*>(::operator new(sizeof(T) * n));
    }

    static void uninitialized(T* dst, const T* src, size_t n) {
        size_t i = 0;
        try {
            for (; i < n; ++i) new (&dst[i]) T(src[i]);
        } catch (...) {
            destroy_n(dst, i);
            throw;
        }
    }

    static T* new_data(size_t _capacity, const T* src, size_t n) {
        T* p = allocate(_capacity);
        try {
            uninitialized(p, src, n);
            return p;
        } catch (...) {
            deallocate(p);
            throw;
        }
    }

    static void deallocate(T* p) {
        ::operator delete(p);
    }

    static void destroy_n(T* p, size_t n) {
        for (size_t i = 0; i < n; ++i) p[i].~T();
    }

public:
    DynamicArray() : data(nullptr), size(0), capacity(0) {}

    explicit DynamicArray(size_t n): 
        data(allocate(n)), size(n), capacity(n)
    {
        size_t i = 0;
        try{
            for (; i < n; ++i) new (&data[i]) T();
            }
        catch(...){
            destroy_n(data, i);
            deallocate(i);
            throw;
        }    

    }

    DynamicArray(initializer_list<T> init): 
        data(allocate(init.size())), size(init.size()), capacity(init.size())
    {
        size_t i = 0;
        try{
            for (const T& it : init) new (&data[i++]) T(it);
        }
        catch(...){
            destroy_n(data, i);
            deallocate(i);
            throw;
        }    
    }

    DynamicArray(const DynamicArray& other): 
        data(new_data(other.size, other.data, other.size)),
        size(other.size),
        capacity(other.size){}

    DynamicArray& operator=(const DynamicArray& other) {
        if (this == &other) return *this;

        T* newData = new_data(other.size, other.data, other.size);
        destroy_n(data, size);
        deallocate(data);

        data = newData;
        size = other.size;
        capacity = other.size;
        return *this;
    }

    ~DynamicArray() {
        destroy_n(data, size);
        deallocate(data);
    }

    T& operator[](size_t n) {return data[n]; }
    const T& operator[](size_t n) const {return data[n]; }

    T& front() {return data[0]; }
    const T& front() const {return data[0]; }
    T& back() {return data[size - 1]; }
    const T& back() const {return data[size - 1]; }

    T& at(size_t i) {
        if (i < size) return data[i];
        throw out_of_range("DynamicArray::at::out_of_range");
    }
    const T& at(size_t i) const {
        if (i < size) return data[i];
        throw out_of_range("DynamicArray::at::out_of_range");
    }

    size_t getsize() const {return size; }
    size_t getcapacity() const { returncapacity; }
    bool empty() const {return size == 0; }

    void push_back(const T& elem) {
        if (size == capacity) {
            size_t newCap = capacity + capacity / 2 + 1;
            T* newData = new_data(newCap, data, size);  

            try {
                new (&newData[size]) T(elem);
            } catch (...) {
                destroy_n(newData, size);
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

    void pop_back() {
        if (size) data[--size].~T();
    }

    void clear() {
        while (size) data[--size].~T();
    }

    void reserve(size_t newCap) {
        if (newCap <= capacity) return;
        T* newData = new_data(newCap, data, size);
        destroy_n(data, size);
        deallocate(data);
        data = newData;
        capacity = newCap;
    }

};


void check() {
        DynamicArray<int> p1{3, 5, 1, 5};
    DynamicArray<int> p2(1);
    DynamicArray<int> p3;

    p1.push_back(3);
    p2.push_back(3);
    p3.push_back(3);

    cout << "p1: (";
    for (size_t i = 0; i < p1.getsize(); ++i) 
        cout << p1[i] << " ";
    cout << ")\nsize: " << p1.getsize() << " capasity: " << p1.getcapacity() << "\n";
    cout << "p2: (";
    for (size_t i = 0; i < p2.getsize(); ++i) 
        cout << p2[i] << " ";
    cout << ")\nsize: " << p2.getsize() << " capasity: " << p2.getcapacity() << "\n";
    cout << "p3: (";
    for (size_t i = 0; i < p3.getsize(); ++i) 
        cout << p3[i] << " ";
    cout << ")\nsize: " << p3.getsize() << " capasity: " << p3.getcapacity() << "\n";
    cout.flush();

    DynamicArray<int> v;
    for (int i = 0; i < 10; ++i) {
        v.push_back(i * 10);
        cout << "size=" << v.getsize()
            << " cap=" << v.getcapacity() << "\n";
    }
    for (size_t i = 0; i < v.getsize(); ++i) cout << v[i] << " ";

    cout << endl;

    DynamicArray<int> v3;
    for (int i = 0; i < 5; ++i) v3.push_back(i);
    cout << "front=" << v3.front() << " back=" << v3.back() << "\n";
    v3.pop_back();
    cout << "after pop: size=" << v3.getsize() << " back=" << v3.back() << "\n";
    v3.clear();
    cout << "after clear: size=" << v3.getsize() << " cap=" << v3.getcapacity() << "\n";

    try {
    DynamicArray<int> v1{1, 2, 3};
    cout << v1.at(1) << "\n";
    cout << v1.at(10) << "\n";
    } catch (const std::out_of_range& e) {
        cout << "caught: " << e.what() << "\n";
    }
}



int main() {
    check();
    return 0;


}



#include "test.h"
#include <utility>
#include "DynamicArray.h"
#include <iostream>
#include <string>
#include <stdexcept>
using std::cout;
using std::size_t;

void create_pushBack(){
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
}

void getSizeCap(){
    DynamicArray<int> v;
    for (int i = 0; i < 10; ++i) {
        v.push_back(i * 10);
        cout << "size=" << v.getsize()
            << " cap=" << v.getcapacity() << "\n";
    }
    for (size_t i = 0; i < v.getsize(); ++i) cout << v[i] << " ";

    cout << std::endl;
}

void base_func(){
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

void moves(){
    DynamicArray<int> a{1, 2, 3};
    DynamicArray<int> b = a;               
    DynamicArray<int> c = std::move(a);     

    DynamicArray<int> d{9};
    d = b;                                  

    DynamicArray<int> e;
    e = std::move(c);                  

    b = b;                            

    DynamicArray<std::string> s;
    for (int i = 0; i < 100000; ++i) s.push_back("hello");
    cout << s.getsize() << " " << s.getcapacity() << "\n";

    try {
        DynamicArray<int> t{1, 2, 3};
        t.at(100);
    } catch (const std::out_of_range& e) {
        cout << "caught: " << e.what() << "\n";
    }
}

void test_emplace() {
    DynamicArray<std::string> v1;
    v1.emplace_back();                        
    v1.emplace_back("hello");                  

    DynamicArray<std::pair<int, std::string>> v2;
    v2.emplace_back(42, "answer");           

    DynamicArray<std::string> v3;
    std::string s = "moved";
    v3.emplace_back(std::move(s));             

    DynamicArray<std::pair<int, std::string>> big;
    for (int i = 0; i < 100; ++i)
        big.emplace_back(i, "x");
    std::cout << "big: size=" << big.getsize()
              << " cap=" << big.getcapacity() << "\n";
}

void check() {
    create_pushBack();
    getSizeCap();
    base_func();
    moves();
    test_emplace();
}

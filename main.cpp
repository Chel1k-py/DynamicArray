#include "DynamicArray.h"
using namespace std;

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
    DynamicArray<int> a{1, 2, 3};
    DynamicArray<int> b = a;               
    DynamicArray<int> c = std::move(a);     

    // copy-and-swap: lvalue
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



int main() {
    check();
    return 0;


}

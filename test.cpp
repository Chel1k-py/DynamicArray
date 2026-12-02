#include "test.h"
#include <utility>
#include "DynamicArray.h"
#include <string>
#include <stdexcept>
#include <cassert>

void create_pushBack(){
    DynamicArray<unsigned int> p{0u, 1u, 2u, 4u, 4u};

    DynamicArray<int> v;
    assert(v.empty());
    assert(v.getsize() == p[0]);


    for (int i = 1; i < 5; i++){
        v.push_back(i * 10);
        assert(v.getsize() == static_cast<std::size_t>(i));
        assert(v.getcapacity() == p[i]);
        assert(v[i - 1] == i * 10);
    }
    v.clear();

    for (int i = 0; i < 100; ++i) v.push_back(i);
    assert(v.getsize() == 100u);
    for (int i = 0; i < 100; ++i) assert(v[i] == i);
}

void copy(){
    DynamicArray<std::string> a{"hi", "world", "!"};
    DynamicArray<std::string> b = a;
    assert(a.getsize() == 3);
    assert(b.getsize() == 3);
    assert(b[0] == "hi");

    b.push_back(",");
    assert(a.getsize() == 3);
    assert(b.getsize() == 4);

    DynamicArray<int> v{1, 2, 3};
    v = v;
    assert(v.getsize() == 3u);
    assert(v[0] == 1);
}


void moves(){
    DynamicArray<int> a{1, 2, 3};
    DynamicArray<int> d{15, 2, 3, 4, 5};
    DynamicArray<int> b = std::move(a);
    DynamicArray<int> c = (DynamicArray<int>&&)d;

    assert(a.getsize() == 0);
    assert(d.getsize() == 0);
    assert(b.getsize() == 3);
    assert(c.getsize() == 5);
    assert(b[0] == 1);
    assert(c[0] == 15);
}

void test_emplace() {
    DynamicArray<std::pair<int, std::string>> v;
    v.emplace_back(42, "answer");
    assert(v[0].first == 42);
    assert(v[0].second == "answer");
}

void pop_back(){
    DynamicArray<int> v{1, 2, 3};
    v.pop_back();
    assert(v.getsize() == 2u);
    assert(v.back() == 2);
    assert(v.getcapacity() == 3u);
}

void clear(){
    DynamicArray<int> v{1, 2, 3};
    std::size_t cap = v.getcapacity();
    v.clear();
    assert(v.getsize() == 0u);
    assert(v.getcapacity() == cap);
    assert(v.empty());
}

void reserve(){
    DynamicArray<int> v;
    v.reserve(100);
    assert(v.getcapacity() >= 100u);
    assert(v.getsize() == 0u); 
}


void control(){
    DynamicArray<int> v{1, 2, 3};
    bool caught = false;
    try { v.at(10); }
    catch (const std::out_of_range&) { caught = true; }
    assert(caught);
}

void equal() {
    DynamicArray<int> a{1, 2, 3};
    DynamicArray<int> b{1, 2, 3};
    assert(a == b);
    assert(b == a);
    assert(!(a != b));
    assert(!(a < b));
    assert(!(a > b));
    assert(a <= b);
    assert(a >= b);

    DynamicArray<int> c{1, 2};
    assert(a != c);
    assert(c != a);
    assert(!(a == c));

    DynamicArray<int> d{1, 2, 4};
    assert(a != d);
    assert(!(a == d));
}

void less() {
    DynamicArray<int> a{1, 2, 3};
    DynamicArray<int> b{1, 2, 4};
    assert(a < b);
    assert(!(b < a));
    assert(b > a);
    assert(a <= b);
    assert(b >= a);
    assert(a != b);

    DynamicArray<int> c{1, 2};
    DynamicArray<int> d{1, 2, 3};
    assert(c < d);
    assert(!(d < c));
    assert(d > c);

    assert(d > c);
    assert(c <= d);
    assert(d >= c);

    DynamicArray<int> e{1, 2, 3};
    DynamicArray<int> f{0, 2, 3};
    assert(f < e);
    assert(e > f);
}

void empty() {
    DynamicArray<int> empty1;
    DynamicArray<int> empty2;
    DynamicArray<int> nonempty{1};

    assert(empty1 == empty2);
    assert(!(empty1 != empty2));
    assert(!(empty1 < empty2));
    assert(!(empty1 > empty2));
    assert(empty1 <= empty2);
    assert(empty1 >= empty2);

    assert(empty1 < nonempty);
    assert(!(nonempty < empty1));
    assert(nonempty > empty1);
    assert(empty1 <= nonempty);
    assert(nonempty >= empty1);
    assert(empty1 != nonempty);
}

void strings() {
    DynamicArray<std::string> a{"apple", "banana"};
    DynamicArray<std::string> b{"apple", "cherry"};

    assert(a < b);
    assert(b > a);
    assert(a != b);

    DynamicArray<std::string> c{"apple", "banana"};
    assert(a == c);

    DynamicArray<std::string> d{"zebra"};
    DynamicArray<std::string> e{"apple"};
    assert(e < d);
}

void self() {
    DynamicArray<int> a{1, 2, 3};
    assert(a == a);
    assert(!(a != a));
    assert(!(a < a));
    assert(!(a > a));
    assert(a <= a);
    assert(a >= a);

    DynamicArray<int> e;
    assert(e == e);
    assert(!(e < e));
    assert(e <= e);
    assert(e >= e);
}

void capacity() {
    DynamicArray<int> a{1, 2, 3};
    DynamicArray<int> b{1, 2, 3};
    b.reserve(100);

    assert(a == b);    
    assert(!(a < b));
    assert(!(b < a));
}

void shrin_reduces() {
    DynamicArray<int> v;
    v.reserve(100);
    v.push_back(1);
    v.push_back(2);
    v.push_back(3);
    std::size_t cap = v.getcapacity();
    assert(cap >= 100u);

    v.shrink_to_fit();
    assert(v.getsize() == 3u);
    assert(v.getcapacity() == 3u);
    assert(v[0] == 1 && v[1] == 2 && v[2] == 3);
}

void shrink_noop() {
    DynamicArray<int> v{1, 2, 3};
    v.shrink_to_fit();
    assert(v.getsize() == 3u);
    assert(v.getcapacity() == 3u);
}

void shrink_empty() {
    DynamicArray<int> v;
    v.reserve(100);
    v.clear();
    v.shrink_to_fit();
    assert(v.getsize() == 0u);
    assert(v.getcapacity() == 0u);
}
void resize() {
    DynamicArray<int> v{1, 2, 3};
    v.reserve(10);
    std::size_t cap = v.getcapacity();

    v.resize(6);
    assert(v.getsize() == 6u);
    assert(v.getcapacity() == cap);
    assert(v[0] == 1 && v[1] == 2 && v[2] == 3);
    assert(v[3] == 0 && v[4] == 0 && v[5] == 0);
}

void resizecap() {
    DynamicArray<int> v{1, 2, 3};
    v.resize(100);
    assert(v.getsize() == 100u);
    assert(v.getcapacity() >= 100u);
    assert(v[0] == 1 && v[1] == 2 && v[2] == 3);
    assert(v[99] == 0);
}

void check() {
    create_pushBack();
    copy();
    moves();
    test_emplace();
    control();
    equal();
    less();
    empty();
    strings();
    self();
    capacity();
    shrin_reduces();
    shrink_noop();
    shrink_empty();
    resize();
    resizecap();
}

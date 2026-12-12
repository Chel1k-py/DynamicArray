#include "test.h"
#include <utility>
#include "DynamicArray.h"
#include <string>
#include <stdexcept>
#include <iostream>
#include <vector>
#include <chrono>

//подключение логов
std::ofstream f_log("log.txt");

//запуск тестов + запись в логи + замеры времени
void run_test(const std::string& name, void (*fn)()) {
    f_log << "\nstart - " << name << " \n";
    f_log.flush();
    auto cs = std::chrono::steady_clock::now();
    try {
        fn();
    } catch (const std::exception& e) {
        f_log << "!!!FAIL " << name << " type: " << e.what() << '\n';
        f_log.flush();
        return;
    }
    auto ce = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(ce - cs).count();
    f_log << "close - " << name << " execution: " << duration << "\n";
    f_log.flush();
}

//тесты push_back
void create_pushBack(){
    DynamicArray<unsigned int> p{0u, 1u, 2u, 4u, 4u};

    DynamicArray<int> v;
    CHECK(v.empty());
    CHECK(v.getsize() == p[0]);


    for (int i = 1; i < 5; i++){
        v.push_back(i * 10);
        CHECK(v.getsize() == static_cast<std::size_t>(i));
        CHECK(v.getcapacity() == p[i]);
        CHECK(v[i - 1] == i * 10);
    }
    v.clear();

    for (int i = 0; i < 100; ++i) v.push_back(i);
    CHECK(v.getsize() == 100u);
    for (int i = 0; i < 100; ++i) CHECK(v[i] == i);
}

//тесты копирования
void copy(){
    DynamicArray<std::string> a{"hi", "world", "!"};
    DynamicArray<std::string> b = a;
    CHECK(a.getsize() == 3);
    CHECK(b.getsize() == 3);
    CHECK(b[0] == "hi");

    b.push_back(",");
    CHECK(a.getsize() == 3);
    CHECK(b.getsize() == 4);

    DynamicArray<int> v{1, 2, 3};
    v = v;
    CHECK(v.getsize() == 3u);
    CHECK(v[0] == 1);
}

//тесты перемещения
void moves(){
    DynamicArray<int> a{1, 2, 3};
    DynamicArray<int> d{15, 2, 3, 4, 5};
    DynamicArray<int> b = std::move(a);
    DynamicArray<int> c = (DynamicArray<int>&&)d;

    CHECK(a.getsize() == 0);
    CHECK(d.getsize() == 0);
    CHECK(b.getsize() == 3);
    CHECK(c.getsize() == 5);
    CHECK(b[0] == 1);
    CHECK(c[0] == 15);
}

//тесты emplace_back
void test_emplace() {
    DynamicArray<std::pair<int, std::string>> v;
    v.emplace_back(42, "answer");
    CHECK(v[0].first == 42);
    CHECK(v[0].second == "answer");
}

//тесты pop_back
void pop_back(){
    DynamicArray<int> v{1, 2, 3};
    v.pop_back();
    CHECK(v.getsize() == 2u);
    CHECK(v.back() == 2);
    CHECK(v.getcapacity() == 3u);
}

//тесты отчистки
void clear(){
    DynamicArray<int> v{1, 2, 3};
    std::size_t cap = v.getcapacity();
    v.clear();
    CHECK(v.getsize() == 0u);
    CHECK(v.getcapacity() == cap);
    CHECK(v.empty());
}

//тесты выделения
void reserve(){
    DynamicArray<int> v;
    v.reserve(100);
    CHECK(v.getcapacity() >= 100u);
    CHECK(v.getsize() == 0u); 
}

//тесты проверки
void control(){
    DynamicArray<int> v{1, 2, 3};
    bool caught = false;
    try { v.at(10); }
    catch (const std::out_of_range&) { caught = true; }
    CHECK(caught);
}

//тесты операторов
void equal() {
    DynamicArray<int> a{1, 2, 3};
    DynamicArray<int> b{1, 2, 3};
    CHECK(a == b);
    CHECK(b == a);
    CHECK(!(a != b));
    CHECK(!(a < b));
    CHECK(!(a > b));
    CHECK(a <= b);
    CHECK(a >= b);

    DynamicArray<int> c{1, 2};
    CHECK(a != c);
    CHECK(c != a);
    CHECK(!(a == c));

    DynamicArray<int> d{1, 2, 4};
    CHECK(a != d);
    CHECK(!(a == d));
}

//тесты операторов
void less() {
    DynamicArray<int> a{1, 2, 3};
    DynamicArray<int> b{1, 2, 4};
    CHECK(a < b);
    CHECK(!(b < a));
    CHECK(b > a);
    CHECK(a <= b);
    CHECK(b >= a);
    CHECK(a != b);

    DynamicArray<int> c{1, 2};
    DynamicArray<int> d{1, 2, 3};
    CHECK(c < d);
    CHECK(!(d < c));
    CHECK(d > c);

    CHECK(d > c);
    CHECK(c <= d);
    CHECK(d >= c);

    DynamicArray<int> e{1, 2, 3};
    DynamicArray<int> f{0, 2, 3};
    CHECK(f < e);
    CHECK(e > f);
}

//тесты операторов
void empty() {
    DynamicArray<int> empty1;
    DynamicArray<int> empty2;
    DynamicArray<int> nonempty{1};

    CHECK(empty1 == empty2);
    CHECK(!(empty1 != empty2));
    CHECK(!(empty1 < empty2));
    CHECK(!(empty1 > empty2));
    CHECK(empty1 <= empty2);
    CHECK(empty1 >= empty2);

    CHECK(empty1 < nonempty);
    CHECK(!(nonempty < empty1));
    CHECK(nonempty > empty1);
    CHECK(empty1 <= nonempty);
    CHECK(nonempty >= empty1);
    CHECK(empty1 != nonempty);
}

//тесты операторов со строками
void strings() {
    DynamicArray<std::string> a{"apple", "banana"};
    DynamicArray<std::string> b{"apple", "cherry"};

    CHECK(a < b);
    CHECK(b > a);
    CHECK(a != b);

    DynamicArray<std::string> c{"apple", "banana"};
    CHECK(a == c);

    DynamicArray<std::string> d{"zebra"};
    DynamicArray<std::string> e{"apple"};
    CHECK(e < d);
}

//тесты операторов с разными ca[]
void capacity() {
    DynamicArray<int> a{1, 2, 3};
    DynamicArray<int> b{1, 2, 3};
    b.reserve(100);

    CHECK(a == b);    
    CHECK(!(a < b));
    CHECK(!(b < a));
}

//тесты с shrink_to_fit
void reduces() {
    DynamicArray<int> v;
    v.reserve(100);
    v.push_back(1);
    v.push_back(2);
    v.push_back(3);
    std::size_t cap = v.getcapacity();
    CHECK(cap >= 100u);

    v.shrink_to_fit();
    CHECK(v.getsize() == 3u);
    CHECK(v.getcapacity() == 3u);
    CHECK(v[0] == 1 && v[1] == 2 && v[2] == 3);
}

//тесты с shrink_to_fit
void shrink_noop() {
    DynamicArray<int> v{1, 2, 3};
    v.shrink_to_fit();
    CHECK(v.getsize() == 3u);
    CHECK(v.getcapacity() == 3u);
}

//тесты с shrink_to_fit
void shrink_empty() {
    DynamicArray<int> v;
    v.reserve(100);
    v.clear();
    v.shrink_to_fit();
    CHECK(v.getsize() == 0u);
    CHECK(v.getcapacity() == 0u);
}

//тесты с resize
void resize() {
    DynamicArray<int> v{1, 2, 3};
    v.reserve(10);
    std::size_t cap = v.getcapacity();

    v.resize(6);
    CHECK(v.getsize() == 6u);
    CHECK(v.getcapacity() == cap);
    CHECK(v[0] == 1 && v[1] == 2 && v[2] == 3);
    CHECK(v[3] == 0 && v[4] == 0 && v[5] == 0);
}

//тесты с resize
void resizecap() {
    DynamicArray<int> v{1, 2, 3};
    v.resize(100);
    CHECK(v.getsize() == 100u);
    CHECK(v.getcapacity() >= 100u);
    CHECK(v[0] == 1 && v[1] == 2 && v[2] == 3);
    CHECK(v[99] == 0);
}

//тесты с insert
void insert() {
    DynamicArray<int> v{1, 2, 3};
    v.insert(v.begin() + 1, 42);
    CHECK(v.getsize() == 4u);
    CHECK(v[0] == 1 && v[1] == 42 && v[2] == 2 && v[3] == 3);

    v.insert(v.begin(), 0);
    CHECK(v[0] == 0);

    v.insert(v.end(), 99);
    CHECK(v.back() == 99);

    DynamicArray<int> e;
    e.insert(e.begin(), 5);
    CHECK(e.getsize() == 1u && e[0] == 5);

    bool caught = false;
    try { v.insert(v.end() + 1, 0); }
    catch (const std::out_of_range&) { caught = true; }
    CHECK(caught);
}

//тесты с erase
void erase() {
    DynamicArray<int> v{1, 2, 3, 4};
    auto it = v.erase(v.begin() + 1);
    CHECK(v.getsize() == 3u);
    CHECK(v[0] == 1 && v[1] == 3 && v[2] == 4);
    CHECK(*it == 3);

    v.erase(v.begin());
    CHECK(v[0] == 3 && v[1] == 4);

    v.erase(v.end() - 1);
    CHECK(v.getsize() == 1u && v[0] == 3);

    v.erase(v.begin());
    CHECK(v.empty());
    CHECK(v.getcapacity() == 4u);

    DynamicArray<int> e{1, 2, 3};
    bool caught = false;
    try { e.erase(e.end()); }
    catch (const std::out_of_range&) {caught = true; }
    CHECK(caught);

    caught = false;
    try { e.erase(e.begin() - 1); }
    catch (const std::out_of_range&) {caught = true; }
    CHECK(caught);

    DynamicArray<std::string> s{"a", "b", "c"};
    s.erase(s.begin() + 1);
    CHECK(s[0] == "a" && s[1] == "c");
    CHECK(s.getsize() == 2u);
}

//тесты с erase
void erases() {
    DynamicArray<int> t{1, 2, 3};

    bool caught = false;
    try {t.erase(t.begin() + 2, t.begin() + 1);}
    catch (const std::out_of_range&) {caught = true;}
    CHECK(caught);

    caught = false;
    try {t.erase(t.begin(), t.end() + 1);}
    catch (const std::out_of_range&) {caught = true;}
    CHECK(caught);

    caught = false;
    try {t.erase(t.begin() - 1, t.end());}
    catch (const std::out_of_range&) {caught = true;}
    CHECK(caught);

    DynamicArray<std::string> v{"a", "b", "c", "d", "e"};
    v.erase(v.begin() + 1, v.begin() + 4);
    CHECK(v.getsize() == 2u);
    CHECK(v[0] == "a");
    CHECK(v[1] == "e");
}

//тесты с insert
void inserts() {
    DynamicArray<int> v{1, 2, 3};
    int src[] = {10};

    bool caught = false;
    try { v.insert(v.begin() - 1, src, src + 1); }
    catch (const std::out_of_range&) { caught = true; }
    CHECK(caught);

    caught = false;
    try { v.insert(v.end() + 1, src, src + 1); }
    catch (const std::out_of_range&) { caught = true; }
    CHECK(caught);

    DynamicArray<std::string> t{"a", "d"};
    std::vector<std::string> p{"b", "c"};
    t.insert(t.begin() + 1, p.begin(), p.end());
    CHECK(t.getsize() == 4u);
    CHECK(t[0] == "a" && t[1] == "b" && t[2] == "c" && t[3] == "d");

    CHECK(t[0] == "a");
    CHECK(t[3] == "d");
}

//тесты SBO
void sbo() {
    DynamicArray<int, std::allocator<int>, 4> v;
    CHECK(v.getcapacity() == 4);
    for (int i = 0; i < 4; ++i) v.push_back(i);
    CHECK(v.getsize() == 4);
    CHECK(v.getcapacity() == 4);

    v.push_back(4);
    CHECK(v.getsize() == 5);
    CHECK(v.getcapacity() > 4);

    DynamicArray<int, std::allocator<int>, 4> a{1, 2, 3};
    auto b = std::move(a);
    CHECK(a.getsize() == 0);
    CHECK(a.getcapacity() == 4);
    CHECK(b.getsize() == 3);

    DynamicArray<int, std::allocator<int>, 4> h;
    for (int i = 0; i < 10; ++i) h.push_back(i);
    auto h2 = std::move(h);
    CHECK(h.getsize() == 0);
    CHECK(h.getcapacity() == 4);
    CHECK(h2.getsize() == 10);

    DynamicArray<int, std::allocator<int>, 4> sh;
    for (int i = 0; i < 10; ++i) sh.push_back(i);
    CHECK(sh.getcapacity() > 4);
    sh.resize(3);
    sh.shrink_to_fit();
    CHECK(sh.getcapacity() == 3);
    CHECK(sh.getsize() == 3);

    DynamicArray<int, std::allocator<int>, 4> s1{1, 2};
    auto s2 = s1;
    CHECK(s2.getsize() == 2);
    CHECK(s2.getcapacity() == 4);
}

//тесты Python funs
void py() {
    DynamicArray<int> a{1, 2, 3, 2, 4};
    CHECK(a.contains(3));
    CHECK(!a.contains(5));

    CHECK(a.index_of(3) == 2);
    CHECK(a.index_of(2) == 1);
    bool threw = false;
    try { a.index_of(5); }
    catch (const std::out_of_range&) { threw = true; }
    CHECK(threw);

    CHECK(a.count(2) == 2);
    CHECK(a.count(5) == 0);

    DynamicArray<int> b{1, 2, 2, 3};
    CHECK(b.remove(2));
    CHECK(b.getsize() == 3);
    CHECK(b[0] == 1 && b[1] == 2 && b[2] == 3);
    CHECK(!b.remove(5));

    DynamicArray<int> c{2, 1, 2, 3, 2};
    CHECK(c.remove_all(2) == 3);
    CHECK(c.getsize() == 2);
    CHECK(c[0] == 1 && c[1] == 3);

    DynamicArray<int> d{10, 20, 30};
    CHECK(d.pop(1) == 20);
    CHECK(d.getsize() == 2);
    CHECK(d[0] == 10 && d[1] == 30);

    threw = false;
    try { d.pop(10); }
    catch (const std::out_of_range&) { threw = true; }
    CHECK(threw);

    DynamicArray<int> e{1, 2, 3, 4};
    e.reverse();
    CHECK(e[0] == 4 && e[1] == 3 && e[2] == 2 && e[3] == 1);

    DynamicArray<int> f{3, 1, 4, 1, 5, 9, 2, 6};
    f.sort();
    for (std::size_t i = 1; i < f.getsize(); ++i) CHECK(f[i - 1] <= f[i]);

    DynamicArray<std::string> s{"banana", "apple", "cherry"};
    s.sort();
    CHECK(s[0] == "apple" && s[1] == "banana" && s[2] == "cherry");
    CHECK(s.contains("banana"));
    CHECK(s.count("apple") == 1);
    s.reverse();
    CHECK(s[0] == "cherry");
}

//тесты py [::]
void slice() {
    DynamicArray<int> v{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

    CHECK(v.slice().getsize() == 10);
    CHECK(v.slice(2, 5).getsize() == 3);
    CHECK(v.slice(2, 5)[0] == 2);
    CHECK(v.slice(2, 5)[2] == 4);

    auto toEnd = v.slice(7);
    CHECK(toEnd.getsize() == 3);
    CHECK(toEnd[0] == 7 && toEnd[2] == 9);

    auto evens = v.slice(0, 10, 2);
    CHECK(evens.getsize() == 5);
    CHECK(evens[0] == 0 && evens[4] == 8);

    auto last3 = v.slice(-3);
    CHECK(last3.getsize() == 3);
    CHECK(last3[0] == 7 && last3[2] == 9);

    auto tail = v.slice(-3, -1);
    CHECK(tail.getsize() == 2);
    CHECK(tail[0] == 7 && tail[1] == 8);

    auto rev = v.slice(std::nullopt, std::nullopt, -1);
    CHECK(rev.getsize() == 10);
    CHECK(rev[0] == 9 && rev[9] == 0);

    auto partial = v.slice(8, 2, -2);
    CHECK(partial.getsize() == 3);
    CHECK(partial[0] == 8 && partial[1] == 6 && partial[2] == 4);

    CHECK(v.slice(100, 200).getsize() == 0);
    CHECK(v.slice(-100, 100).getsize() == 10);

    bool threw = false;
    try { v.slice(0, 5, 0); }
    catch (const std::invalid_argument&) { threw = true; }
    CHECK(threw);

    DynamicArray<std::string> s{"a","b","c","d","e"};
    auto sr = s.slice(std::nullopt, std::nullopt, -1);
    CHECK(sr[0] == "e" && sr[4] == "a");
}

//запуск тестов через main
void check() {
    run_test("create_pushBack", create_pushBack);
    run_test("copy", copy);
    run_test("moves", moves);
    run_test("test_emplace", test_emplace);
    run_test("control", control);
    run_test("equal", equal);
    run_test("less", less);
    run_test("empty", empty);
    run_test("strings", strings);
    run_test("capacity", capacity);
    run_test("reduces", reduces);
    run_test("shrink_noop", shrink_noop);
    run_test("shrink_empty", shrink_empty);
    run_test("resize", resize);
    run_test("resizecap", resizecap);
    run_test("insert", insert);
    run_test("inserts", inserts);
    run_test("erase", erase);
    run_test("erases", erases);
    run_test("sbo", sbo);
    run_test("py", py);
    run_test("slice", slice);
}

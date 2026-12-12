/*Подключение тестов из файла "test.cpp"
Замер общего времени выполнения всех тестов*/


#include "test.h"
#include <chrono>

int main() {
    auto cs = std::chrono::steady_clock::now();
    check();
    auto ce = std::chrono::steady_clock::now();
    f_log << "all time: " << std::chrono::duration_cast<std::chrono::nanoseconds>(ce - cs).count();
    f_log.flush();
    return 0;
}

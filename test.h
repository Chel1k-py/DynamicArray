/*Подключение логов и создания проверки CHECK для записи в логи*/

#ifndef TEST_H
#define TEST_H

#include <fstream>


extern std::ofstream f_log;

#define CHECK(cond)\
    do {\
        if (cond) {\
            f_log << "PASS " << #cond\
                  << "  (" << __FILE__ << ":" << __LINE__ << ")\n";\
            f_log.flush();\
        } else {\
            f_log << "!!!FAIL " << #cond\
                << "  (" << __FILE__ << ":" << __LINE__ << ")"\
                << "                                       <-THIS\n";\
            f_log.flush();\
            std::cerr << "!!!FAIL " << #cond\
                    << "  (" << __FILE__ << ":" << __LINE__ << ")"\
                    << "                                       <-THIS\n";\
        }\
    } while (0)

void run_test(const std::string& name, void (*fn)());

void check();

#endif


#ifndef TEST_H
#define TEST_H

#include <fstream>


extern std::ofstream g_log;

#define CHECK(cond)\
    do {\
        if (cond) {\
            g_log << "PASS " << #cond\
                  << "  (" << __FILE__ << ":" << __LINE__ << ")\n";\
            g_log.flush();\
        } else {\
            g_log << "!!!FAIL " << #cond\
                << "  (" << __FILE__ << ":" << __LINE__ << ")"\
                << "                                       <-THIS\n";\
            g_log.flush();\
            std::cerr << "!!!FAIL " << #cond\
                    << "  (" << __FILE__ << ":" << __LINE__ << ")"\
                    << "                                       <-THIS\n";\
        }\
    } while (0)

void run_test(const std::string& name, void (*fn)());

void check();

#endif


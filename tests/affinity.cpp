#ifdef __linux__
#include "../jni/src/CoreSelection.h"
#include <cassert>
#include <thread>
int main() {
    cpu_set_t allowed{}, parsed{};
    CPU_SET(1,&allowed);
    CPU_SET(5,&allowed);
    assert(parseCores("1, 5",allowed,parsed) && CPU_EQUAL(&allowed,&parsed));
    for (auto bad : {"1,", "-1", "2", "1,,5", "5x", "1024000"})
        assert(!parseCores(bad,allowed,parsed));
    assert(!sched_getaffinity(0,sizeof(allowed),&allowed));
    auto ids=coreList(allowed);
    std::istringstream input(ids.substr(0,ids.find(','))+"\n");
    auto old=std::cin.rdbuf(input.rdbuf());
    selectCores();
    std::cin.rdbuf(old);
    std::thread child([&]{
        cpu_set_t actual{};
        assert(!sched_getaffinity(0,sizeof(actual),&actual));
        assert(coreList(actual)==ids.substr(0,ids.find(',')));
    });
    child.join();
}
#else
int main() {}
#endif

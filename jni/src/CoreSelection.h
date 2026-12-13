#pragma once
#include <sched.h>
#include <cstdio>
#include <iostream>
#include <sstream>
#include <string>

inline std::string coreList(const cpu_set_t &mask) {
    std::string result;
    for (int i=0; i<CPU_SETSIZE; ++i)
        if (CPU_ISSET(i,&mask)) {
            if (!result.empty()) result += ',';
            result += std::to_string(i);
        }
    return result;
}

inline bool parseCores(const std::string &line, const cpu_set_t &allowed, cpu_set_t &mask) {
    CPU_ZERO(&mask);
    std::istringstream in(line);
    for (;;) {
        int id;
        if (!(in >> id) || id < 0 || id >= CPU_SETSIZE || !CPU_ISSET(id,&allowed))
            return false;
        CPU_SET(id,&mask);
        in >> std::ws;
        if (in.eof()) return true;
        if (in.get() != ',') return false;
    }
}

// Set the main thread before creating the backend. New pthreads inherit its mask.
inline void selectCores() {
    cpu_set_t allowed{}, selected{}, actual{};
    if (sched_getaffinity(0,sizeof(allowed),&allowed) != 0) {
        std::perror("sched_getaffinity");
        return;
    }
    std::cout << "可用 CPU 编号 [" << coreList(allowed) << "]\n";
    std::string line;
    for (;;) {
        std::cout << "输入核心编号（英文逗号分隔，回车使用全部可用核心）> " << std::flush;
        if (!std::getline(std::cin,line) || line.find_first_not_of(" \t\r")==std::string::npos) {
            selected = allowed;
            break;
        }
        if (parseCores(line,allowed,selected)) break;
        std::cerr << "请输入列表中的编号。\n";
    }
    if (sched_setaffinity(0,sizeof(selected),&selected) != 0)
        std::perror("设置 CPU 亲和性失败，继续使用系统调度");
    if (sched_getaffinity(0,sizeof(actual),&actual) == 0)
        std::cout << "绘制主线程实际可用 CPU [" << coreList(actual) << "]\n";
    else
        std::perror("sched_getaffinity");
}

#pragma once
#include <iostream>
#include "RendererMode.h"
#include <string>

inline RendererMode selectRenderer() {
    std::cout << "请选择渲染模式\n"
                 "  1. Vulkan\n"
                 "  2. OP (OpenGL ES 3)\n"
                 "  3. 强制 CPU 软件渲染\n"
                 "  0. 退出\n";
    std::string line;
    while (std::cout << "请输入编号并回车 > " << std::flush, std::getline(std::cin, line)) {
        const auto start = line.find_first_not_of(" \t\r");
        if (start != std::string::npos && start == line.find_last_not_of(" \t\r")) {
            switch (line[start]) {
                case '1': return RendererMode::Vulkan;
                case '2': return RendererMode::OpenGL;
                case '3': return RendererMode::Cpu;
                case '0': return RendererMode::Exit;
            }
        }
        std::cout << "输入无效，请输入 0 到 3 之间的数字。\n";
    }
    return RendererMode::Exit;
}

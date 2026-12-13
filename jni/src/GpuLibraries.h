#pragma once
#include "RendererMode.h"
#include <dlfcn.h>
inline void *vulkanLibrary() {
    if (lockedRenderer() != RendererMode::Vulkan) return nullptr;
    static void *handle = dlopen("libvulkan.so", RTLD_NOW | RTLD_LOCAL);
    return handle;
}

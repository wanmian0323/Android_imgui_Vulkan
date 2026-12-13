//
// Created by ITEK on 2024/2/3.
//

#include "GraphicsManager.h"
#include "VulkanGraphics.h"

#include "../RendererMode.h"

std::unique_ptr<AndroidImgui> makeOpenGL();
std::unique_ptr<AndroidImgui> makeCpu();

std::unique_ptr<AndroidImgui> GraphicsManager::getGraphicsInterface() {
    switch (lockedRenderer()) {
        case RendererMode::Cpu: return makeCpu();
        case RendererMode::OpenGL: return makeOpenGL();
        case RendererMode::Vulkan: return std::make_unique<VulkanGraphics>();
        default: return nullptr;
    }
}
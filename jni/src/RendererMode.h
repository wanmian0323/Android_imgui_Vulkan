#pragma once


// The first terminal selection is immutable for the lifetime of this process.
enum class RendererMode { Exit, Cpu, OpenGL, Vulkan };
inline RendererMode lockedRenderer(RendererMode requested = RendererMode::Exit) {
    static const RendererMode mode = requested;
    return mode;
}

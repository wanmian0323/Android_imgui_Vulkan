#pragma once
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES3/gl3.h>
#include <cstdio>
#include "GpuLibraries.h"

// No library calls during static initialization. Keep handles for window recreation.
struct AndroidGLApi {
    decltype(&::eglChooseConfig) eglChooseConfig = nullptr;
    decltype(&::eglCreateContext) eglCreateContext = nullptr;
    decltype(&::eglCreateWindowSurface) eglCreateWindowSurface = nullptr;
    decltype(&::eglDestroyContext) eglDestroyContext = nullptr;
    decltype(&::eglDestroySurface) eglDestroySurface = nullptr;
    decltype(&::eglGetConfigAttrib) eglGetConfigAttrib = nullptr;
    decltype(&::eglGetDisplay) eglGetDisplay = nullptr;
    decltype(&::eglInitialize) eglInitialize = nullptr;
    decltype(&::eglMakeCurrent) eglMakeCurrent = nullptr;
    decltype(&::eglSwapBuffers) eglSwapBuffers = nullptr;
    decltype(&::eglTerminate) eglTerminate = nullptr;
    decltype(&::glActiveTexture) glActiveTexture = nullptr;
    decltype(&::glAttachShader) glAttachShader = nullptr;
    decltype(&::glBindBuffer) glBindBuffer = nullptr;
    decltype(&::glBindSampler) glBindSampler = nullptr;
    decltype(&::glBindTexture) glBindTexture = nullptr;
    decltype(&::glBindVertexArray) glBindVertexArray = nullptr;
    decltype(&::glBlendEquation) glBlendEquation = nullptr;
    decltype(&::glBlendEquationSeparate) glBlendEquationSeparate = nullptr;
    decltype(&::glBlendFuncSeparate) glBlendFuncSeparate = nullptr;
    decltype(&::glBufferData) glBufferData = nullptr;
    decltype(&::glBufferSubData) glBufferSubData = nullptr;
    decltype(&::glClear) glClear = nullptr;
    decltype(&::glClearColor) glClearColor = nullptr;
    decltype(&::glCompileShader) glCompileShader = nullptr;
    decltype(&::glCreateProgram) glCreateProgram = nullptr;
    decltype(&::glCreateShader) glCreateShader = nullptr;
    decltype(&::glDeleteBuffers) glDeleteBuffers = nullptr;
    decltype(&::glDeleteProgram) glDeleteProgram = nullptr;
    decltype(&::glDeleteSamplers) glDeleteSamplers = nullptr;
    decltype(&::glDeleteShader) glDeleteShader = nullptr;
    decltype(&::glDeleteTextures) glDeleteTextures = nullptr;
    decltype(&::glDeleteVertexArrays) glDeleteVertexArrays = nullptr;
    decltype(&::glDetachShader) glDetachShader = nullptr;
    decltype(&::glDisable) glDisable = nullptr;
    decltype(&::glDrawElements) glDrawElements = nullptr;
    decltype(&::glEnable) glEnable = nullptr;
    decltype(&::glEnableVertexAttribArray) glEnableVertexAttribArray = nullptr;
    decltype(&::glGenBuffers) glGenBuffers = nullptr;
    decltype(&::glGenSamplers) glGenSamplers = nullptr;
    decltype(&::glGenTextures) glGenTextures = nullptr;
    decltype(&::glGenVertexArrays) glGenVertexArrays = nullptr;
    decltype(&::glGetAttribLocation) glGetAttribLocation = nullptr;
    decltype(&::glGetIntegerv) glGetIntegerv = nullptr;
    decltype(&::glGetProgramInfoLog) glGetProgramInfoLog = nullptr;
    decltype(&::glGetProgramiv) glGetProgramiv = nullptr;
    decltype(&::glGetShaderInfoLog) glGetShaderInfoLog = nullptr;
    decltype(&::glGetShaderiv) glGetShaderiv = nullptr;
    decltype(&::glGetString) glGetString = nullptr;
    decltype(&::glGetUniformLocation) glGetUniformLocation = nullptr;
    decltype(&::glIsEnabled) glIsEnabled = nullptr;
    decltype(&::glIsProgram) glIsProgram = nullptr;
    decltype(&::glLinkProgram) glLinkProgram = nullptr;
    decltype(&::glPixelStorei) glPixelStorei = nullptr;
    decltype(&::glSamplerParameteri) glSamplerParameteri = nullptr;
    decltype(&::glScissor) glScissor = nullptr;
    decltype(&::glShaderSource) glShaderSource = nullptr;
    decltype(&::glTexImage2D) glTexImage2D = nullptr;
    decltype(&::glTexParameteri) glTexParameteri = nullptr;
    decltype(&::glTexSubImage2D) glTexSubImage2D = nullptr;
    decltype(&::glUniform1i) glUniform1i = nullptr;
    decltype(&::glUniformMatrix4fv) glUniformMatrix4fv = nullptr;
    decltype(&::glUseProgram) glUseProgram = nullptr;
    decltype(&::glVertexAttribPointer) glVertexAttribPointer = nullptr;
    decltype(&::glViewport) glViewport = nullptr;
    decltype(&::glGetError) glGetError = nullptr;
    decltype(&::glGetStringi) glGetStringi = nullptr;

    template<class T>
    static bool resolve(void *library, const char *name, T &fn) {
        fn = reinterpret_cast<T>(dlsym(library, name));
        if (!fn) std::fprintf(stderr, "%s: %s\n", name, dlerror());
        return fn != nullptr;
    }

    bool load() {
        if (lockedRenderer() != RendererMode::OpenGL) return false;
        static void *egl = dlopen("libEGL.so", RTLD_NOW | RTLD_LOCAL);
        static void *gles = dlopen("libGLESv3.so", RTLD_NOW | RTLD_LOCAL);
        if (!egl || !gles) {
            std::fprintf(stderr, "OpenGL ES 3 unavailable\n");
            return false;
        }
        if (!resolve(egl, "eglChooseConfig", eglChooseConfig)) return false;
        if (!resolve(egl, "eglCreateContext", eglCreateContext)) return false;
        if (!resolve(egl, "eglCreateWindowSurface", eglCreateWindowSurface)) return false;
        if (!resolve(egl, "eglDestroyContext", eglDestroyContext)) return false;
        if (!resolve(egl, "eglDestroySurface", eglDestroySurface)) return false;
        if (!resolve(egl, "eglGetConfigAttrib", eglGetConfigAttrib)) return false;
        if (!resolve(egl, "eglGetDisplay", eglGetDisplay)) return false;
        if (!resolve(egl, "eglInitialize", eglInitialize)) return false;
        if (!resolve(egl, "eglMakeCurrent", eglMakeCurrent)) return false;
        if (!resolve(egl, "eglSwapBuffers", eglSwapBuffers)) return false;
        if (!resolve(egl, "eglTerminate", eglTerminate)) return false;
        if (!resolve(gles, "glActiveTexture", glActiveTexture)) return false;
        if (!resolve(gles, "glAttachShader", glAttachShader)) return false;
        if (!resolve(gles, "glBindBuffer", glBindBuffer)) return false;
        if (!resolve(gles, "glBindSampler", glBindSampler)) return false;
        if (!resolve(gles, "glBindTexture", glBindTexture)) return false;
        if (!resolve(gles, "glBindVertexArray", glBindVertexArray)) return false;
        if (!resolve(gles, "glBlendEquation", glBlendEquation)) return false;
        if (!resolve(gles, "glBlendEquationSeparate", glBlendEquationSeparate)) return false;
        if (!resolve(gles, "glBlendFuncSeparate", glBlendFuncSeparate)) return false;
        if (!resolve(gles, "glBufferData", glBufferData)) return false;
        if (!resolve(gles, "glBufferSubData", glBufferSubData)) return false;
        if (!resolve(gles, "glClear", glClear)) return false;
        if (!resolve(gles, "glClearColor", glClearColor)) return false;
        if (!resolve(gles, "glCompileShader", glCompileShader)) return false;
        if (!resolve(gles, "glCreateProgram", glCreateProgram)) return false;
        if (!resolve(gles, "glCreateShader", glCreateShader)) return false;
        if (!resolve(gles, "glDeleteBuffers", glDeleteBuffers)) return false;
        if (!resolve(gles, "glDeleteProgram", glDeleteProgram)) return false;
        if (!resolve(gles, "glDeleteSamplers", glDeleteSamplers)) return false;
        if (!resolve(gles, "glDeleteShader", glDeleteShader)) return false;
        if (!resolve(gles, "glDeleteTextures", glDeleteTextures)) return false;
        if (!resolve(gles, "glDeleteVertexArrays", glDeleteVertexArrays)) return false;
        if (!resolve(gles, "glDetachShader", glDetachShader)) return false;
        if (!resolve(gles, "glDisable", glDisable)) return false;
        if (!resolve(gles, "glDrawElements", glDrawElements)) return false;
        if (!resolve(gles, "glEnable", glEnable)) return false;
        if (!resolve(gles, "glEnableVertexAttribArray", glEnableVertexAttribArray)) return false;
        if (!resolve(gles, "glGenBuffers", glGenBuffers)) return false;
        if (!resolve(gles, "glGenSamplers", glGenSamplers)) return false;
        if (!resolve(gles, "glGenTextures", glGenTextures)) return false;
        if (!resolve(gles, "glGenVertexArrays", glGenVertexArrays)) return false;
        if (!resolve(gles, "glGetAttribLocation", glGetAttribLocation)) return false;
        if (!resolve(gles, "glGetIntegerv", glGetIntegerv)) return false;
        if (!resolve(gles, "glGetProgramInfoLog", glGetProgramInfoLog)) return false;
        if (!resolve(gles, "glGetProgramiv", glGetProgramiv)) return false;
        if (!resolve(gles, "glGetShaderInfoLog", glGetShaderInfoLog)) return false;
        if (!resolve(gles, "glGetShaderiv", glGetShaderiv)) return false;
        if (!resolve(gles, "glGetString", glGetString)) return false;
        if (!resolve(gles, "glGetUniformLocation", glGetUniformLocation)) return false;
        if (!resolve(gles, "glIsEnabled", glIsEnabled)) return false;
        if (!resolve(gles, "glIsProgram", glIsProgram)) return false;
        if (!resolve(gles, "glLinkProgram", glLinkProgram)) return false;
        if (!resolve(gles, "glPixelStorei", glPixelStorei)) return false;
        if (!resolve(gles, "glSamplerParameteri", glSamplerParameteri)) return false;
        if (!resolve(gles, "glScissor", glScissor)) return false;
        if (!resolve(gles, "glShaderSource", glShaderSource)) return false;
        if (!resolve(gles, "glTexImage2D", glTexImage2D)) return false;
        if (!resolve(gles, "glTexParameteri", glTexParameteri)) return false;
        if (!resolve(gles, "glTexSubImage2D", glTexSubImage2D)) return false;
        if (!resolve(gles, "glUniform1i", glUniform1i)) return false;
        if (!resolve(gles, "glUniformMatrix4fv", glUniformMatrix4fv)) return false;
        if (!resolve(gles, "glUseProgram", glUseProgram)) return false;
        if (!resolve(gles, "glVertexAttribPointer", glVertexAttribPointer)) return false;
        if (!resolve(gles, "glViewport", glViewport)) return false;
        if (!resolve(gles, "glGetError", glGetError)) return false;
        if (!resolve(gles, "glGetStringi", glGetStringi)) return false;
        return true;
    }
};
inline AndroidGLApi glApi{};

// Route both the ImGui backend and the window renderer through the same table.
#define eglChooseConfig glApi.eglChooseConfig
#define eglCreateContext glApi.eglCreateContext
#define eglCreateWindowSurface glApi.eglCreateWindowSurface
#define eglDestroyContext glApi.eglDestroyContext
#define eglDestroySurface glApi.eglDestroySurface
#define eglGetConfigAttrib glApi.eglGetConfigAttrib
#define eglGetDisplay glApi.eglGetDisplay
#define eglInitialize glApi.eglInitialize
#define eglMakeCurrent glApi.eglMakeCurrent
#define eglSwapBuffers glApi.eglSwapBuffers
#define eglTerminate glApi.eglTerminate
#define glActiveTexture glApi.glActiveTexture
#define glAttachShader glApi.glAttachShader
#define glBindBuffer glApi.glBindBuffer
#define glBindSampler glApi.glBindSampler
#define glBindTexture glApi.glBindTexture
#define glBindVertexArray glApi.glBindVertexArray
#define glBlendEquation glApi.glBlendEquation
#define glBlendEquationSeparate glApi.glBlendEquationSeparate
#define glBlendFuncSeparate glApi.glBlendFuncSeparate
#define glBufferData glApi.glBufferData
#define glBufferSubData glApi.glBufferSubData
#define glClear glApi.glClear
#define glClearColor glApi.glClearColor
#define glCompileShader glApi.glCompileShader
#define glCreateProgram glApi.glCreateProgram
#define glCreateShader glApi.glCreateShader
#define glDeleteBuffers glApi.glDeleteBuffers
#define glDeleteProgram glApi.glDeleteProgram
#define glDeleteSamplers glApi.glDeleteSamplers
#define glDeleteShader glApi.glDeleteShader
#define glDeleteTextures glApi.glDeleteTextures
#define glDeleteVertexArrays glApi.glDeleteVertexArrays
#define glDetachShader glApi.glDetachShader
#define glDisable glApi.glDisable
#define glDrawElements glApi.glDrawElements
#define glEnable glApi.glEnable
#define glEnableVertexAttribArray glApi.glEnableVertexAttribArray
#define glGenBuffers glApi.glGenBuffers
#define glGenSamplers glApi.glGenSamplers
#define glGenTextures glApi.glGenTextures
#define glGenVertexArrays glApi.glGenVertexArrays
#define glGetAttribLocation glApi.glGetAttribLocation
#define glGetIntegerv glApi.glGetIntegerv
#define glGetProgramInfoLog glApi.glGetProgramInfoLog
#define glGetProgramiv glApi.glGetProgramiv
#define glGetShaderInfoLog glApi.glGetShaderInfoLog
#define glGetShaderiv glApi.glGetShaderiv
#define glGetString glApi.glGetString
#define glGetUniformLocation glApi.glGetUniformLocation
#define glIsEnabled glApi.glIsEnabled
#define glIsProgram glApi.glIsProgram
#define glLinkProgram glApi.glLinkProgram
#define glPixelStorei glApi.glPixelStorei
#define glSamplerParameteri glApi.glSamplerParameteri
#define glScissor glApi.glScissor
#define glShaderSource glApi.glShaderSource
#define glTexImage2D glApi.glTexImage2D
#define glTexParameteri glApi.glTexParameteri
#define glTexSubImage2D glApi.glTexSubImage2D
#define glUniform1i glApi.glUniform1i
#define glUniformMatrix4fv glApi.glUniformMatrix4fv
#define glUseProgram glApi.glUseProgram
#define glVertexAttribPointer glApi.glVertexAttribPointer
#define glViewport glApi.glViewport
#define glGetError glApi.glGetError
#define glGetStringi glApi.glGetStringi

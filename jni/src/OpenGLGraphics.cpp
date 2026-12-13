#include "AndroidImgui.h"
#include "imgui.h"
#include "imgui_impl_opengl3.h"
#include "AndroidGLApi.h"
#include <android/native_window.h>
#include <cstring>

class OpenGLGraphics final : public AndroidImgui {
    EGLDisplay display = EGL_NO_DISPLAY;
    EGLContext context = EGL_NO_CONTEXT;
    EGLSurface surface = EGL_NO_SURFACE;

    bool Create() override {
        strcpy(RenderName, "OpenGL ES 3");
        if (!glApi.load()) return false;
        display = eglGetDisplay(EGL_DEFAULT_DISPLAY);
        if (!eglInitialize(display, nullptr, nullptr)) return false;
        const EGLint attrs[] = {EGL_SURFACE_TYPE, EGL_WINDOW_BIT, EGL_RENDERABLE_TYPE,
            EGL_OPENGL_ES3_BIT_KHR, EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8,
            EGL_BLUE_SIZE, 8, EGL_ALPHA_SIZE, 8, EGL_NONE};
        EGLConfig config;
        EGLint count, format;
        if (!eglChooseConfig(display, attrs, &config, 1, &count) || !count ||
            !eglGetConfigAttrib(display, config, EGL_NATIVE_VISUAL_ID, &format) ||
            ANativeWindow_setBuffersGeometry(m_Window, 0, 0, format)) return false;
        const EGLint version[] = {EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE};
        context = eglCreateContext(display, config, EGL_NO_CONTEXT, version);
        if (!context) return false;
        surface = eglCreateWindowSurface(display, config, m_Window, nullptr);
        return surface && eglMakeCurrent(display, surface, surface, context);
    }
    void Setup() override { ImGui_ImplOpenGL3_Init("#version 300 es"); }
    void PrepareFrame(bool) override { ImGui_ImplOpenGL3_NewFrame(); }
    void Render(ImDrawData *data) override {
        glClearColor(0, 0, 0, 0);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(data);
        eglSwapBuffers(display, surface);
    }
    void PrepareShutdown() override { ImGui_ImplOpenGL3_Shutdown(); }
    void Cleanup() override {
        if (!display) return;
        eglMakeCurrent(display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
        if (surface) eglDestroySurface(display, surface);
        if (context) eglDestroyContext(display, context);
        eglTerminate(display);
        surface = EGL_NO_SURFACE;
        context = EGL_NO_CONTEXT;
        display = EGL_NO_DISPLAY;
    }
    BaseTexData *LoadTexture(BaseTexData *info, void *pixels) override {
        GLuint id;
        glGenTextures(1, &id);
        glBindTexture(GL_TEXTURE_2D, id);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, info->Width, info->Height, 0,
                     GL_RGBA, GL_UNSIGNED_BYTE, pixels);
        auto *tex = new BaseTexData(*info);
        tex->DS = reinterpret_cast<void *>(uintptr_t(id));
        return tex;
    }
    void RemoveTexture(BaseTexData *tex) override {
        GLuint id = reinterpret_cast<uintptr_t>(tex->DS);
        glDeleteTextures(1, &id);
        delete tex;
    }
};

std::unique_ptr<AndroidImgui> makeOpenGL() { return std::make_unique<OpenGLGraphics>(); }

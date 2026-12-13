LOCAL_PATH := $(call my-dir)
core_includes := $(LOCAL_PATH)/include $(LOCAL_PATH)/include/Android_draw $(LOCAL_PATH)/include/ImGui $(LOCAL_PATH)/include/Vulkan
core_flags := -std=c++17 -fvisibility=hidden -DIMGUI_DISABLE_DEBUG_TOOLS

include $(CLEAR_VARS)
LOCAL_MODULE := ImGuiCore
LOCAL_C_INCLUDES := $(core_includes)
LOCAL_CPPFLAGS := $(core_flags)
LOCAL_ASFLAGS := -I$(LOCAL_PATH)/include
LOCAL_SRC_FILES += src/Android_draw/draw_Gui.cpp
LOCAL_SRC_FILES += src/ImGui/TouchHelperA.cpp
LOCAL_SRC_FILES += src/ImGui/AndroidImgui.cpp
LOCAL_SRC_FILES += src/ImGui/my_imgui_impl_android.cpp
LOCAL_SRC_FILES += src/ImGui/stb_image.cpp
LOCAL_SRC_FILES += src/ImGui/imgui.cpp
LOCAL_SRC_FILES += src/ImGui/imgui_draw.cpp
LOCAL_SRC_FILES += src/ImGui/imgui_tables.cpp
LOCAL_SRC_FILES += src/ImGui/imgui_widgets.cpp
LOCAL_SRC_FILES += src/ImGui/embedded_assets.S
include $(BUILD_STATIC_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := Android_imgui_Vulkan.rc
LOCAL_C_INCLUDES := $(core_includes)
LOCAL_CPPFLAGS := $(core_flags) -DVK_USE_PLATFORM_ANDROID_KHR -DIMGUI_IMPL_VULKAN_NO_PROTOTYPES
LOCAL_SRC_FILES := src/main.cpp src/CpuGraphics.cpp
LOCAL_SRC_FILES += src/OpenGLGraphics.cpp
LOCAL_SRC_FILES += src/ImGui/imgui_impl_opengl3.cpp
LOCAL_SRC_FILES += src/Vulkan/GraphicsManager.cpp
LOCAL_SRC_FILES += src/Vulkan/VulkanGraphics.cpp
LOCAL_SRC_FILES += src/Vulkan/vulkan_wrapper.cpp
LOCAL_SRC_FILES += src/ImGui/imgui_impl_vulkan.cpp
LOCAL_STATIC_LIBRARIES := ImGuiCore
LOCAL_LDLIBS := -llog -landroid -ldl
include $(BUILD_EXECUTABLE)

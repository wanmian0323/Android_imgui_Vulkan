#include <android/log.h>

#include "draw.h"    //绘制套
#include "AndroidImgui.h"     //创建绘制套
#include "GraphicsManager.h"
#include "RendererMenu.h"
#include "CoreSelection.h"

int main() {
    const auto mode = lockedRenderer(selectRenderer());
    if (mode == RendererMode::Exit) return 0;
    selectCores();
    ::graphics = GraphicsManager::getGraphicsInterface();
    if (!graphics) return 1;

    //获取屏幕信息    
    ::screen_config(); 
    
    ::native_window_screen_x = ::displayInfo.width;
    ::native_window_screen_y = ::displayInfo.height;
    ::abs_ScreenX = ::displayInfo.width;
    ::abs_ScreenY = ::displayInfo.height;

    if (::native_window_screen_x <= 0 || ::native_window_screen_y <= 0) {
        __android_log_print(ANDROID_LOG_ERROR, "ImGui", "[-] 获取屏幕尺寸失败，退出");
        return 1;
    }

    ::window = android::ANativeWindowCreator::Create("test", native_window_screen_x, native_window_screen_y, permeate_record);
    if (::window == nullptr) {
        __android_log_print(ANDROID_LOG_ERROR, "ImGui", "[-] 创建 Surface 失败，退出");
        return 1;
    }
    if (!graphics->Init_Render(window, native_window_screen_x, native_window_screen_y)) {
        android::ANativeWindowCreator::Destroy(window);
        android::ANativeWindowCreator::Cleanup();
        return 1;
    }
    
    // 被动监听物理触摸，不使用 EVIOCGRAB 独占设备，底层应用可直接收到原始触摸事件。
    Touch::Init({(float)::abs_ScreenX, (float)::abs_ScreenY}, true);
    Touch::setOrientation(displayInfo.orientation);

    
    ::init_My_drawdata(); //初始化绘制数据
    static bool flag = true;
    while (flag && drawBegin()) {
        Touch::UpdateImGuiInput();
        graphics->NewFrame(true);
        
        Layout_tick_UI(&flag);

        graphics->EndFrame();        
    }
    
    Touch::Close();
    release_My_drawdata();
    graphics->Shutdown();
    if (window) android::ANativeWindowCreator::Destroy(::window);
    android::ANativeWindowCreator::Cleanup();
    return 0;
}

# Android ImGui · Vulkan / OpenGL ES 3 / 多核 CPU

基于 Android NDK 和原版 Dear ImGui 的原生绘图示例。一个 arm64 可执行文件包含三种渲染后端，支持触摸输入、中文字体、图片、GIF 和屏幕旋转。

在交互式终端运行 `./Android_imgui_Vulkan.rc`，输入编号后按回车。重启程序可重新选择。

| 编号 | 渲染方式 | 工作方式 |
| --- | --- | --- |
| 1 | Vulkan | 按需加载 Vulkan 驱动 |
| 2 | OpenGL ES 3 | 按需加载 EGL 和 GLESv3，使用 Dear ImGui v1.92.8 的 OpenGL 后端 |
| 3 | 强制 CPU | 软件光栅化，直接写入 Android 窗口缓冲区，不回退到 GPU |
| 0 | 退出 | 不创建窗口 |

### 三种渲染模式的核心绑定

选完渲染模式后，终端会显示当前允许使用的 CPU 编号。按回车使用全部可用核心，或输入列表中的编号，例如 `4,5,6,7`。程序会回读并显示实际生效的范围。设置失败时继续使用系统调度。

主线程在创建后端之前设置 CPU 亲和性，新建线程默认继承这个范围。Android 决定各线程在哪个允许的核心上执行。Vulkan 和 OpenGL ES 的设置作用于 CPU 侧工作，无法指定 GPU 核心，也不保证驱动线程保持该设置。单个线程同一时刻只能在一个核心上运行。

### GitHub Actions 在线编译

1. 打开 [Android NDK 工作流](https://github.com/wanmian0323/Android_imgui_Vulkan/actions/workflows/android.yml)，点击 **Run workflow**，选择分支并运行。推送到 main 或提交 PR 也会触发构建。
2. 打开成功的运行记录，在 **Artifacts** 下载 **Android-imgui-arm64-v8a**。下载需要登录 GitHub。
3. 解压后得到 `Android_imgui_Vulkan.rc` 和 `SHA256SUMS`。可在解压目录运行 `sha256sum -c SHA256SUMS` 校验，然后按下文 ADB 步骤上传并授予执行权限。

工作流在 Ubuntu 上运行 CPU 像素对照和线程亲和性测试，再使用 NDK 27.0.12077973 构建 arm64-v8a。

### 多核 CPU 绘制

启动 CPU 后端时，程序读取当前线程的 CPU 亲和性掩码，查询失败时使用系统报告的硬件并发数。界面显示的 `CPU 8T/8C` 表示最多 8 个绘制线程和 8 个可用逻辑 CPU。线程由 Android 在所选核心范围内调度。线程总数包含主线程，上限为 8。

主线程生成 ImGui 绘制命令。较大的更新区域按行分块，空闲线程领取下一块，各块按原始顺序处理透明混合。全部完成后主线程提交画面。小于 65536 像素、高度不足 64 行或包含自定义回调的帧由主线程处理。

CPU 模式使用 Alpha8 字体图集和矩形快速填充，根据新旧绘制范围申请局部更新。程序不会主动加载 GPU 渲染库，Android 窗口服务的间接依赖和最终合成方式取决于设备。

如有侵权 请联系2010362008@qq.com
[q群](https://qun.qq.com/universal-share/share?ac=1&authKey=9ZUuM1MRQ%2BXuVah0FE%2FEMeovEj%2FBlr4iINJqlLz9adp2mdM5ShnV2FwFIOvnlG%2Fa&busi_data=eyJncm91cENvZGUiOiIxMTA1MzQ0NzA3IiwidG9rZW4iOiJNZXRQdi94dnc3UkNMMWs3dEZNNW5DbXpSQWUyK1FaUFZVcjNBTEZxcC9zaWEwaGdRbktGUDY5YVk4RlZPK1VPIiwidWluIjoiMjAxMDM2MjAwOCJ9&data=odFAPYLlHQIp07X7V_hh2MGleYPxyWZbWssULFpvH3p_bgC-q6cU_drPE-I6H9Zy0WU35GjnrnAzZwG1i7lsig&svctype=4&tempid=h5_group_info)

如有侵权 请联系2010362008@qq.com
[q群](https://qun.qq.com/universal-share/share?ac=1&authKey=9ZUuM1MRQ%2BXuVah0FE%2FEMeovEj%2FBlr4iINJqlLz9adp2mdM5ShnV2FwFIOvnlG%2Fa&busi_data=eyJncm91cENvZGUiOiIxMTA1MzQ0NzA3IiwidG9rZW4iOiJNZXRQdi94dnc3UkNMMWs3dEZNNW5DbXpSQWUyK1FaUFZVcjNBTEZxcC9zaWEwaGdRbktGUDY5YVk4RlZPK1VPIiwidWluIjoiMjAxMDM2MjAwOCJ9&data=odFAPYLlHQIp07X7V_hh2MGleYPxyWZbWssULFpvH3p_bgC-q6cU_drPE-I6H9Zy0WU35GjnrnAzZwG1i7lsig&svctype=4&tempid=h5_group_info)

> [!IMPORTANT]
> 这是 NDK 原生可执行项目，不是 Gradle/Android Studio APK 工程。当前构建脚本会生成 `libs/arm64-v8a/Android_imgui_Vulkan.rc`，运行时通常需要 root 权限才能访问 SurfaceFlinger 相关接口、`/dev/input` 和 `/dev/uinput`。

![Android](https://img.shields.io/badge/Android-9%2B-3DDC84?logo=android&logoColor=white)
![Vulkan](https://img.shields.io/badge/Renderer-Vulkan-AC162C?logo=vulkan&logoColor=white)
![C%2B%2B](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![ABI](https://img.shields.io/badge/ABI-arm64--v8a-444444)
![License](https://img.shields.io/badge/license-non--commercial-red)

> [!WARNING]
> 本项目仅允许个人、学习、教育、学术研究和其他非商业用途。销售、收费服务、广告或订阅变现、企业内部商业使用，以及任何直接或间接营利用途均被禁止；商业使用必须事先取得版权所有者的书面授权。完整条款见 [LICENSE](LICENSE)。

## 功能概览

- 使用 `VulkanGraphics` 初始化 Vulkan instance、physical device、logical device、swapchain、render pass 和 framebuffer。
- 通过 `imgui_impl_vulkan` 将 Dear ImGui 绘制命令提交到 Vulkan command buffer。
- 通过 `ANativeWindowCreator` 动态解析 `libgui.so`/`libutils.so` 的符号，并创建独立 Surface。
- 按 Android 系统版本选择 SurfaceComposer 兼容符号，覆盖 Android 8 到 17（8、9、10、11、12~13、14~16、17 各一套）。
- 默认被动监听 `/dev/input/event*`，不加 `EVIOCGRAB` 独占设备，底层应用仍能收到原始触摸事件；切到注入模式时通过 `/dev/uinput` 创建虚拟触摸设备。
- 处理屏幕旋转、窗口尺寸变化和 swapchain 重建。
- 内置中文黑体、Font Awesome 图标字体和 JPEG 图片资源。
- 支持从文件、内存和 GIF 内存数据加载纹理。
- 示例资源 `heiti.ttf`、`picture.jpg` 和 `congyv.gif` 通过 `embedded_assets.S` 使用 `.incbin` 编译进可执行文件，运行时全部从内存加载，不读取外部资源文件。
- 示例 UI 保留渲染接口与 GUI 版本信息，提供无图标的穿透开关、独立的图片/GIF 绘制控件，以及 60~185 FPS 的 GUI 帧率调节。
- 过录制开关打开时会隐藏已建立的镜像层并停止新建，避免画面被投到副屏 layer stack 上。
- ImGui 窗口不绘制边框，叠加层只保留窗口自身内容。

## 工作原理

~~~mermaid
flowchart LR
    entry[main.cpp] --> display[DisplayInfo]
    entry --> surface[ANativeWindowCreator]
    surface --> composer[SurfaceComposer / libgui]
    entry --> manager[GraphicsManager]
    manager --> cpu[CPU RasterPool]
    manager --> gl[OpenGL ES 3]
    cpu --> surface
    gl --> surface
    manager --> vk[VulkanGraphics]
    vk --> vulkan[Android Vulkan driver]
    imgui[Dear ImGui] --> manager
    touch[TouchHelperA] --> input[/dev/input + /dev/uinput]
    touch --> io[ImGuiIO]
    ui[draw_Gui.cpp] --> imgui
    io --> imgui
    vk --> surface
~~~

启动后的主循环位于 `jni/src/main.cpp`：

1. 读取屏幕尺寸和旋转方向。
2. 创建 `ANativeWindow` 并初始化所选渲染器。
3. 创建 ImGui context、Android 输入后端和字体/纹理资源。
4. 每帧执行 `drawBegin()`、`NewFrame(true)`、`Layout_tick_UI()`、`EndFrame()`；`drawBegin()` 返回 false（Surface 重建失败）时退出主循环。
5. 退出时销毁纹理、ImGui context、渲染资源和 Surface，并调用 `ANativeWindowCreator::Cleanup()` 兜底清理派生 Surface。

## 环境要求

| 组件 | 要求 |
| --- | --- |
| Android NDK | 已用 `27.0.12077973`（NDK r27）验证编译 |
| 编译器 | NDK Clang，C++17 |
| ABI | `arm64-v8a` |
| Android API | `APP_PLATFORM := android-22`；SurfaceComposer 运行时适配 Android 9+ |
| GPU | 按所选后端提供 Vulkan 或 OpenGL ES 3 驱动，CPU 绘制无需这两种驱动接口 |
| 运行权限 | 当前 Surface 和触摸实现通常需要 root/shell 特权 |
| 工具 | `ndk-build`、`adb`、PowerShell 或 Bash |

## 快速开始

### Windows PowerShell

在项目根目录执行：

~~~powershell
$env:ANDROID_NDK_HOME = "D:\Android\Sdk\ndk\27.0.12077973"
& "$env:ANDROID_NDK_HOME\ndk-build.cmd" -j4
~~~

构建成功后，产物位于：

~~~text
libs/arm64-v8a/Android_imgui_Vulkan.rc
~~~

推送到已连接的 Android 设备：

~~~powershell
adb devices
adb push .\libs\arm64-v8a\Android_imgui_Vulkan.rc /data/local/tmp/
adb shell chmod 755 /data/local/tmp/Android_imgui_Vulkan.rc
adb push libs/arm64-v8a/Android_imgui_GPU.rc /data/local/tmp/
adb shell -t su -c '/data/local/tmp/Android_imgui_Vulkan.rc'
~~~

另开终端观察日志：

~~~powershell
adb logcat -s ImGui Vulkan AndroidRuntime
~~~

### Linux/macOS

~~~bash
export ANDROID_NDK_HOME="$ANDROID_HOME/ndk/27.0.12077973"
"$ANDROID_NDK_HOME/ndk-build" -j4
adb push libs/arm64-v8a/Android_imgui_Vulkan.rc /data/local/tmp/
adb shell chmod 755 /data/local/tmp/Android_imgui_Vulkan.rc
adb push libs/arm64-v8a/Android_imgui_GPU.rc /data/local/tmp/
adb shell -t su -c '/data/local/tmp/Android_imgui_Vulkan.rc'
~~~

## 构建配置

构建入口是 `jni/Android.mk`，全局 NDK 配置位于 `jni/Application.mk`。

| 配置 | 当前值 | 作用 |
| --- | --- | --- |
| `LOCAL_MODULE` | `Android_imgui_Vulkan.rc` | 输出可执行文件名 |
| `APP_ABI` | `arm64-v8a` | 目标 CPU 架构 |
| `APP_PLATFORM` | `android-22` | NDK 编译 API level |
| `APP_STL` | `c++_static` | 静态链接 C++ STL |
| `APP_OPTIM` | `release` | 默认 Release 优化 |
| `LOCAL_CPPFLAGS` | `-std=c++17` | 使用 C++17 |
| `VK_USE_PLATFORM_ANDROID_KHR` | 已启用 | 启用 Android Vulkan surface 扩展 |
| `IMGUI_IMPL_VULKAN_NO_PROTOTYPES` | 已启用 | 运行时加载 Vulkan 函数 |
| `IMGUI_DISABLE_DEBUG_TOOLS` | 已启用 | 关闭 ImGui Debug Tools |

### Debug 构建

~~~powershell
& "$env:ANDROID_NDK_HOME\ndk-build.cmd" -j4 NDK_DEBUG=1 V=1
~~~

### 清理构建目录

~~~powershell
& "$env:ANDROID_NDK_HOME\ndk-build.cmd" clean
~~~

## 目录结构

~~~text
.
├── LICENSE
├── README.md
└── jni
    ├── Android.mk                    # NDK 模块、编译选项和源文件清单
    ├── Application.mk                # ABI、API level 和 STL 配置
    ├── include
    │   ├── Android_draw              # 绘制入口和 UI 声明
    │   ├── ImGui                     # Dear ImGui、Android backend、触摸和内置资源接口
    │   ├── 素材                      # heiti.ttf、picture.jpg 和 congyv.gif
    │   └── Vulkan                    # Vulkan 图形抽象、函数加载和 Surface 封装
    └── src
        ├── main.cpp                  # 程序入口和主循环
        ├── Android_draw              # 示例 UI 绘制实现
        ├── ImGui                     # Dear ImGui、Android backend、触摸、纹理和资源嵌入实现
        └── Vulkan                    # Vulkan 初始化、渲染、纹理和清理
~~~

`jni/include/素材/` 中的三个资源文件为：

- `heiti.ttf`：中文默认字体，使用 `ImGui::AddFontFromMemoryTTF()`。
- `picture.jpg`：示例图片，使用 `LoadTextureFromMemory()`。
- `congyv.gif`：示例动画，使用 `LoadTextureFromMemory_gif()`，按 GIF 帧延迟循环播放。

`jni/src/ImGui/embedded_assets.S` 将上述文件放入 ELF 的只读数据段，`embedded_assets.h` 提供起止地址和长度接口。

## 二次开发

### 修改示例 UI

业务 UI 入口是 `jni/src/Android_draw/draw_Gui.cpp` 中的 `Layout_tick_UI()`。不要修改 Vulkan 提交逻辑即可替换示例控件：

~~~cpp
void Layout_tick_UI(bool *main_thread_flag) {
    ImGui::Begin("My Window", main_thread_flag);
    ImGui::Text("Hello from Android ImGui");
    ImGui::Checkbox("Enable feature", &feature_enabled);
    ImGui::End();
}
~~~

主循环的渲染顺序保持如下：

~~~cpp
while (flag && drawBegin()) {
    Touch::UpdateImGuiInput();
    graphics->NewFrame(true);
    Layout_tick_UI(&flag);
    graphics->EndFrame();
}
~~~

### 加载纹理

`AndroidImgui` 提供文件和内存两种常用入口，返回的 `TextureInfo.DS` 可直接传给 `ImGui::Image()`：

~~~cpp
TextureInfo texture = graphics->LoadTextureFromMemory(image_data, image_size);
ImGui::Image(texture.DS, ImVec2(static_cast<float>(texture.w),
                                static_cast<float>(texture.h)));
~~~

PNG/JPEG 解码由内置 `stb_image` 完成；GIF 使用 `LoadTextureFromMemory_gif()`，每个动画帧会创建对应后端的纹理。

### 调整触摸模式

`jni/src/main.cpp` 当前使用：

~~~cpp
Touch::Init({static_cast<float>(abs_ScreenX),
             static_cast<float>(abs_ScreenY)}, true);
~~~

第二个参数为 `true` 时只被动监听物理触摸、不使用 `EVIOCGRAB` 独占设备；置 `false` 则切换到 `/dev/uinput` 注入模式。旋转变化由 `Touch::setOrientation(displayInfo.orientation)` 同步到触摸坐标转换。

## 运行时兼容性

- `ANativeWindowCreator` 通过 `dlopen()`/`dlsym()` 访问 `/system/lib64/libgui.so` 和 `/system/lib64/libutils.so`，依赖 Android 内部符号，厂商 ROM 改名或裁剪符号时可能创建 Surface 失败。
- 代码按 `ro.build.version.release` 选择符号表；实际可用性仍取决于设备 Android 版本、厂商实现和进程权限。
- `skipScreenshot`/穿透开关会重新创建窗口，并尝试恢复之前的 ImGui 窗口位置和尺寸。
- Vulkan swapchain 在窗口尺寸或旋转变化后重建；当前实现会等待约 500 ms 以避开屏幕切换瞬间的无效尺寸。
- 当前 `Application.mk` 只构建 `arm64-v8a`，32 位设备不会生成可运行产物。
- 工程没有 Java/Kotlin Activity、Manifest 或 APK 打包层；需要由外部脚本、adb、root shell 或宿主应用负责启动。

## 故障排查

### 构建时报找不到 `ndk-build`

确认 `ANDROID_NDK_HOME` 指向 NDK 根目录，而不是 `build/` 子目录：

~~~powershell
Test-Path "$env:ANDROID_NDK_HOME\ndk-build.cmd"
~~~

### 启动后提示 Vulkan 不可用

~~~powershell
adb shell getprop ro.hardware.vulkan
adb shell dumpsys SurfaceFlinger | Select-String Vulkan
adb logcat -s ImGui Vulkan
~~~

确认设备有 Vulkan 驱动，并且进程可以加载 `libvulkan.so`。

### Surface 创建失败或直接退出

检查设备版本和权限：

~~~powershell
adb shell getprop ro.build.version.release
adb shell su -c 'ls -l /system/lib64/libgui.so /system/lib64/libutils.so'
adb logcat -s ImGui AndroidRuntime
~~~

如果 ROM 没有当前代码需要的内部符号，需要在 `jni/include/ImGui/ANativeWindowCreator.h` 的 `patchesTable` 中为该 ROM 增加对应 mangled symbol，并重新编译。

### 触摸没有响应

~~~powershell
adb shell su -c 'ls -l /dev/input/event* /dev/uinput'
adb shell su -c 'getevent -lp'
~~~

确认进程具备读取输入设备、创建 uinput 设备以及执行 `EVIOCGRAB` 的权限。某些设备的输入节点权限由厂商策略额外限制。

### 画面空白或旋转后错位

先确认 `DisplayInfo.width/height/orientation` 日志，再检查 swapchain 重建日志。窗口尺寸发生变化时，`VulkanGraphics::PrepareFrame()` 会重建 swapchain；如果设备切屏速度较慢，可调整其中的等待时间。

## 依赖与致谢

- [Dear ImGui](https://github.com/ocornut/imgui)：核心 UI、Vulkan backend 和 Android 输入接口基础。
- [stb_image](https://github.com/nothings/stb)：PNG/JPEG/GIF 解码。
- [Font Awesome](https://fontawesome.com/)：内置图标字体。
- Android NDK / Vulkan Android WSI：原生构建、Surface 和 GPU 渲染能力。

Dear ImGui、stb_image 和 Font Awesome 的许可条款请以各自上游文件和官方仓库为准。项目原创部分使用自定义非商业许可证，第三方组件仍适用其各自的版权与许可条款。

## 当前验证记录

在 Windows 环境使用 NDK `27.0.12077973` 执行：

~~~powershell
& "D:\Android\Sdk\ndk\27.0.12077973\ndk-build.cmd" -j4
~~~

已验证 `arm64-v8a` 全量 C/C++ 编译、链接和安装步骤通过，产物为 `libs/arm64-v8a/Android_imgui_Vulkan.rc`。物理设备上的 Surface、Vulkan 驱动和触摸行为取决于具体 ROM/权限，需要按上面的 adb 命令进行设备侧验证。

## License

本项目原创部分采用 [Android_imgui_Vulkan Non-Commercial License v1.0](LICENSE)：

- 允许个人使用、学习、教育、学术研究、评估和其他严格非商业用途。
- 允许在保留许可证、版权声明和修改说明的前提下，为上述用途复制、修改和再分发。
- 禁止销售、付费授权、收费服务、客户交付、SaaS、广告或订阅变现、企业内部商业使用，以及其他直接或间接营利用途。
- 商业使用必须事先取得版权所有者的单独书面授权。

本许可仅覆盖 `wanmian0323` 拥有版权的项目原创部分。Dear ImGui、stb_image、Font Awesome、Android SDK/NDK 及其他第三方内容继续遵循其各自的许可证。

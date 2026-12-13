#include "AndroidImgui.h"
#include "CpuRaster.h"
#include "RasterPool.h"
#include <android/native_window.h>
#include <cstring>
#include <cstdio>

class CpuGraphics final : public AndroidImgui {
    struct Texture : BaseTexData {
        cpu::Image image;
        std::vector<unsigned char> storage;
    };

    cpu::RasterPool pool;
    ARect previous{};
    bool firstFrame = true;

    bool Create() override {
        firstFrame = true;
        previous = {};
        std::snprintf(RenderName,sizeof(RenderName),"CPU %dT/%dC",pool.threads(),pool.available);
        return ANativeWindow_setBuffersGeometry(m_Window, 0, 0, WINDOW_FORMAT_RGBA_8888) == 0;
    }
    void Setup() override {
        auto &io = ImGui::GetIO();
        io.Fonts->TexDesiredFormat = ImTextureFormat_Alpha8;
        io.BackendRendererName = "cpu";
        io.BackendFlags |= ImGuiBackendFlags_RendererHasTextures | ImGuiBackendFlags_RendererHasVtxOffset;
    }
    void PrepareFrame(bool) override {}
    void Cleanup() override {}

    static void release(ImTextureData *tex) {
        delete static_cast<cpu::Image *>(tex->BackendUserData);
        tex->BackendUserData = nullptr;
        tex->SetTexID(ImTextureID_Invalid);
        tex->SetStatus(ImTextureStatus_Destroyed);
    }
    void PrepareShutdown() override {
        for (auto *tex : ImGui::GetPlatformIO().Textures)
            if (tex->BackendUserData) release(tex);
    }
    void Render(ImDrawData *data) override {
        // ImGui owns the atlas pixels and updates them in place.
        if (data->Textures) for (auto *tex : *data->Textures) {
            if (tex->Status == ImTextureStatus_WantDestroy) {
                release(tex);
            } else if (tex->Status == ImTextureStatus_WantCreate ||
                       tex->Status == ImTextureStatus_WantUpdates) {
                if (!tex->BackendUserData) tex->BackendUserData = new cpu::Image;
                auto *image = static_cast<cpu::Image *>(tex->BackendUserData);
                *image = {tex->Width, tex->Height, tex->Pixels, tex->Format == ImTextureFormat_Alpha8};
                tex->SetTexID(reinterpret_cast<uintptr_t>(image));
                tex->SetStatus(ImTextureStatus_OK);
            }
        }
        auto X = [&](float x){ return (x-data->DisplayPos.x)*data->FramebufferScale.x; };
        auto Y = [&](float y){ return (y-data->DisplayPos.y)*data->FramebufferScale.y; };

        // Include the old bounds so moving or closing a window erases its old pixels.
        const ARect full{0,0,int(m_Width),int(m_Height)};
        bool callbacks = false;
        ARect current{full.right,full.bottom,0,0};
        for (auto *list : data->CmdLists) {
            for (const auto &v : list->VtxBuffer) {
                float x = X(v.pos.x), y = Y(v.pos.y);
                current.left = std::min(current.left,int(std::floor(x)));
                current.top = std::min(current.top,int(std::floor(y)));
                current.right = std::max(current.right,int(std::ceil(x)));
                current.bottom = std::max(current.bottom,int(std::ceil(y)));
            }
            for (const auto &cmd : list->CmdBuffer)
                if (cmd.UserCallback) { current = full; callbacks = true; }
        }
        ARect dirty{std::max(0,std::min(previous.left,current.left)),
                    std::max(0,std::min(previous.top,current.top)),
                    std::min(full.right,std::max(previous.right,current.right)),
                    std::min(full.bottom,std::max(previous.bottom,current.bottom))};
        if (firstFrame) dirty = full;
        if (dirty.left >= dirty.right || dirty.top >= dirty.bottom) return;

        ANativeWindow_Buffer buf{};
        // Android may enlarge the requested area when reusing an older buffer.
        if (ANativeWindow_lock(m_Window, &buf, &dirty)) return;
        auto *pixels = static_cast<unsigned char *>(buf.bits);
        pool.render(dirty.top, dirty.bottom, dirty.right-dirty.left, callbacks, [&](int top, int bottom) {
            if (dirty.left == 0 && dirty.right == buf.width) {
                memset(pixels + size_t(top)*buf.stride*4, 0,
                       size_t(buf.stride)*(bottom-top)*4);
            } else {
                for (int y=top; y<bottom; ++y)
                    memset(pixels + 4*(y*buf.stride+dirty.left), 0, 4*(dirty.right-dirty.left));
            }
            for (auto *list : data->CmdLists) {
                for (const auto &cmd : list->CmdBuffer) {
                    if (cmd.UserCallback) {
                        if (cmd.UserCallback != ImDrawCallback_ResetRenderState)
                            cmd.UserCallback(list, &cmd);
                        continue;
                    }
                    auto *image = reinterpret_cast<cpu::Image *>(cmd.GetTexID());
                    if (!image) continue;
                    auto r = cmd.ClipRect;
                    cpu::Target target{pixels, buf.stride, std::max(0,int(X(r.x))), std::max(top,int(Y(r.y))),
                                       std::min(buf.width,int(X(r.z))), std::min(bottom,int(Y(r.w)))};
                    auto vertex = [&](unsigned i) {
                        auto v = list->VtxBuffer[cmd.VtxOffset + list->IdxBuffer[cmd.IdxOffset+i]];
                        v.pos = {X(v.pos.x), Y(v.pos.y)};
                        return v;
                    };
                    if (target.left >= target.right || target.top >= target.bottom) continue;
                    for (unsigned i=0; i+2<cmd.ElemCount; i+=3) {
                        auto a = vertex(i), b = vertex(i+1), c = vertex(i+2);
                        const auto *idx = list->IdxBuffer.Data + cmd.IdxOffset + i;
                        if (image->alphaOnly && i+5 < cmd.ElemCount &&
                            idx[0] == idx[3] && idx[2] == idx[4] &&
                            cpu::atlasQuad(target, *image, a,b,c,vertex(i+5))) {
                            i += 3;
                            continue;
                        }
                        cpu::triangle(target, *image, a,b,c);
                    }
                }
            }
        });
        firstFrame = ANativeWindow_unlockAndPost(m_Window) != 0;
        previous = current;
    }
    BaseTexData *LoadTexture(BaseTexData *info, void *pixels) override {
        auto *tex = new Texture;
        tex->Width = info->Width;
        tex->Height = info->Height;
        tex->Channels = 4;
        auto *start = static_cast<unsigned char *>(pixels);
        tex->storage.assign(start, start + size_t(info->Width)*info->Height*4);
        tex->image = {info->Width, info->Height, tex->storage.data()};
        tex->DS = &tex->image;
        return tex;
    }
    void RemoveTexture(BaseTexData *tex) override { delete static_cast<Texture *>(tex); }
};

std::unique_ptr<AndroidImgui> makeCpu() { return std::make_unique<CpuGraphics>(); }

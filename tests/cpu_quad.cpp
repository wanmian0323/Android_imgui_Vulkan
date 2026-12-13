#include "../jni/src/CpuRaster.h"
#include "../jni/src/RendererMode.h"
#include <cassert>

int main() {
    assert(lockedRenderer(RendererMode::Cpu) == RendererMode::Cpu);
    assert(lockedRenderer(RendererMode::OpenGL) == RendererMode::Cpu);
    assert(lockedRenderer(RendererMode::Vulkan) == RendererMode::Cpu);

    unsigned char coverage[] = {0,128,255,67};
    unsigned char rgba[16];
    for (int i=0; i<4; ++i) {
        std::memset(rgba+4*i,255,3);
        rgba[4*i+3] = coverage[i];
    }
    for (int mode=0; mode<4; ++mode) {
        unsigned char fast[12*8*4], slow[sizeof fast];
        std::memset(fast,37,sizeof fast);
        std::memset(slow,37,sizeof slow);
        cpu::Target target{fast,12,2,1,9,7};
        ImDrawVert p{{0.5f,0.5f},{0,0},0}, q{{9.5f,0.5f},{1,0},0};
        ImDrawVert r{{9.5f,7.5f},{1,1},0}, s{{0.5f,7.5f},{0,1},0};
        p.col=q.col=r.col=s.col=IM_COL32(125,203,30,mode%2 ? 255 : 147);
        if (mode<2) p.uv=q.uv=r.uv=s.uv={0.25f,0.75f};
        assert(cpu::atlasQuad(target,{2,2,coverage,true},p,q,r,s));
        target.pixels=slow;
        cpu::triangle(target,{2,2,rgba},p,q,r);
        cpu::triangle(target,{2,2,rgba},p,r,s);
        for (unsigned i=0; i<sizeof fast; ++i) assert(std::abs(int(fast[i])-slow[i])<=1);
        q.pos.y += 1;
        assert(!cpu::atlasQuad(target,{2,2,coverage,true},p,q,r,s));
    }
}

#include "../jni/src/RasterPool.h"
#include "../jni/src/CpuRaster.h"
#include <cassert>
#include <cstdio>
#include <vector>
int main() {
    cpu::RasterPool pool;
    std::vector<unsigned char> reference(517*399*4), parallel(reference.size());
    unsigned char mask[]={10,80,170,255};
    cpu::Image tex{2,2,mask,true};
    for(int n=0;n<80;++n) {
        auto render=[&](unsigned char *pixels,bool serial) {
            pool.render(n,397,510,serial,[&](int top,int bottom) {
                cpu::Target dst{pixels,517,2,top,512,bottom};
                ImDrawVert a{{3,4},{0,0},0x88776655}, b{{500,4},{1,0},a.col};
                ImDrawVert c{{500,390},{1,1},a.col}, d{{3,390},{0,1},a.col};
                cpu::atlasQuad(dst,tex,a,b,c,d);
                cpu::triangle(dst,tex,a,c,d);
            });
        };
        render(reference.data(),true);
        render(parallel.data(),false);
        assert(reference==parallel);
    }
    printf("threads=%d, 80 frames identical\n",pool.threads());
}

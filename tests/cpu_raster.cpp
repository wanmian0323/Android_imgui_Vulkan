#include "../jni/src/CpuRaster.h"
#include <cassert>

int main() {
    unsigned char pixels[3*2*4]{};
    unsigned char white[] = {255,255,255,255};
    cpu::Target dst{pixels,3,0,0,2,2};
    cpu::Image tex{1,1,white};
    auto vertex = [](float x,float y) {
        return ImDrawVert{{x,y},{0.5f,0.5f},IM_COL32(255,0,0,128)};
    };
    auto a=vertex(0,0), b=vertex(2,0), c=vertex(2,2), d=vertex(0,2);
    cpu::triangle(dst,tex,a,b,c);
    cpu::triangle(dst,tex,d,c,a);
    for (int i=0; i<6; ++i) {
        int expected = i%3==2 ? 0 : 128;
        assert(pixels[i*4]==expected && pixels[i*4+3]==expected);
    }
    dst.left=1;
    unsigned char mask[] = {255,255,255,0,255,255,255,255};
    cpu::triangle(dst,{2,1,mask},a,b,c);
    assert(pixels[3]==128 && pixels[7]==160);
}

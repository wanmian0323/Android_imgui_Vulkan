#pragma once
#include "imgui.h"
#include <algorithm>
#include <cmath>
#include <cstring>

namespace cpu {
struct Image {
    int width, height;
    unsigned char *pixels;
    bool alphaOnly = false;
};
struct Target {
    unsigned char *pixels;
    int stride, left, top, right, bottom;
};

inline float edge(ImVec2 a, ImVec2 b, ImVec2 p) {
    return (b.x-a.x)*(p.y-a.y) - (b.y-a.y)*(p.x-a.x);
}

// Include shared edges in exactly one triangle.
inline bool inside(float e, ImVec2 a, ImVec2 b) {
    return e > 0 || (e == 0 && (a.y > b.y || (a.y == b.y && a.x < b.x)));
}

inline void triangle(Target dst, Image tex, ImDrawVert a, ImDrawVert b, ImDrawVert c) {
    float area = edge(a.pos, b.pos, c.pos);
    if (!area) return;
    if (area < 0) {
        std::swap(b,c);
        area = -area;
    }
    int left = std::max(dst.left, int(std::floor(std::min({a.pos.x,b.pos.x,c.pos.x}))));
    int top = std::max(dst.top, int(std::floor(std::min({a.pos.y,b.pos.y,c.pos.y}))));
    int right = std::min(dst.right, int(std::ceil(std::max({a.pos.x,b.pos.x,c.pos.x}))));
    int bottom = std::min(dst.bottom, int(std::ceil(std::max({a.pos.y,b.pos.y,c.pos.y}))));
    for (int y = top; y < bottom; ++y) {
        for (int x = left; x < right; ++x) {
            ImVec2 p(x+0.5f,y+0.5f);
            float u = edge(b.pos,c.pos,p), v = edge(c.pos,a.pos,p), w = edge(a.pos,b.pos,p);
            if (!inside(u,b.pos,c.pos) || !inside(v,c.pos,a.pos) || !inside(w,a.pos,b.pos)) continue;
            auto interpolate = [&](float i,float j,float k) { return (u*i+v*j+w*k)/area; };
            float s = std::clamp(interpolate(a.uv.x,b.uv.x,c.uv.x)*tex.width-0.5f,0.f,float(tex.width-1));
            float t = std::clamp(interpolate(a.uv.y,b.uv.y,c.uv.y)*tex.height-0.5f,0.f,float(tex.height-1));
            int step = tex.alphaOnly ? 1 : 4;
            auto *src = tex.pixels + step*(int(t)*tex.width+int(s));
            int dx = int(s)+1 < tex.width ? step : 0;
            int dy = int(t)+1 < tex.height ? step*tex.width : 0;
            s -= int(s);
            t -= int(t);
            auto channel = [&](int i) {
                const int shift = 8*i;
                const float tint = interpolate((a.col>>shift)&255,(b.col>>shift)&255,(c.col>>shift)&255);
                if (tex.alphaOnly && i != 3) return tint;
                if (tex.alphaOnly) i = 0;
                float sample = (src[i]*(1-s)+src[i+dx]*s)*(1-t)
                             + (src[i+dy]*(1-s)+src[i+dy+dx]*s)*t;
                return sample * tint/255.f;
            };
            float alpha = std::clamp(channel(3)/255.f,0.f,1.f);
            auto *out = dst.pixels + 4*(y*dst.stride+x);
            // Android composites premultiplied RGBA.
            for (int i=0; i<3; ++i)
                out[i] = std::min(255.f, channel(i)*alpha + out[i]*(1-alpha) + 0.5f);
            out[3] = 255*alpha + out[3]*(1-alpha) + 0.5f;
        }
    }
}
}

namespace cpu {
inline void blend(unsigned char *out, ImU32 color, unsigned alpha) {
    if (!alpha) return;
    const unsigned inv = 255-alpha;
    for (int i=0; i<3; ++i)
        out[i] = (((color >> (8*i)) & 255)*alpha + out[i]*inv + 127)/255;
    out[3] = alpha + (out[3]*inv + 127)/255;
}

// Texel centers are at half-integers. Clamp both samples at atlas edges.
inline float mask(Image tex, float u, float v) {
    float x = std::clamp(u,0.f,float(tex.width-1));
    float y = std::clamp(v,0.f,float(tex.height-1));
    auto *p = tex.pixels + int(y)*tex.width + int(x);
    int dx = int(x)+1 < tex.width;
    int dy = int(y)+1 < tex.height ? tex.width : 0;
    x -= int(x);
    y -= int(y);
    return (p[0]*(1-x)+p[dx]*x)*(1-y) + (p[dy]*(1-x)+p[dy+dx]*x)*y;
}

// ImGui emits rectangles and glyphs as indices ABC, ACD. Keep the triangle
// path for rotated, tinted-gradient, or non-axis-aligned texture coordinates.
inline bool atlasQuad(Target dst, Image tex, ImDrawVert a, ImDrawVert b,
                      ImDrawVert c, ImDrawVert d) {
    if (!tex.alphaOnly || a.col != b.col || a.col != c.col || a.col != d.col ||
        a.pos.x >= c.pos.x || a.pos.y >= c.pos.y ||
        a.pos.x != d.pos.x || b.pos.x != c.pos.x || a.pos.y != b.pos.y || c.pos.y != d.pos.y ||
        a.uv.x != d.uv.x || b.uv.x != c.uv.x || a.uv.y != b.uv.y || c.uv.y != d.uv.y)
        return false;
    auto first = [](float edge) { return int(std::ceil(edge - 0.5f)); };
    int left = std::max(dst.left,first(a.pos.x)), top = std::max(dst.top,first(a.pos.y));
    int right = std::min(dst.right,first(c.pos.x)), bottom = std::min(dst.bottom,first(c.pos.y));
    if (right <= left || bottom <= top) return true;
    const float u = a.uv.x*tex.width-0.5f, v = a.uv.y*tex.height-0.5f;
    const float du = (c.uv.x-a.uv.x)*tex.width/(c.pos.x-a.pos.x);
    const float dv = (c.uv.y-a.uv.y)*tex.height/(c.pos.y-a.pos.y);
    const float opacity = (a.col >> 24)/255.f;
    if (du == 0 && dv == 0) {
        const unsigned alpha = unsigned(mask(tex,u,v)*opacity+0.5f);
        if (!alpha) return true;
        for (int y=top; y<bottom; ++y) {
            auto *row = dst.pixels + 4*(y*dst.stride+left);
            if (alpha == 255) {
                for (int x=left; x<right; ++x, row+=4) std::memcpy(row,&a.col,4);
            } else {
                for (int x=left; x<right; ++x, row+=4) blend(row,a.col,alpha);
            }
        }
        return true;
    }
    for (int y=top; y<bottom; ++y) {
        auto *row = dst.pixels + 4*(y*dst.stride+left);
        const float t = v + (y+0.5f-a.pos.y)*dv;
        for (int x=left; x<right; ++x, row+=4) {
            float s = u + (x+0.5f-a.pos.x)*du;
            blend(row,a.col,unsigned(mask(tex,s,t)*opacity+0.5f));
        }
    }
    return true;
}
}

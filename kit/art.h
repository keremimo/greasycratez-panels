// SPDX-License-Identifier: MIT
// GreasyCratez: pictures cut from our own skins, for a page's banner. 256 colours each, made by tools/make_panels.py.
#pragma once
#include "panel.h"

namespace kit {

struct Picture { int w, h, frames; const unsigned char* palette; const unsigned char* pixels;
                 const unsigned char* cover = nullptr; }; // palette: 3 bytes a colour; cover: how much of the page each dot hides, for lettering on nothing

inline void blit(Canvas& g, const Picture& p, int frame, int x, int y, float alpha = 1) {
    const unsigned char* from = p.pixels + size_t(std::clamp(frame, 0, p.frames - 1)) * size_t(p.w * p.h);
    for (int yy = 0; yy < p.h; ++yy)
        for (int xx = 0; xx < p.w; ++xx) {
            const unsigned char* c = p.palette + 3 * from[yy * p.w + xx];
            const float a = p.cover ? alpha * float(p.cover[(from - p.pixels) + yy * p.w + xx]) / 255.0f : alpha;
            g.dot(x + xx, y + yy, rgb(c[0], c[1], c[2]), a);
        }
}
// Centred in the banner, with a thin frame when it does not reach the edges.
inline void hang(Canvas& g, const Picture& p, int frame, const Area& at, uint32_t line) {
    const int x = at.x + (at.w - p.w) / 2, y = at.y + std::max(0, (at.h - p.h) / 2);
    blit(g, p, frame, x, y);
    if (p.w < at.w && !p.cover) g.rrect(float(x) - 1, float(y) - 1, float(p.w) + 2, float(p.h) + 2, 2, line, 0.8f, 1.5f);
}
// A picture as text, one sign a pixel (tools/make_panels.py): '#' is colour 0; '?' and '\\' are passed over.
struct Photo { int w, h; const unsigned char* colours; const char* pixels; };
inline void hang(Canvas& g, const Photo& p, const Area& at) {
    const int x = at.x + (at.w - p.w) / 2, y = at.y + std::max(0, (at.h - p.h) / 2);
    for (int yy = 0; yy < p.h; ++yy)
        for (int xx = 0; xx < p.w; ++xx) {
            const int sign = p.pixels[yy * p.w + xx];
            const unsigned char* c = p.colours + 3 * (sign - 35 - (sign > 63) - (sign > 92));
            g.dot(x + xx, y + yy, rgb(c[0], c[1], c[2]));
        }
}
// A dark screen to draw a graph on.
inline Area glass(Canvas& g, const Area& at, uint32_t line) {
    const Area in {at.x + 8, at.y + 3, at.w - 16, at.h - 7};
    g.rrect(float(in.x), float(in.y), float(in.w), float(in.h), 5, rgb(9, 10, 12));
    g.rrect(float(in.x), float(in.y), float(in.w), float(in.h), 5, line, 0.8f, 1.2f);
    return in;
}

} // namespace kit

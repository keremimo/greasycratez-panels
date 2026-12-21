// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Spacez, GreasyCratez's effect: a reverb of twelve algorithms. KNOB 7 to KNOB 10 change with the algorithm; their
// values say what they are. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Algorithm, Mix, Decay, Size, Delay, Low, High, Knob7, Knob8, Knob9, Knob10, Freeze, Active, Params
             };

constexpr uint32_t lit = rgb(255, 72, 44);
const Theme theme {
    {rgb(42, 42, 46), rgb(17, 17, 19), rgb(240, 240, 236), rgb(166, 168, 174), rgb(206, 44, 26), white},
    {rgb(42, 42, 46), rgb(17, 17, 19), rgb(240, 240, 236), rgb(166, 168, 174), rgb(206, 44, 26), white},
    {},
    {Cap::Smooth, rgb(72, 72, 78), rgb(42, 42, 46), rgb(12, 12, 14), white, rgb(112, 114, 120)},
    lit,
    &wordmark, rgb(240, 240, 236), rgb(240, 240, 236)};

// The pedal's red display: the algorithm's name in dots, two pixels each.
void display(Canvas& g, const Shown& s, const Area& at) {
    const int x = at.x + 8, y = at.y + 2, w = at.w - 16, h = at.h - 5;
    g.rrect(float(x), float(y), float(w), float(h), 4, rgb(26, 6, 5));
    g.rrect(float(x), float(y), float(w), float(h), 4, rgb(150, 22, 16), 1, 1.2f);
    char name[32];
    std::snprintf(name, sizeof(name), "%s", s.text[Algorithm]);
    for (char* c = name; *c; ++c) if (*c >= 'a' && *c <= 'z') *c = char(*c - 32);
    int left = x + w / 2 - g.width(name, value);
    const int top = y + h / 2 - value.height;
    for (const char* c = name; *c; ++c) {
        const Glyph* glyph = Canvas::glyph(*c, value);
        if (!glyph) continue;
        for (int v = 0; v < value.height; ++v)
            for (int u = 0; u < glyph->width; ++u)
                if (value.pixels[glyph->offset + unsigned(v * glyph->width + u)] > 110) g.disc(float(left + u * 2 + 1), float(top + v * 2 + 1), 0.8f, lit);
        left += glyph->width * 2;
    }
}

const Page pages[] {
    {"PEDAL", Side::Face, 3, {
        {list(Algorithm, "ALGORITHM"), knob(Mix, "MIX"), knob(Decay, "DECAY")},
        {knob(Size, "SIZE"), knob(Delay, "DELAY"), knob(Level, "LEVEL")},
        {foot(Freeze, "FREEZE", true), wordmark_of("SPACEZ"), foot(Active, "ACTIVE", true)}},
     {58, 58, 46}, -1, display, 44},
    {"CHARACTER", Side::Face, 2, {
        {knob(Knob7, "KNOB 7"), knob(Knob8, "KNOB 8"), knob(Knob9, "KNOB 9")},
        {knob(Knob10, "KNOB 10"), knob(Low, "LOW"), knob(High, "HIGH")}},
     {62, 62}, -1, display, 44},
};
} // namespace
constexpr Spec spacez {&theme, pages, 2, Params, Freeze, {{Freeze, Algorithm}, {Active, -1}}};
KIT_PANEL(spacez)

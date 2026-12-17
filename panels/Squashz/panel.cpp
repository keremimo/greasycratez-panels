// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Squashz, GreasyCratez's squash compressor. The red two-knob box, with the compressor's curve as the plug-in computes
// it between the knobs.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Output, Sens, Engage, BlendMix, Attack, Release, Knee, Mode, Auto, Bright, ScHpf, Link,
             BPump, BStarve, BRipple, BGasp, BCrush, BHiss, BChip, Bend, Params };

constexpr uint32_t coral = rgb(236, 124, 108), ink = rgb(38, 12, 16);
const Theme theme {
    {rgb(216, 76, 64), rgb(176, 46, 42), rgb(255, 246, 242), rgb(255, 206, 196), ink, rgb(255, 226, 218)},
    {rgb(44, 42, 44), rgb(14, 14, 15), rgb(240, 238, 236), rgb(196, 176, 172), coral, ink},
    {rgb(114, 156, 66), rgb(58, 86, 32), rgb(16, 24, 9), rgb(236, 246, 218), rgb(208, 226, 180), rgb(214, 176, 92), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(86, 88, 94), rgb(44, 46, 51), rgb(16, 17, 20), rgb(244, 244, 244), 0},
    rgb(255, 40, 52)};

// What comes out for what goes in, -60 to 0 dB (squash_engine.h: threshold, ratio and knee from SENSITIVITY, KNEE and
// the mode), before makeup gain and the blend.
void curve(Canvas& g, const Shown& s, int x, int y, int side) {
    g.rrect(float(x - 4), float(y - 4), float(side + 8), float(side + 8), 5, rgb(17, 16, 18));
    g.rrect(float(x - 4), float(y - 4), float(side + 8), float(side + 8), 5, ink, 1, 1.4f);
    const bool opto = s.on(Mode);
    const float sn = s.value[Sens], threshold = opto ? -4 - 30 * sn : -6 - 34 * sn, ratio = opto ? 2.5f + 6 * sn : 3 + 17 * sn;
    const float knee = s.value[Knee] * 24 + (opto ? 10 : 0), slope = 1 - 1 / ratio;
    auto reduction = [&](float in) {
        const float over = in - threshold;
        if (knee > 0.01f) {
            if (2 * over < -knee) return 0.0f;
            if (2 * over <= knee) { const float t = over + knee / 2; return slope * t * t / (2 * knee); }
        }
        return over > 0 ? slope * over : 0.0f;
    };
    const float scale = float(side) / 60;
    for (int i = 1; i < 4; ++i) { g.fill(x + side * i / 4, y, 1, side, white, 0.10f); g.fill(x, y + side * i / 4, side, 1, white, 0.10f); }
    float before = 0;
    for (int i = 0; i <= side; ++i) {
        const float in = -60 + float(i) / scale, out = in - reduction(in), py = float(y) - out * scale;
        if (i % 6 < 3) g.dot(x + i, y + side - i, rgb(196, 176, 172), 0.7f);
        g.fill(x + i, int(py), 1, y + side - int(py), coral, 0.22f);
        if (i) g.line(float(x + i - 1), before, float(x + i), py, 1.8f, coral);
        before = py;
    }
    const float tx = float(x) + (threshold + 60) * scale;
    g.ring(tx, float(y) - (threshold - reduction(threshold)) * scale, 3.5f, 1.3f, white);
}

void pedal(Canvas& g, const Shown& s, const int* y, int) {
    for (unsigned i = 0, n = 7; i < 900; ++i) { // the red's grain
        n = n * 1664525u + 1013904223u;
        g.dot(int((n >> 8) % unsigned(g.w())), int((n >> 20) % unsigned(g.h())), i & 1 ? rgb(236, 110, 98) : rgb(140, 34, 32), 0.45f);
    }
    const int side = std::min(y[1] - y[0] - 12, 88);
    curve(g, s, (g.w() - side) / 2, y[0] + (y[1] - y[0] - side) / 2, side);
    g.centre(g.w() / 2, g.h() - wordmark.height - 1, "squashz", ink, wordmark);
}

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(Output, "OUTPUT"), none(), knob(Sens, "SENSITIVITY")},
        {knob(BlendMix, "BLEND"), foot(Engage, "", true), choice(Mode, "MODE", "DYNA", "OPTO")}},
     {110, 86}, -1, nullptr, 0, pedal},
    {"DECK", Side::Dark, 3, {
        {knob(Attack, "ATTACK"), knob(Release, "RELEASE"), knob(Knee, "KNEE")},
        {knob(Bright, "BRIGHT"), knob(ScHpf, "SC HPF"), knob(Link, "LINK")},
        {toggle(Auto, "AUTO MAKEUP"), none(), knob(Level, "LEVEL")}},
     {66, 66, 66}},
    {"BENT", Side::Board, 3, {
        {knob(BPump, "Pump"), knob(BStarve, "Starve"), knob(BRipple, "Ripple")},
        {knob(BGasp, "Gasp"), knob(BCrush, "Crush"), knob(BHiss, "Hiss")},
        {choice(BChip, "Chip", "Stock", "Swap", "Dice"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec squashz {&theme, pages, 3, Params, Engage, {{-1, Mode}, {Engage, -1}}};
KIT_PANEL(squashz)

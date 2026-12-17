// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Wubz, GreasyCratez's LFO-swept low-pass. The raspberry pedal with white caps and lime lettering; DECK holds what its
// maker added beside the pedal, under the sweep as the plug-in computes it.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Vol, Blend, Resonance, Rate, Range, ExpMode, TapDiv, Shape, Tap, Engage, Exp, ExpIn, Sync, Drive, Width,
             BStep, BDrift, BScream, BKick, BWarp, BStarve, BPoles, Bend, Params };

constexpr uint32_t lime = rgb(158, 212, 74), raspberry = rgb(208, 62, 112), orange = rgb(230, 126, 50), plate = rgb(30, 18, 28);
const Theme theme {
    {rgb(216, 66, 118), rgb(170, 40, 88), white, rgb(255, 208, 224), plate, lime},
    {rgb(48, 30, 44), rgb(26, 15, 24), rgb(244, 242, 244), rgb(190, 172, 184), lime, plate},
    {rgb(50, 82, 32), rgb(20, 36, 14), rgb(8, 14, 6), rgb(228, 240, 204), rgb(196, 212, 164), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Smooth, rgb(255, 252, 244), rgb(232, 228, 218), rgb(176, 172, 160), rgb(24, 18, 24), rgb(120, 26, 62)},
    lime};

// The orange rings round the wordmark, between the two footswitches.
void pedal(Canvas& g, const Shown&, const int* y, int rows) {
    const float cx = float(g.w()) / 2, cy = float(y[rows - 1] + y[rows]) / 2;
    for (int i = 0; i < 5; ++i) g.ring(cx, cy, 30 + float(i) * 11, 1.4f, orange, 0.75f - float(i) * 0.13f);
    const int x = int(cx) - g.width("WUBZ", wordmark) / 2, top = int(cy) - wordmark.height / 2;
    for (int dy = -2; dy <= 2; ++dy)
        for (int dx = -2; dx <= 2; ++dx) if (dx * dx + dy * dy <= 5) g.text(x + dx, top + dy, "WUBZ", rgb(40, 14, 30), wordmark);
    g.text(x, top, "WUBZ", lime, wordmark);
}

// Two turns of the LFO between the cutoffs RANGE sets (wub_engine.h rangeEdges()), 40 Hz to 16 kHz up the side.
void sweep(Canvas& g, const Shown& s, const Area& at) {
    const int x = at.x + 10, y = at.y + 3, w = at.w - 20, h = at.h - 8;
    g.rrect(float(x), float(y), float(w), float(h), 5, rgb(12, 7, 11));
    g.rrect(float(x), float(y), float(w), float(h), 5, raspberry, 1, 1.2f);
    const float d = std::clamp(s.plain(Range, 100) * 0.02f - 1, -1.0f, 1.0f), span = 6.6f * (1 - 0.8f * std::fabs(d));
    const float centre = std::log2(800.0f) + 2.8f * d, low = std::log2(40.0f), high = std::log2(16000.0f);
    auto up = [&](float octave) { return float(y + h - 5) - (octave - low) / (high - low) * float(h - 10); };
    for (int f : {100, 1000, 10000}) {
        const int fy = int(up(std::log2(float(f))));
        g.fill(x + 28, fy, w - 32, 1, rgb(190, 172, 184), 0.22f);
        g.text(x + 5, fy - small.height / 2, f == 100 ? "100" : f == 1000 ? "1k" : "10k", theme.dark.soft, small);
    }
    const int shape = s.option(Shape, 3);
    const float left = float(x + 32), width = float(w - 40);
    auto wave = [&](float t) { t -= std::floor(t); return shape == 0 ? 1 - std::fabs(2 * t - 1) : shape == 1 ? t : 1 - t; };
    float before = 0;
    for (int i = 0; i <= int(width); ++i) {
        const float now = up(centre + span * (wave(float(i) / width * 2) - 0.5f));
        if (i) g.line(left + float(i - 1), before, left + float(i), now, 2, lime);
        before = now;
    }
}

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Vol, "VOL"), knob(Blend, "BLEND"), knob(Resonance, "RESONANCE")},
        {knob(Rate, "RATE"), knob(Range, "RANGE"), knob(Exp, "EXP PEDAL")},
        {choice(ExpMode, "EXP MODE", "RANGE", "RATE", "FILTER"), choice(TapDiv, "TAP DIVIDE", "1/4", "1/8.", "TRIP"), choice(Shape, "SHAPE", "TRI", "RISE", "FALL")},
        {foot(Tap, "TAP", false), none(), foot(Engage, "BYPASS", true)}},
     {60, 60, 38, 42}, -1, nullptr, 0, pedal},
    {"DECK", Side::Dark, 2, {
        {knob(Drive, "DRIVE"), knob(Width, "WIDTH"), none()},
        {choice(Sync, "SYNC", "FREE", "MPC"), toggle(ExpIn, "EXP IN"), none()}},
     {66, 46}, -1, sweep, 88},
    {"BENT", Side::Board, 3, {
        {knob(BStep, "Step"), knob(BDrift, "Drift"), knob(BScream, "Scream")},
        {knob(BKick, "Kick"), knob(BWarp, "Warp"), knob(BStarve, "Starve")},
        {choice(BPoles, "Poles", "Stock", "2-Pole", "Band"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec wubz {&theme, pages, 3, Params, Tap, {{-1, Rate}, {Engage, -1}}};
KIT_PANEL(wubz)

// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Rexz, GreasyCratez's effect: four modulators on one tempo, each with its own division. PEDAL draws them over one
// bar, from the plug-in's own divisions and shapes (rexz_engine.h). Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Volume, Tempo, ModDiv, ModType, ModShape, ModDepth, Feedback, ModRInv, TremDiv, TremShape, TremDepth,
             PanDiv, PanShape, PanDepth, FilterDiv, FilterMode, FilterShape, FilterDepth, Resonance, FilterRInv,
             Engage, Tap, Sync, Clock, Exp, ExpMode, Input, Output, Mix, Smooth, Low, ModOffset, TremOffset,
             PanOffset, FilterOffset, BeatLamp, LFOLamps, ClockPot, Bits, Jitter, Cross, Ring, Skip, Core, Bend,
             Params };

constexpr uint32_t gold = rgb(238, 190, 96);
constexpr uint32_t colours[4] {rgb(255, 176, 72), rgb(120, 255, 150), rgb(120, 200, 255), rgb(255, 128, 128)};
constexpr int division[4] {ModDiv, TremDiv, PanDiv, FilterDiv}, shape_of[4] {ModShape, TremShape, PanShape, FilterShape}, depth_of[4] {ModDepth, TremDepth, PanDepth, FilterDepth};
const Theme theme {
    {rgb(36, 54, 138), rgb(15, 24, 74), rgb(244, 244, 236), rgb(182, 190, 214), gold, rgb(14, 18, 52)},
    {rgb(24, 38, 106), rgb(8, 14, 44), rgb(244, 244, 236), rgb(182, 190, 214), gold, rgb(14, 18, 52)},
    {rgb(86, 40, 114), rgb(46, 18, 64), rgb(20, 8, 30), rgb(234, 214, 244), rgb(206, 180, 220), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Smooth, rgb(250, 246, 232), rgb(230, 224, 206), rgb(164, 156, 134), rgb(24, 24, 30), rgb(208, 170, 86)},
    rgb(90, 170, 255),
    &wordmark, gold, gold};

// One bar of the four, as high as their depth; a line where a section is off.
void bar(Canvas& g, const Shown& s, const Area& at) {
    constexpr float beats[10] {0, 4, 2, 1.5f, 1, 2.0f / 3, 0.75f, 0.5f, 1.0f / 3, 0.25f};
    constexpr const char* names[4] {"MOD", "TREM", "PAN", "FILT"};
    const int x = at.x + 8, y = at.y + 2, w = at.w - 16, h = at.h - 5, left = x + 38, wide = w - 44, pitch = (h - 4) / 4;
    g.rrect(float(x), float(y), float(w), float(h), 5, rgb(5, 9, 28));
    g.rrect(float(x), float(y), float(w), float(h), 5, rgb(208, 170, 86), 1, 1.2f);
    for (int b = 1; b < 4; ++b) g.fill(left + b * wide / 4, y + 3, 1, h - 6, rgb(182, 190, 214), 0.25f);
    for (int i = 0; i < 4; ++i) {
        const int top = y + 3 + i * pitch, d = s.option(division[i], 10), shape = s.option(shape_of[i], 4);
        const float high = float(pitch - 4) * s.value[depth_of[i]], low = float(top + pitch - 3);
        g.text(x + 5, top + (pitch - small.height) / 2, names[i], colours[i], small);
        if (!d) { g.fill(left, int(low), wide, 1, colours[i], 0.35f); continue; }
        float before = 0;
        for (int p = 0; p < wide; ++p) {
            float t = float(p) / float(wide) * 4 / beats[d];
            t -= std::floor(t);
            const float v = shape == 0 ? t : shape == 2 ? 1 - t : shape == 3 ? (t < 0.5f ? 1.0f : 0.0f) : t < 0.5f ? 2 * t : 2 - 2 * t;
            const float now = low - v * high;
            if (p) g.line(float(left + p - 1), before, float(left + p), now, 1.4f, colours[i]);
            before = now;
        }
    }
}

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(Volume, "VOLUME"), knob(Tempo, "TEMPO"), knob(Mix, "MIX")},
        {foot(Tap, "TAP", false), wordmark_of("REXZ"), foot(Engage, "BYPASS", true)}},
     {62, 48}, -1, bar, 110},
    {"RHYTHM", Side::Face, 4, {
        {list(ModDiv, "MOD"), knob(ModDepth, "MOD DEPTH"), list(ModShape, "MOD SHAPE")},
        {list(TremDiv, "TREM"), knob(TremDepth, "TREM DEPTH"), list(TremShape, "TREM SHAPE")},
        {list(PanDiv, "PAN"), knob(PanDepth, "PAN DEPTH"), list(PanShape, "PAN SHAPE")},
        {list(FilterDiv, "FILTER"), knob(FilterDepth, "FILTER DEPTH"), list(FilterShape, "FILTER SHAPE")}},
     {55, 55, 55, 55}},
    {"TYPE", Side::Dark, 3, {
        {list(ModType, "MOD TYPE"), knob(Feedback, "FEEDBACK"), toggle(ModRInv, "MOD R INV")},
        {choice(FilterMode, "FILTER MODE", "LPF", "HPF", "BPF"), knob(Resonance, "RESONANCE"), toggle(FilterRInv, "FILT R INV")},
        {knob(Smooth, "SMOOTH"), knob(Low, "LOW"), none()}},
     {60, 60, 60}},
    {"MORE", Side::Dark, 4, {
        {knob(ModOffset, "MOD OFFS"), knob(TremOffset, "TREM OFFS"), knob(PanOffset, "PAN OFFS")},
        {knob(FilterOffset, "FILTER OFFS"), knob(Exp, "EXP"), choice(ExpMode, "EXP MODE", "FASTER", "SLOWER")},
        {choice(Clock, "CLOCK", "MPC", "INT"), choice(Input, "INPUT", "STEREO", "MONO"), choice(Output, "OUTPUT", "STEREO", "MONO")},
        {toggle(Sync, "SYNC"), none(), none()}},
     {58, 58, 46, 36}},
    {"BENT", Side::Board, 3, {
        {knob(ClockPot, "Clock Pot"), knob(Bits, "Bits"), knob(Jitter, "Jitter")},
        {knob(Cross, "Cross"), knob(Ring, "Ring"), knob(Skip, "Skip")},
        {choice(Core, "Core", "Stock", "Overclk", "Brownout"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec rexz {&theme, pages, 5, Params, Tap, {{-1, Tempo}, {Engage, -1}}};
KIT_PANEL(rexz)

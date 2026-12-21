// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Isotopez, GreasyCratez's effect: a bit crusher with 512 waveshaping tables. TABLE draws the table in hand, sound
// in across and out up, from the plug-in's own recipes (tables.h). Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
#include "tables.h"
using namespace kit;
namespace {
enum : int { Master, Gain, Tone, Mix, Filter, Samples, Bits, Bank, Table, Level, ToneOn, Dry, Fine, Mask, PreWT,
             Morph, Activate, Width, CV1Source, CV1Rate, CV1Depth, CV1Dest, CV2Source, CV2Rate, CV2Depth, CV2Dest,
             BankDown, BankUp, RadLamp, Jitter, Swap, Addr, Loop, Stick, Rads, Core, Bend, Params };

constexpr uint32_t red = rgb(200, 26, 22), yellow = rgb(248, 232, 60), print = rgb(22, 20, 18);
const Theme theme {
    {rgb(252, 238, 62), rgb(228, 210, 28), print, rgb(92, 82, 16), red, white},
    {rgb(44, 44, 41), rgb(20, 20, 18), rgb(240, 238, 228), rgb(182, 180, 168), yellow, print},
    {rgb(44, 45, 50), rgb(20, 20, 23), rgb(7, 7, 9), rgb(210, 212, 216), rgb(178, 180, 188), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(84, 84, 88), rgb(50, 50, 54), rgb(16, 16, 18), white, rgb(16, 16, 18)},
    rgb(255, 46, 30),
    &wordmark, red, red};

void table(Canvas& g, const Shown& s, const Area& at) {
    const int x = at.x + 60, y = at.y + 3, w = at.w - 120, h = at.h - 7;
    g.rrect(float(x), float(y), float(w), float(h), 4, rgb(14, 5, 4));
    g.rrect(float(x), float(y), float(w), float(h), 4, red, 1, 1.4f);
    g.fill(x + 3, y + h / 2, w - 6, 1, rgb(150, 60, 50), 0.6f);
    g.fill(x + w / 2, y + 3, 1, h - 6, rgb(150, 60, 50), 0.6f);
    static float points[tables::count]; // one thread calls (sample_companion.h)
    float pos = s.plain(Table, 15);
    if (!s.on(Morph)) pos = std::round(pos);
    tables::make(s.option(Bank, 32), pos, points);
    float before = 0;
    for (int i = 0; i < w - 6; ++i) {
        const float now = float(y + h / 2) - points[i * (tables::count - 1) / (w - 7)] * float(h / 2 - 5);
        if (i) g.line(float(x + 2 + i), before, float(x + 3 + i), now, 1.8f, rgb(255, 70, 48));
        before = now;
    }
    g.centre(x / 2 + 2, y + 6, "BANK", theme.dark.soft, small);
    g.fit(x / 2 + 2, y + 20, s.text[Bank], theme.dark.text, value, x - 6);
    const int right = x + w + (g.w() - x - w) / 2 - 2;
    g.centre(right, y + 6, "TABLE", theme.dark.soft, small);
    g.fit(right, y + 20, s.text[Table], theme.dark.text, value, g.w() - x - w - 6);
}

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Gain, "GAIN"), knob(Tone, "TONE"), knob(Mix, "MIX")},
        {knob(Samples, "SAMPLES"), knob(Bits, "BITS"), knob(Filter, "FILTER")},
        {list(Bank, "BANK"), knob(Table, "TABLE"), toggle(Morph, "MORPH")},
        {none(), wordmark_of("ISOTOPEZ"), foot(Activate, "ACTIVATE", true)}},
     {58, 58, 56, 42}},
    {"TABLE", Side::Dark, 3, {
        {knob(Level, "LEVEL"), knob(Master, "MASTER"), knob(Width, "WIDTH")},
        {toggle(ToneOn, "TONE ON"), toggle(Dry, "DRY"), toggle(Fine, "FINE")},
        {toggle(Mask, "MASK"), toggle(PreWT, "PRE WT"), none()}},
     {56, 32, 32}, -1, table, 84},
    {"CV", Side::Dark, 4, {
        {list(CV1Source, "CV1 SOURCE"), list(CV1Dest, "CV1 DEST"), none()},
        {knob(CV1Rate, "CV1 RATE"), knob(CV1Depth, "CV1 DEPTH"), none()},
        {list(CV2Source, "CV2 SOURCE"), list(CV2Dest, "CV2 DEST"), none()},
        {knob(CV2Rate, "CV2 RATE"), knob(CV2Depth, "CV2 DEPTH"), none()}},
     {50, 58, 50, 58}},
    {"BENT", Side::Board, 3, {
        {knob(Jitter, "Jitter"), knob(Swap, "Swap"), knob(Addr, "Addr")},
        {knob(Loop, "Loop"), knob(Stick, "Stick"), knob(Rads, "Rads")},
        {choice(Core, "Core", "Stock", "Overclk", "Brownout"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec isotopez {&theme, pages, 4, Params, Activate, {{-1, Bank}, {Activate, -1}}};
KIT_PANEL(isotopez)

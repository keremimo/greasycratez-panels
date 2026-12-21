// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Prismz, GreasyCratez's effect: four modules of drive, movement, diffusion and texture, in any order. Each module
// keeps its colour from the plug-in's own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Output, Tilt, CharAmount, Character, CharOn, Rate, MoveAmount, Movement, MoveOn, Time, DiffAmount,
             Diffusion, DiffOn, Mix, TexAmount, Texture, TexOn, Engage, Tap, Sensitivity, MoveDrift, DiffDrift,
             CharVol, MoveVol, DiffVol, TexVol, Capture, CapRoute, Gesture, Erase, Order, FilterStyle, DBChar, DBMove,
             DBDiff, DBTex, Headroom, Trails, Sync, Tempo, CharLamp, MoveLamp, DiffLamp, TexLamp, CaptureLamp,
             BeatLamp, Loop, Clock, Bits, Stutter, Bus, Xtalk, Route, Bend, Params };

constexpr uint32_t colours[4] {rgb(222, 62, 52), rgb(226, 160, 22), rgb(46, 152, 74), rgb(48, 152, 204)};
constexpr uint32_t band = rgb(24, 22, 22);
const Theme theme {
    {rgb(236, 232, 223), rgb(214, 209, 198), rgb(46, 44, 42), rgb(98, 95, 91), rgb(0, 112, 120), white},
    {rgb(62, 60, 58), rgb(34, 32, 32), rgb(244, 242, 234), rgb(188, 184, 176), rgb(60, 200, 204), rgb(8, 28, 30)},
    {rgb(44, 45, 48), rgb(20, 20, 22), rgb(7, 7, 9), rgb(210, 212, 214), rgb(178, 180, 184), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Smooth, rgb(255, 160, 132), rgb(232, 88, 60), rgb(150, 42, 26), white, rgb(150, 146, 138)},
    rgb(255, 60, 48),
    &wordmark, rgb(240, 238, 232), rgb(240, 238, 232), Art::Band, band, rgb(98, 95, 91)};
constexpr int on_of[4] {CharOn, MoveOn, DiffOn, TexOn}, effect_of[4] {Character, Movement, Diffusion, Texture};

// CONSOLE: a row is a module, in its colour while it is on.
void rows(Canvas& g, const Shown& s, const int* y, int count) {
    for (int r = 0; r < count; ++r) {
        const float top = float(y[r] + 1), high = float(y[r + 1] - y[r] - 3);
        g.rrect(5, top, float(g.w() - 10), high, 6, colours[r], s.on(on_of[r]) ? 0.20f : 0.05f);
        g.rrect(5, top, float(g.w() - 10), high, 6, colours[r], s.on(on_of[r]) ? 1.0f : 0.45f, 1.4f);
    }
}
// The chain as ORDER sets it, with what each module does; dark while it is off.
void chain(Canvas& g, const Shown& s, const Area& at) {
    const char* order = s.text[Order]; // "C-M-D-T"
    const int pitch = (at.w - 12) / 4, y = at.y + 6, h = at.h - 14;
    for (int i = 0; i < 4 && std::strlen(order) >= 7; ++i) {
        const char* at_letter = std::strchr("CMDT", order[i * 2]);
        if (!at_letter || !*at_letter) return;
        const int m = int(at_letter - "CMDT"), x = at.x + 6 + i * pitch, w = pitch - 12;
        const bool lit = s.on(on_of[m]);
        if (i < 3) g.fill(x + w, y + h / 2 - 1, 12, 2, theme.face.soft);
        g.rrect(float(x), float(y), float(w), float(h), 6, lit ? colours[m] : rgb(150, 146, 140));
        constexpr const char* names[4] {"CHAR", "MOVE", "DIFF", "TEX"};
        g.centre(x + w / 2, y + h / 2 - small.height, names[m], white, small);
        g.fit(x + w / 2, y + h / 2, lit ? s.text[effect_of[m]] : "off", white, small, w - 4);
    }
}

const Page pages[] {
    {"CONSOLE", Side::Dark, 4, {
        {list(Character, "CHARACTER"), knob(Tilt, "TILT"), knob(CharAmount, "AMOUNT")},
        {list(Movement, "MOVEMENT"), knob(Rate, "RATE"), knob(MoveAmount, "AMOUNT")},
        {list(Diffusion, "DIFFUSION"), knob(Time, "TIME"), knob(DiffAmount, "AMOUNT")},
        {list(Texture, "TEXTURE"), knob(Mix, "MIX"), knob(TexAmount, "AMOUNT")}},
     {55, 55, 55, 55}, -1, nullptr, 0, rows},
    {"CHAIN", Side::Face, 3, {
        {toggle(CharOn, "CHARACTER"), toggle(MoveOn, "MOVEMENT"), toggle(DiffOn, "DIFFUSION")},
        {toggle(TexOn, "TEXTURE"), list(Order, "ORDER"), choice(FilterStyle, "TEX FILTER", "LPF", "TILT", "HPF")},
        {foot(Tap, "TAP", false), wordmark_of("PRISMZ"), foot(Engage, "BYPASS", true)}},
     {44, 54, 48}, -1, chain, 64},
    {"SECOND", Side::Dark, 3, {
        {knob(Sensitivity, "SENSITIVITY"), knob(MoveDrift, "MOVE DRIFT"), knob(DiffDrift, "DIFF DRIFT")},
        {knob(CharVol, "CHAR VOL"), knob(MoveVol, "MOVE VOL"), knob(DiffVol, "DIFF VOL")},
        {knob(TexVol, "TEX VOL"), knob(Output, "OUTPUT"), list(Headroom, "HEADROOM")}},
     {60, 60, 60}},
    {"SETUP", Side::Dark, 4, {
        {choice(Capture, "CAPTURE", "STOP", "REC", "PLAY"), choice(CapRoute, "CAPTURE AT", "POST FX", "PRE FX"), toggle(Trails, "TRAILS")},
        {choice(Sync, "SYNC", "FREE", "TAP", "MPC"), knob(Tempo, "TEMPO"), none()},
        {toggle(Gesture, "GESTURE"), toggle(Erase, "ERASE"), toggle(DBTex, "BYP TEX")},
        {toggle(DBChar, "BYP CHAR"), toggle(DBMove, "BYP MOVE"), toggle(DBDiff, "BYP DIFF")}},
     {50, 58, 44, 44}},
    {"BENT", Side::Board, 3, {
        {knob(Loop, "Loop"), knob(Clock, "Clock"), knob(Bits, "Bits")},
        {knob(Stutter, "Stutter"), knob(Bus, "Bus"), knob(Xtalk, "Xtalk")},
        {choice(Route, "Route", "Stock", "Reverse", "Parallel"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec prismz {&theme, pages, 5, Params, Engage, {{-1, Order}, {Engage, -1}}};
KIT_PANEL(prismz)

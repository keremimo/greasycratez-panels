// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Vinylz, GreasyCratez's bucket-brigade vibrato and chorus. Olive-black box, gold deco frame, grooved brass caps, and a
// record under each footswitch.
#include "../../kit/panel.h"
using namespace kit;
namespace {
enum : int { Tone, Lag, MixKnob, Rpm, Depth, Warp, TapDiv, ShapeA, ShapeB, Tap, Preset, Engage,
             Ramp, Comp, Spread, Expression, Hiss, Drive, ExpActive, MidiClock,
             DipLag, DipMix, DipRpm, DipDepth, DipWarp, DipBounce, DipHold, DipMoToByp,
             DirLag, DirMix, DirRpm, DirDepth, DirWarp, TapCtl, TapDiv3, Sweep,
             ClockDiv, MidiCh, SaveL, SaveR, BClock, BTouch, BRegen, BLeak, BDrag, BThrow, BCap, Bend, Params };

constexpr uint32_t gold = rgb(222, 194, 128), dark = rgb(24, 20, 10);
const Theme theme {
    {rgb(62, 64, 45), rgb(34, 36, 24), gold, rgb(182, 160, 106), gold, dark},
    {rgb(32, 32, 24), rgb(14, 14, 10), rgb(240, 226, 186), rgb(190, 162, 100), gold, dark},
    {rgb(72, 78, 38), rgb(26, 28, 12), rgb(14, 15, 7), rgb(222, 222, 198), rgb(204, 204, 172), rgb(204, 164, 88), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(250, 228, 168), rgb(204, 164, 88), rgb(110, 80, 34), rgb(30, 22, 10), 0},
    rgb(255, 70, 60)};

void pedal(Canvas& g, const Shown&, const int* y, int rows) {
    // the stepped double frame round the six knobs
    const int x0 = 5, x1 = g.w() - 6, y0 = y[0], y1 = y[2] - 1;
    for (int i = 0; i < 2; ++i) {
        const int d = i * 3, n = 7;
        const uint32_t c = i ? rgb(160, 136, 84) : gold;
        g.fill(x0 + d + n, y0 + d, x1 - x0 - 2 * (d + n), 1, c);
        g.fill(x0 + d + n, y1 - d, x1 - x0 - 2 * (d + n), 1, c);
        g.fill(x0 + d, y0 + d + n, 1, y1 - y0 - 2 * (d + n), c);
        g.fill(x1 - d - 1, y0 + d + n, 1, y1 - y0 - 2 * (d + n), c);
        for (int sx : {0, 1})
            for (int sy : {0, 1}) {
                const int cx = sx ? x1 - d - n - 1 : x0 + d, cy = sy ? y1 - d - n : y0 + d + n;
                g.fill(cx, cy, n + 1, 1, c);
                g.fill(sx ? x1 - d - n - 1 : x0 + d + n, sy ? y1 - d - n : y0 + d, 1, n + 1, c);
            }
    }
    const float cy = float(y[rows - 1]) + 14;
    for (int side : {0, 1}) { // the records
        const float cx = side ? float(g.w()) * 5 / 6 + 1 : float(g.w()) / 6 + 1;
        g.disc(cx, cy, 24, rgb(14, 14, 16));
        for (int r = 18; r < 24; r += 3) g.ring(cx, cy, float(r), 0.8f, rgb(84, 84, 78), 0.8f);
        g.disc(cx, cy, 16, side ? rgb(190, 152, 80) : rgb(206, 34, 38));
    }
}

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Tone, "TONE"), knob(Lag, "LAG"), knob(MixKnob, "MIX")},
        {knob(Rpm, "RPM"), knob(Depth, "DEPTH"), knob(Warp, "WARP")},
        {choice(TapDiv, "TAP DIV", "1/3", "2/6", "4/8"), choice(ShapeA, "RISE", "SINE", "TRI", "SQR"), choice(ShapeB, "FALL", "SQR", "TRI", "SINE")},
        {foot(Tap, "TAP / HOLD", false), choice(Preset, "PRESET", "L", "LIVE", "R"), foot(Engage, "BYPASS", true)}},
     {60, 60, 38, 42}, -1, nullptr, 0, pedal},
    {"HIDDEN", Side::Dark, 2, {
        {knob(Ramp, "RAMP"), knob(Comp, "COMP TRIM"), knob(Spread, "SPREAD")},
        {knob(Hiss, "HISS"), knob(Drive, "DRIVE"), knob(Expression, "EXPRESSION")}},
     {100, 100}},
    {"DIPS", Side::Dips, 0, {}, {}},
    {"BENT", Side::Board, 3, {
        {knob(BClock, "Clock"), knob(BTouch, "Touch"), knob(BRegen, "Regen")},
        {knob(BLeak, "Leak"), knob(BDrag, "Drag"), knob(BThrow, "Throw")},
        {choice(BCap, "Cap", "Stock", "Slow", "Audio"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
    {"MIDI", Side::Dark, 2, {
        {list(ClockDiv, "CLOCK DIV"), choice(MidiClock, "MPC TEMPO", "IGNORE", "FOLLOW"), list(MidiCh, "MIDI CH")},
        {toggle(ExpActive, "EXP ON"), toggle(SaveL, "SAVE L"), toggle(SaveR, "SAVE R")}},
     {100, 100}},
};
const Dip dips[16] {
    {DipLag, "LAG", "Ramp and expression move LAG"},
    {DipMix, "MIX", "Ramp and expression move MIX"},
    {DipRpm, "RPM", "Ramp and expression move RPM"},
    {DipDepth, "DEPTH", "Ramp and expression move DEPTH"},
    {DipWarp, "WARP", "Ramp and expression move WARP"},
    {DipBounce, "BOUNCE", "On: back and forth. Off: one ramp each time"},
    {DipHold, "HOLD", "TAP / HOLD holds instead of tapping"},
    {DipMoToByp, "MOTOBYP", "Momentary bypass"},
    {DirLag, "DIR LAG", "Which way the ramp moves LAG", "RISE", "FALL"},
    {DirMix, "DIR MIX", "Which way the ramp moves MIX", "RISE", "FALL"},
    {DirRpm, "DIR RPM", "Which way the ramp moves RPM", "RISE", "FALL"},
    {DirDepth, "DIR DEPTH", "Which way the ramp moves DEPTH", "RISE", "FALL"},
    {DirWarp, "DIR WARP", "Which way the ramp moves WARP", "RISE", "FALL"},
    {TapCtl, "TAP CTL", "Taps set the RPM, or the ramp time", "RPM", "RAMP"},
    {TapDiv3, "TAP DIV", "What the TAP DIV toggle counts", "1 2 4", "3 6 8"},
    {Sweep, "SWEEP", "Bottom: 0 to the knob. Top: the knob to full", "BOTTOM", "TOP"},
};
} // namespace
constexpr Spec vinylz {&theme, pages, 5, Params, Tap, {{-1, Rpm}, {Engage, -1}}, dips, {"ASSIGN", "DIRECTION"}};
KIT_PANEL(vinylz)

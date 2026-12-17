// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Weepz, GreasyCratez's effect: a chorus of two, four or six voices. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Voices, Rate, Depth, Sorrow, Wobble, Spread, Tone, Mix, Xtal, Finger, Regen, Leak, Starve, Square,
             Wiring, Bend, Engage, Patch, Params };

const Theme theme {
    {rgb(244, 160, 192), rgb(220, 124, 164), rgb(72, 24, 56), rgb(85, 33, 66), rgb(120, 32, 92), rgb(255, 255, 255)},
    {rgb(64, 28, 80), rgb(38, 14, 50), rgb(246, 244, 240), rgb(184, 173, 184), rgb(96, 216, 224), rgb(20, 18, 22)},
    {rgb(44, 42, 50), rgb(24, 23, 28), rgb(16, 16, 20), rgb(240, 160, 48), rgb(200, 196, 204), rgb(240, 160, 192), rgb(80, 184, 232)},
    {Cap::Smooth, rgb(96, 216, 216), rgb(32, 156, 164), rgb(8, 72, 76), rgb(255, 255, 255), rgb(12, 48, 56)},
    rgb(96, 224, 240),
    &wordmark, rgb(255, 255, 255), rgb(104, 32, 72)};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Mix, "MIX"), knob(Depth, "DEPTH"), knob(Rate, "RATE")},
        {knob(Sorrow, "SORROW"), knob(Wobble, "WOBBLE"), knob(Spread, "SPREAD")},
        {knob(Tone, "TONE"), choice(Voices, "VOICES", "2", "4", "6"), knob(Level, "LEVEL")},
        {none(), wordmark_of("WEEPZ"), foot(Engage, "ENGAGE", true)}},
     {54, 54, 54, 38}},
    {"BENT", Side::Board, 3, {
        {knob(Xtal, "Xtal"), knob(Finger, "Finger"), knob(Regen, "Regen")},
        {knob(Leak, "Leak"), knob(Starve, "Starve"), knob(Square, "Square")},
        {choice(Wiring, "Wiring", "Stock", "Swap", "Flip"), choice(Patch, "Patch", "Norm", "Vibe", "Bloom"), toggle(Bend, "BEND")}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec weepz {&theme, pages, 2, Params, Engage, {{-1, Rate}, {Engage, -1}}};
KIT_PANEL(weepz)

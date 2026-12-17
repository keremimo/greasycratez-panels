// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Junkz, GreasyCratez's effect: a compressor that blends into a vibrato. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Vol, Tone, Comp, Speed, Depth, Wave, On, Input, Width, Mix, Clock, Wow, Hiss, Sag, Flutter, Expand,
             Filter, Bend, Params };

const Theme theme {
    {rgb(216, 40, 40), rgb(168, 20, 24), rgb(255, 244, 228), rgb(255, 244, 228), rgb(80, 216, 224), rgb(20, 18, 22)},
    {rgb(92, 24, 32), rgb(54, 12, 18), rgb(246, 244, 240), rgb(191, 172, 171), rgb(80, 216, 224), rgb(20, 18, 22)},
    {rgb(148, 36, 42), rgb(52, 14, 18), rgb(36, 10, 14), rgb(255, 232, 214), rgb(244, 196, 186), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(60, 58, 58), rgb(34, 32, 32), rgb(10, 8, 8), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 96, 64),
    &wordmark, rgb(112, 240, 248), rgb(16, 64, 76), Art::Dome, rgb(192, 128, 72), rgb(92, 48, 24)};

const Page pages[] {
    {"PEDAL", Side::Face, 3, {
        {knob(Vol, "VOL"), knob(Comp, "COMP > LO-FI"), knob(Tone, "TONE")},
        {knob(Speed, "SPEED"), knob(Depth, "DEPTH"), choice(Wave, "WAVE", "SINE", "TRI", "SQUARE")},
        {none(), wordmark_of("JUNKZ"), foot(On, "ENGAGE", true)}},
     {60, 60, 42}},
    {"DECK", Side::Dark, 1, {
        {knob(Input, "INPUT"), knob(Width, "WIDTH"), knob(Mix, "MIX")}},
     {60}},
    {"BENT", Side::Board, 3, {
        {knob(Clock, "Clock"), knob(Wow, "Wow"), knob(Hiss, "Hiss")},
        {knob(Sag, "Sag"), knob(Flutter, "Flutter"), knob(Expand, "Expand")},
        {knob(Filter, "Filter"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec junkz {&theme, pages, 3, Params, On, {{-1, Comp}, {On, -1}}};
KIT_PANEL(junkz)

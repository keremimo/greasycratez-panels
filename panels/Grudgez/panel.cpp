// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Grudgez, GreasyCratez's effect: a ring modulator. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Freq, LPF, Mix, Wave, Range, Engage, Sync, Width, Bleed, EXP, EXPTarget, EXPRange, Carrier,
             FilterOnly, Drift, Jab, Overload, Leak, Stair, Detune, Gen, Bend, Params };

const Theme theme {
    {rgb(192, 190, 186), rgb(164, 162, 158), rgb(26, 26, 26), rgb(56, 56, 55), rgb(154, 72, 24), rgb(255, 255, 255)},
    {rgb(74, 44, 28), rgb(42, 24, 15), rgb(246, 244, 240), rgb(186, 177, 170), rgb(240, 160, 112), rgb(20, 18, 22)},
    {rgb(150, 70, 30), rgb(54, 24, 10), rgb(32, 13, 6), rgb(250, 228, 208), rgb(242, 210, 184), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(58, 58, 62), rgb(32, 32, 36), rgb(8, 8, 10), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 160, 48),
    &wordmark, rgb(38, 38, 38), rgb(38, 38, 38)};

const Page pages[] {
    {"PEDAL", Side::Face, 3, {
        {knob(Freq, "FREQ"), knob(Mix, "MIX"), knob(LPF, "LPF")},
        {knob(Level, "LEVEL"), choice(Wave, "WAVE", "SQ", "SI"), choice(Range, "RANGE", "HI", "LO")},
        {none(), wordmark_of("GRUDGEZ"), foot(Engage, "BYPASS", true)}},
     {60, 60, 42}},
    {"DECK", Side::Dark, 3, {
        {knob(Width, "WIDTH"), knob(Bleed, "BLEED"), knob(EXP, "EXP")},
        {knob(EXPRange, "EXP RANGE"), choice(EXPTarget, "EXP TARGET", "OSC", "FILTER", "BOTH"), choice(Carrier, "CARRIER", "OSC", "SELF")},
        {toggle(Sync, "SYNC"), toggle(FilterOnly, "FILTER ONLY"), none()}},
     {60, 60, 38}},
    {"BENT", Side::Board, 3, {
        {knob(Drift, "Drift"), knob(Jab, "Jab"), knob(Overload, "Overload")},
        {knob(Leak, "Leak"), knob(Stair, "Stair"), knob(Detune, "Detune")},
        {choice(Gen, "Gen", "Sine", "Tri", "Saw"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec grudgez {&theme, pages, 3, Params, Engage, {{-1, Freq}, {Engage, -1}}};
KIT_PANEL(grudgez)

// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Sinewz, GreasyCratez's effect: an LFO into a dirty band-pass or a chop. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Bias, Freq, Depth, Wave, Mode, Bypass, Mix, Reso, Drive, Dirt, Width, Shape, Register, Sync,
             Smooth, Leak, Starve, Scream, Fold, Spit, Bleed, Chip, Bend, Params };

const Theme theme {
    {rgb(196, 198, 200), rgb(164, 166, 168), rgb(22, 22, 24), rgb(63, 64, 66), rgb(184, 28, 28), rgb(255, 255, 255)},
    {rgb(38, 38, 40), rgb(18, 18, 20), rgb(246, 244, 240), rgb(176, 175, 173), rgb(240, 72, 72), rgb(20, 18, 22)},
    {rgb(78, 82, 92), rgb(36, 38, 44), rgb(22, 24, 28), rgb(236, 236, 232), rgb(196, 198, 202), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(240, 80, 80), rgb(208, 32, 32), rgb(96, 8, 8), rgb(255, 255, 255), rgb(42, 4, 4)},
    rgb(255, 48, 48),
    &wordmark, rgb(22, 22, 24), rgb(22, 22, 24)};

const Page pages[] {
    {"PEDAL", Side::Face, 3, {
        {knob(Level, "LEVEL"), knob(Bias, "BIAS"), knob(Freq, "FREQ")},
        {knob(Depth, "DEPTH"), list(Wave, "WAVE"), toggle(Mode, "VCF")},
        {none(), wordmark_of("SINEWZ"), foot_off(Bypass, "BYPASS")}},
     {60, 60, 42}},
    {"DECK", Side::Dark, 3, {
        {knob(Drive, "DRIVE"), knob(Dirt, "DIRT"), knob(Mix, "MIX")},
        {knob(Reso, "RESO"), knob(Shape, "SHAPE"), knob(Smooth, "SMOOTH")},
        {knob(Width, "WIDTH"), choice(Register, "REGISTER", "LOW", "WIDE", "HIGH"), toggle(Sync, "SYNC")}},
     {60, 60, 60}},
    {"BENT", Side::Board, 3, {
        {knob(Leak, "Leak"), knob(Starve, "Starve"), knob(Scream, "Scream")},
        {knob(Fold, "Fold"), knob(Spit, "Spit"), knob(Bleed, "Bleed")},
        {choice(Chip, "Chip", "Stock", "Wide", "Chaos"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec sinewz {&theme, pages, 3, Params, Bypass, {{-1, Freq}, {Bypass, -1, true}}};
KIT_PANEL(sinewz)

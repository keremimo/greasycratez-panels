// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Stadiumz, GreasyCratez's effect: a 1980s belt-clip headphone amp with a doubler and an echo. Colours and order
// from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Effects, Mode, Input, Sustain, Treble, Cab, Gate, Rate, Depth, Delay, Width, Echo, Time, Regen,
             Mix, Clock, Starve, Pump, Howl, Fold, Warble, Voice, Bend, Params };

constexpr uint32_t amber = rgb(255, 190, 84);
const Theme theme {
    {rgb(66, 44, 112), rgb(20, 14, 38), rgb(246, 244, 238), rgb(190, 184, 208), amber, rgb(32, 18, 8)},
    {rgb(40, 38, 52), rgb(18, 17, 26), rgb(246, 244, 238), rgb(184, 180, 198), amber, rgb(32, 18, 8)},
    {rgb(72, 42, 132), rgb(38, 20, 78), rgb(15, 8, 32), rgb(226, 214, 250), rgb(194, 180, 226), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(240, 214, 152), rgb(190, 158, 96), rgb(92, 72, 38), rgb(30, 22, 12), rgb(30, 22, 12)},
    rgb(255, 46, 40),
    &wordmark, amber, amber};

const Page pages[] {
    {"AMP", Side::Face, 3, {
        {knob(Input, "INPUT"), knob(Sustain, "SUSTAIN"), knob(Treble, "TREBLE")},
        {knob(Cab, "CAB"), knob(Gate, "GATE"), knob(Level, "LEVEL")},
        {list(Mode, "MODE"), wordmark_of("STADIUMZ"), list(Effects, "EFFECTS")}},
     {62, 62, 52}},
    {"ECHO", Side::Dark, 3, {
        {knob(Rate, "RATE"), knob(Depth, "DEPTH"), knob(Delay, "DELAY")},
        {knob(Width, "WIDTH"), knob(Echo, "ECHO"), knob(Time, "TIME")},
        {knob(Regen, "REGEN"), knob(Mix, "MIX"), none()}},
     {60, 60, 60}},
    {"BENT", Side::Board, 3, {
        {knob(Clock, "Clock"), knob(Starve, "Starve"), knob(Pump, "Pump")},
        {knob(Howl, "Howl"), knob(Fold, "Fold"), knob(Warble, "Warble")},
        {choice(Voice, "Voice", "LED", "Diode", "Fuzz"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec stadiumz {&theme, pages, 3, Params, -1, {{-1, Mode}, {-1, Effects}}};
KIT_PANEL(stadiumz)

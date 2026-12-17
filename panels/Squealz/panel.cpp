// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Squealz, GreasyCratez's effect: a gated fuzz that oscillates. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Vol, Gate, Comp, Drive, Stab, On, Input, Subs, Tone, Mix, Battery, HotGe, BigCap, XTalk, Finger, Scratch,
             Pair, Bend, Params };

const Theme theme {
    {rgb(18, 112, 98), rgb(10, 76, 66), rgb(255, 244, 220), rgb(221, 223, 201), rgb(248, 216, 72), rgb(20, 18, 22)},
    {rgb(22, 80, 76), rgb(12, 50, 48), rgb(246, 244, 240), rgb(173, 187, 183), rgb(248, 216, 72), rgb(20, 18, 22)},
    {rgb(138, 98, 124), rgb(46, 28, 40), rgb(28, 16, 24), rgb(248, 232, 242), rgb(234, 210, 224), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(56, 58, 58), rgb(30, 32, 32), rgb(8, 10, 10), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 64, 64),
    &wordmark, rgb(240, 72, 56), rgb(255, 240, 200), Art::Dome, rgb(240, 144, 48), rgb(248, 216, 72)};

const Page pages[] {
    {"PEDAL", Side::Face, 3, {
        {knob(Vol, "VOL"), knob(Gate, "GATE"), knob(Comp, "COMP")},
        {knob(Drive, "DRIVE"), knob(Stab, "STAB"), list(Subs, "SUBS")},
        {none(), wordmark_of("SQUEALZ"), foot(On, "ON", true)}},
     {60, 60, 42}},
    {"DECK", Side::Dark, 1, {
        {knob(Input, "INPUT"), knob(Tone, "TONE"), knob(Mix, "MIX")}},
     {60}},
    {"BENT", Side::Board, 3, {
        {knob(Battery, "Battery"), knob(HotGe, "Hot Ge"), knob(BigCap, "Big Cap")},
        {knob(XTalk, "X-Talk"), knob(Finger, "Finger"), knob(Scratch, "Scratch")},
        {choice(Pair, "Pair", "Ge", "Si", "Ge+Si"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec squealz {&theme, pages, 3, Params, On, {{-1, Drive}, {On, -1}}};
KIT_PANEL(squealz)

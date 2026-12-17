// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Growlz, GreasyCratez's effect: a bass preamp. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Blend, Treble, Presence, Drive, Mid, Bass, MidShift, BassShift, Boost, Pad, Engage, Input, Tight,
             Air, Width, Bias, Sag, Bark, Leak, Wow, Rasp, Route, Bend, Params };

const Theme theme {
    {rgb(70, 68, 63), rgb(44, 43, 40), rgb(248, 224, 96), rgb(187, 170, 82), rgb(240, 208, 64), rgb(20, 18, 22)},
    {rgb(34, 33, 30), rgb(18, 17, 15), rgb(246, 244, 240), rgb(176, 174, 170), rgb(240, 208, 64), rgb(20, 18, 22)},
    {rgb(92, 74, 28), rgb(22, 20, 16), rgb(14, 12, 10), rgb(236, 214, 150), rgb(190, 170, 120), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(60, 58, 54), rgb(34, 33, 30), rgb(12, 12, 10), rgb(248, 224, 96), rgb(0, 0, 0)},
    rgb(255, 80, 64),
    &wordmark, rgb(248, 224, 96), rgb(248, 224, 96)};

const Page pages[] {
    {"PEDAL", Side::Face, 3, {
        {knob(Level, "LEVEL"), knob(Blend, "BLEND"), knob(Drive, "DRIVE")},
        {knob(Bass, "BASS"), knob(Mid, "MID"), knob(Treble, "TREBLE")},
        {knob(Presence, "PRESENCE"), wordmark_of("GROWLZ"), foot(Engage, "BYPASS", true)}},
     {60, 60, 60}},
    {"DECK", Side::Dark, 3, {
        {knob(Input, "INPUT"), knob(Tight, "TIGHT"), knob(Air, "AIR")},
        {knob(Width, "WIDTH"), toggle(Pad, "PAD"), toggle(Boost, "BOOST")},
        {toggle(MidShift, "MID SHIFT"), toggle(BassShift, "BASS SHIFT"), none()}},
     {60, 60, 38}},
    {"BENT", Side::Board, 3, {
        {knob(Bias, "Bias"), knob(Sag, "Sag"), knob(Bark, "Bark")},
        {knob(Leak, "Leak"), knob(Wow, "Wow"), knob(Rasp, "Rasp")},
        {choice(Route, "Route", "Stock", "Pre", "Both"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec growlz {&theme, pages, 3, Params, Engage, {{-1, Drive}, {Engage, -1}}};
KIT_PANEL(growlz)

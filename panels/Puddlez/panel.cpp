// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Puddlez, GreasyCratez's effect: a random vibrato and chorus with a low-pass gate. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Rate, Damp, Depth, LPG, Mix, Engage, Delay, Width, LPGAdj, Input, Sync, Flood, Wander, Undertow,
             Silt, Snap, Surge, Gen, Bend, Params };

const Theme theme {
    {rgb(188, 188, 186), rgb(160, 160, 158), rgb(26, 28, 28), rgb(56, 57, 57), rgb(24, 108, 100), rgb(255, 255, 255)},
    {rgb(30, 68, 66), rgb(16, 42, 41), rgb(246, 244, 240), rgb(175, 184, 180), rgb(144, 224, 208), rgb(20, 18, 22)},
    {rgb(104, 168, 160), rgb(24, 66, 62), rgb(12, 38, 36), rgb(240, 252, 248), rgb(214, 238, 230), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(58, 58, 62), rgb(32, 32, 36), rgb(8, 8, 10), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(112, 240, 224),
    &wordmark, rgb(42, 44, 44), rgb(42, 44, 44)};

const Page pages[] {
    {"PEDAL", Side::Face, 3, {
        {knob(Rate, "RATE"), knob(Damp, "DAMP"), knob(Depth, "DEPTH")},
        {knob(LPG, "LPG"), knob(Mix, "MIX"), knob(Level, "LEVEL")},
        {none(), wordmark_of("PUDDLEZ"), foot(Engage, "BYPASS", true)}},
     {60, 60, 42}},
    {"DECK", Side::Dark, 2, {
        {knob(Delay, "DELAY"), knob(Width, "WIDTH"), knob(LPGAdj, "LPG ADJ")},
        {choice(Input, "INPUT", "BOOST", "FLAT", "PAD"), toggle(Sync, "SYNC"), none()}},
     {60, 38}},
    {"BENT", Side::Board, 3, {
        {knob(Flood, "Flood"), knob(Wander, "Wander"), knob(Undertow, "Undertow")},
        {knob(Silt, "Silt"), knob(Snap, "Snap"), knob(Surge, "Surge")},
        {choice(Gen, "Gen", "Stock", "Walk", "Rails"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec puddlez {&theme, pages, 3, Params, Engage, {{-1, Rate}, {Engage, -1}}};
KIT_PANEL(puddlez)

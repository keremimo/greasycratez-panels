// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Slicez, GreasyCratez's effect: a pattern slicer in time with the MPC. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Balance, Tempo, Attack, Duty, Variation, Type, Engage, Sync, Speed, Swing, Output, Makeup, Tap,
             Skip, Smear, Stick, Xtal, Crush, Bleed, Chip, Bend, Params };

const Theme theme {
    {rgb(16, 122, 108), rgb(8, 82, 74), rgb(255, 255, 255), rgb(221, 234, 232), rgb(240, 240, 240), rgb(20, 18, 22)},
    {rgb(34, 38, 40), rgb(16, 19, 20), rgb(246, 244, 240), rgb(175, 175, 173), rgb(72, 200, 184), rgb(20, 18, 22)},
    {rgb(22, 104, 74), rgb(8, 46, 34), rgb(6, 30, 22), rgb(220, 244, 232), rgb(186, 222, 206), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(58, 60, 62), rgb(32, 34, 36), rgb(10, 10, 12), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 64, 64),
    &wordmark, rgb(255, 255, 255), rgb(255, 255, 255), Art::Band, rgb(28, 36, 38), rgb(12, 18, 20)};

const Page pages[] {
    {"PEDAL", Side::Face, 3, {
        {knob(Balance, "BALANCE"), knob(Attack, "ATTACK"), knob(Duty, "DUTY")},
        {knob(Tempo, "TEMPO"), list(Variation, "VARIATION"), list(Type, "TYPE")},
        {none(), wordmark_of("SLICEZ"), foot(Engage, "ENGAGE", true)}},
     {60, 60, 42}},
    {"DECK", Side::Dark, 3, {
        {knob(Swing, "SWING"), knob(Level, "LEVEL"), choice(Speed, "SPEED", "HALF", "NORMAL", "DOUBLE")},
        {list(Output, "OUTPUT"), toggle(Sync, "SYNC"), none()},
        {toggle(Makeup, "MAKEUP"), toggle(Tap, "TAP"), none()}},
     {60, 44, 38}},
    {"BENT", Side::Board, 3, {
        {knob(Skip, "Skip"), knob(Smear, "Smear"), knob(Stick, "Stick")},
        {knob(Xtal, "Xtal"), knob(Crush, "Crush"), knob(Bleed, "Bleed")},
        {choice(Chip, "Chip", "Stock", "Back", "Dice"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec slicez {&theme, pages, 3, Params, Engage, {{-1, Type}, {Engage, -1}}};
KIT_PANEL(slicez)

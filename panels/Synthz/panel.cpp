// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Synthz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(86, 65, 119), rgb(57, 40, 85), rgb(255, 255, 255), rgb(200, 194, 209), rgb(200, 160, 132), rgb(16, 16, 18)},
    {rgb(46, 35, 67), rgb(23, 14, 41), rgb(255, 255, 255), rgb(189, 186, 195), rgb(200, 160, 132), rgb(16, 16, 18)},
    {rgb(56, 19, 34), rgb(28, 10, 17), rgb(15, 6, 9), rgb(211, 203, 206), rgb(187, 175, 180), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(1, "DRY"), knob(2, "SYNTH"), knob(3, "CTRL 1")},
        {knob(4, "CTRL 2"), list(5, "VOICE"), foot(6, "ENGAGE", true)}},
     {61, 61}, -1, picture, 78},
    {"PEDAL 2", Side::Dark, 3, {
        {knob(0, "LEVEL"), knob(7, "TONE"), knob(8, "RESO")},
        {knob(9, "DRIVE"), knob(10, "ATTACK"), knob(11, "CHORUS")},
        {knob(12, "SPACE"), knob(13, "SPREAD"), none()}},
     {66, 66, 66}},
    {"BENT", Side::Board, 3, {
        {knob(14, "SLIP"), knob(15, "BLEED"), knob(16, "DRIFT")},
        {knob(17, "CLOCK"), knob(18, "HUM"), knob(19, "CROSS")},
        {choice(20, "RAILS", "Stock", "Sag", "Hot"), toggle(21, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 3, 22, 6, {{-1, -1}, {6, -1}}, nullptr, {"", ""}, 1};
} // namespace
KIT_PANEL(panel)

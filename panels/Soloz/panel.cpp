// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Soloz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(92, 89, 92), rgb(62, 60, 62), rgb(255, 255, 255), rgb(216, 215, 216), rgb(226, 215, 75), rgb(16, 16, 18)},
    {rgb(64, 62, 67), rgb(39, 37, 41), rgb(255, 255, 255), rgb(194, 194, 195), rgb(226, 215, 75), rgb(16, 16, 18)},
    {rgb(62, 28, 34), rgb(32, 14, 17), rgb(18, 8, 9), rgb(213, 205, 206), rgb(189, 178, 180), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(226, 215, 75)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {choice(6, "MODEL", "Guitar", "Bass"), knob(1, "DRY"), knob(2, "SYNTH")},
        {knob(3, "SENS"), knob(4, "CTRL"), foot(8, "ENGAGE", true)}},
     {61, 61}, -1, picture, 78},
    {"PEDAL 2", Side::Dark, 3, {
        {list(7, "TYPE"), knob(5, "EXP"), knob(9, "CUTOFF")},
        {knob(10, "RESO"), knob(11, "GLIDE"), knob(0, "LEVEL")},
        {knob(12, "DRIVE"), knob(13, "RELEASE"), knob(14, "WIDTH")}},
     {66, 66, 66}},
    {"BENT", Side::Board, 3, {
        {knob(15, "DIVIDE"), knob(16, "DRIFT"), knob(17, "STARVE")},
        {knob(18, "CLOCK"), knob(19, "BLEED"), knob(20, "GLITCH")},
        {choice(21, "CHIP", "Stock", "Fold", "Ring"), toggle(22, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 3, 23, 8, {{-1, -1}, {8, -1}}, nullptr, {"", ""}, 1};
} // namespace
KIT_PANEL(panel)

// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Cryoz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(103, 100, 96), rgb(75, 73, 69), rgb(255, 255, 255), rgb(232, 231, 231), rgb(189, 167, 150), rgb(16, 16, 18)},
    {rgb(74, 77, 83), rgb(47, 50, 55), rgb(255, 255, 255), rgb(196, 198, 199), rgb(166, 136, 113), rgb(16, 16, 18)},
    {rgb(66, 34, 40), rgb(33, 17, 21), rgb(18, 9, 12), rgb(213, 206, 208), rgb(191, 180, 182), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(2, "SPACE"), knob(1, "RATE"), knob(3, "LEVEL")},
        {knob(4, "DEPTH"), knob(5, "MIX"), foot(7, "ENGAGE", true)}},
     {61, 61}, -1, picture, 78},
    {"PEDAL 2", Side::Dark, 3, {
        {knob(6, "FEEDBACK"), list(8, "SYNC"), knob(9, "WIDTH")},
        {knob(11, "GRIT"), knob(12, "DAMP"), knob(13, "LOW KEEP")},
        {choice(10, "VOICING", "First", "Second"), none(), none()}},
     {66, 66, 66}},
    {"MORE", Side::Dark, 2, {
        {knob(14, "NOISE"), knob(15, "DUCK"), knob(0, "OUTPUT")},
        {toggle(16, "TAILS"), toggle(17, "FREEZE"), none()}},
     {80, 60}},
    {"BENT", Side::Board, 3, {
        {knob(18, "LIFT"), knob(19, "STARVE"), knob(20, "LEAK")},
        {knob(21, "SHUFFLE"), knob(22, "DRIFT"), knob(23, "WHINE")},
        {list(24, "LOOP"), toggle(25, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 4, 26, 7, {{-1, -1}, {7, -1}}, nullptr, {"", ""}, 1};
} // namespace
KIT_PANEL(panel)

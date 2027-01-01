// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Tritopz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(86, 106, 86), rgb(59, 76, 59), rgb(255, 255, 255), rgb(229, 232, 229), rgb(190, 168, 148), rgb(16, 16, 18)},
    {rgb(64, 76, 67), rgb(39, 48, 41), rgb(255, 255, 255), rgb(194, 197, 195), rgb(168, 137, 111), rgb(16, 16, 18)},
    {rgb(62, 33, 34), rgb(32, 17, 17), rgb(18, 9, 9), rgb(213, 206, 206), rgb(189, 180, 180), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(4, "LEFT"), knob(5, "CENTER"), knob(6, "RIGHT")},
        {toggle(8, "SWIRL"), knob(1, "MIX"), foot(7, "ON", true)}},
     {61, 61}, -1, picture, 78},
    {"PEDAL 2", Side::Dark, 3, {
        {knob(2, "RATE"), knob(3, "DETUNE"), knob(10, "DELAY")},
        {knob(11, "TONE"), knob(12, "OFFSET"), knob(13, "DET MIX")},
        {knob(0, "LEVEL"), choice(9, "SYNC", "Free", "Sync"), none()}},
     {66, 66, 66}},
    {"MORE", Side::Dark, 2, {
        {knob(14, "MIX ENV"), knob(15, "RATE ENV"), knob(18, "LOW KEEP")},
        {knob(19, "GRIT"), knob(20, "WIDTH"), choice(16, "SWIRL TYPE", "Phase", "Shift")}},
     {80, 80}},
    {"MORE 2", Side::Dark, 2, {
        {list(17, "VOICING"), toggle(21, "RETRIGGER"), toggle(22, "KILL DRY")},
        {toggle(23, "TAILS"), none(), none()}},
     {80, 60}},
    {"BENT", Side::Board, 3, {
        {knob(24, "STUCK CLK"), knob(25, "COLLAPSE"), knob(26, "LEAK")},
        {knob(27, "SLIP"), knob(28, "LOCK"), knob(29, "COMPANDER")},
        {knob(30, "FEED"), toggle(31, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 5, 32, 7, {{-1, -1}, {7, -1}}, nullptr, {"", ""}, 1};
} // namespace
KIT_PANEL(panel)

// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Lagz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(208, 208, 207), rgb(160, 160, 158), rgb(16, 16, 18), rgb(53, 53, 54), rgb(36, 94, 131), rgb(255, 255, 255)},
    {rgb(60, 76, 93), rgb(35, 49, 63), rgb(255, 255, 255), rgb(193, 197, 202), rgb(95, 146, 177), rgb(16, 16, 18)},
    {rgb(61, 34, 44), rgb(31, 17, 22), rgb(17, 9, 12), rgb(212, 206, 209), rgb(189, 180, 183), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(39, 107, 149)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {choice(15, "LOCK", "Free", "Note", "Sync"), choice(12, "BYPASS MODE", "True", "Gate", "Trail"), list(11, "LEFT")},
        {choice(10, "PROG", "Grain", "TDL", "Tape"), knob(4, "P1"), foot(14, "ENGAGE", true)}},
     {61, 61}, -1, picture, 78},
    {"PEDAL 2", Side::Dark, 3, {
        {toggle(13, "HOLD"), knob(1, "MOD"), knob(2, "CLOCK")},
        {knob(3, "VOLUME"), knob(5, "P2"), knob(6, "MIX")},
        {knob(7, "LOOP"), knob(8, "FEED"), knob(9, "TONE")}},
     {66, 66, 66}},
    {"PEDAL 3", Side::Dark, 2, {
        {knob(16, "STEREO"), knob(17, "DUCK"), knob(18, "LOW CUT")},
        {knob(0, "LEVEL"), none(), none()}},
     {80, 80}},
    {"BENT", Side::Board, 3, {
        {knob(19, "SLIP"), knob(20, "BIT"), knob(21, "CROSS")},
        {knob(22, "TABLE"), knob(23, "LATE"), knob(24, "LEAK")},
        {choice(25, "LINE", "Low", "Mid", "High"), toggle(26, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 4, 27, 14, {{-1, -1}, {14, -1}}, nullptr, {"", ""}, 1};
} // namespace
KIT_PANEL(panel)

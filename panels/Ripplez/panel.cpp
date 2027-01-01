// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Ripplez, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(168, 169, 171), rgb(136, 137, 139), rgb(16, 16, 18), rgb(26, 26, 28), rgb(16, 16, 18), rgb(255, 255, 255)},
    {rgb(59, 69, 92), rgb(34, 43, 62), rgb(255, 255, 255), rgb(192, 195, 202), rgb(142, 142, 143), rgb(16, 16, 18)},
    {rgb(60, 31, 44), rgb(30, 16, 22), rgb(16, 9, 12), rgb(212, 206, 209), rgb(189, 179, 183), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(5, "SPREAD"), knob(6, "TAPER"), toggle(8, "FREEZE")},
        {knob(1, "MIX"), knob(2, "TAPS"), foot(7, "ENGAGE", true)}},
     {61, 61}, -1, picture, 78},
    {"PEDAL 2", Side::Dark, 3, {
        {knob(3, "LENGTH"), knob(4, "FEEDBACK"), list(12, "CHOP")},
        {knob(13, "SPEED"), knob(11, "PREDELAY"), knob(10, "SLURM")},
        {knob(9, "TONE"), knob(15, "WIDTH"), choice(16, "SYNC", "Free", "Sync")}},
     {66, 66, 66}},
    {"MORE", Side::Dark, 2, {
        {list(14, "SENS"), knob(17, "LOW CUT"), knob(18, "DUCK")},
        {knob(0, "LEVEL"), toggle(20, "TAILS"), toggle(19, "KILL DRY")}},
     {80, 80}},
    {"BENT", Side::Board, 3, {
        {knob(21, "SHUFFLE"), knob(22, "STUCK CHOP"), knob(23, "DRAG")},
        {knob(24, "JAM"), knob(25, "MISSING"), knob(26, "INVERT")},
        {knob(27, "STARVE"), toggle(28, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 4, 29, 7, {{-1, -1}, {7, -1}}, nullptr, {"", ""}, 1};
} // namespace
KIT_PANEL(panel)

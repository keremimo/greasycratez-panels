// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Honkz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(59, 59, 58), rgb(34, 34, 34), rgb(255, 255, 255), rgb(192, 192, 192), rgb(239, 92, 52), rgb(16, 16, 18)},
    {rgb(52, 52, 51), rgb(29, 29, 28), rgb(255, 255, 255), rgb(190, 190, 190), rgb(239, 92, 52), rgb(16, 16, 18)},
    {rgb(58, 25, 28), rgb(29, 13, 14), rgb(16, 7, 8), rgb(212, 204, 205), rgb(188, 177, 178), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(239, 92, 52)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {choice(4, "BRASS", "1", "2"), choice(5, "HARMONIC", "1", "2"), knob(1, "BRASS VOL")},
        {knob(2, "SENSITIVITY"), knob(3, "BASS VOL"), foot(6, "ENGAGE", true)}},
     {61, 61}, -1, picture, 78},
    {"PEDAL 2", Side::Dark, 1, {
        {knob(0, "MASTER"), knob(7, "GATE"), none()}},
     {90}},
    {"MORE", Side::Dark, 2, {
        {knob(8, "TONE"), knob(9, "LOW KEEP"), knob(10, "OCTAVE")},
        {knob(11, "MIX"), none(), none()}},
     {80, 80}},
    {"BENT", Side::Board, 3, {
        {knob(12, "DENT"), knob(13, "SPIT"), knob(14, "PLUNGER")},
        {knob(15, "SQUAWK"), knob(16, "SUB"), knob(17, "SAG")},
        {knob(18, "DIODE"), toggle(19, "BENT"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 4, 20, 6, {{-1, -1}, {6, -1}}, nullptr, {"", ""}, 1};
} // namespace
KIT_PANEL(panel)

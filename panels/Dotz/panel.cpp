// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Dotz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(246, 241, 233), rgb(191, 187, 180), rgb(16, 16, 18), rgb(77, 75, 74), rgb(163, 84, 71), rgb(255, 255, 255)},
    {rgb(72, 55, 74), rgb(45, 31, 47), rgb(255, 255, 255), rgb(196, 191, 196), rgb(176, 108, 97), rgb(16, 16, 18)},
    {rgb(65, 26, 37), rgb(33, 13, 19), rgb(18, 7, 10), rgb(213, 205, 207), rgb(190, 177, 181), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(163, 84, 71)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(4, "TIME"), knob(2, "SIZE"), list(16, "DICE")},
        {toggle(10, "HOLD"), knob(1, "RATE"), foot(17, "ON", true)}},
     {61, 61}, -1, picture, 78},
    {"PEDAL 2", Side::Dark, 2, {
        {knob(3, "MIX"), knob(5, "PITCH"), knob(6, "SPACE")},
        {knob(12, "CH RATE"), knob(13, "CH SIZE"), knob(14, "CH TIME")}},
     {80, 80}},
    {"PEDAL 3", Side::Dark, 2, {
        {knob(15, "CH PITCH"), list(7, "DIRECTION"), list(8, "PITCH MODE")},
        {list(9, "ENVELOPE"), choice(11, "SYNC", "Free", "Sync"), toggle(20, "DRY VERB")}},
     {80, 80}},
    {"MORE", Side::Dark, 3, {
        {knob(18, "SPREAD"), knob(22, "FEEDBACK"), knob(23, "TONE")},
        {list(24, "SCALE"), knob(25, "DUCK"), knob(0, "LEVEL")},
        {choice(19, "STEPS", "Semis", "Fifths"), toggle(21, "MONO OUT"), none()}},
     {66, 66, 66}},
    {"BENT", Side::Board, 3, {
        {knob(26, "DICE STUCK"), knob(27, "HOLES"), knob(28, "JAM")},
        {knob(29, "LATCH"), knob(30, "NO ENV"), knob(31, "DOUBLE")},
        {knob(32, "SELF"), toggle(33, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 5, 34, 17, {{-1, -1}, {17, -1}}, nullptr, {"", ""}, 1};
} // namespace
KIT_PANEL(panel)

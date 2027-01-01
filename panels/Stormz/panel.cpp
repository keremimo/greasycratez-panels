// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Stormz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(47, 108, 154), rgb(24, 76, 114), rgb(255, 255, 255), rgb(224, 232, 238), rgb(141, 178, 205), rgb(16, 16, 18)},
    {rgb(42, 112, 159), rgb(21, 80, 120), rgb(255, 255, 255), rgb(239, 244, 247), rgb(157, 189, 212), rgb(16, 16, 18)},
    {rgb(56, 50, 74), rgb(28, 25, 37), rgb(15, 14, 20), rgb(211, 210, 215), rgb(187, 185, 193), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"BOX", Side::Face, 2, {
        {toggle(17, "LFO ON"), toggle(19, "TAP"), toggle(16, "RUN")},
        {toggle(20, "STEP ADV"), choice(12, "DIV", "1/16", "1/8", "1/4"), foot(18, "ENGAGE", true)}},
     {61, 61}, -1, picture, 78},
    {"BOX 2", Side::Dark, 3, {
        {choice(13, "MODE", "Auto", "Manual"), choice(14, "LENGTH", "2", "4"), choice(15, "LFO RANGE", "Low", "High")},
        {knob(1, "STEP 1"), knob(2, "STEP 2"), knob(6, "GLIDE")},
        {knob(0, "MIX OUT"), knob(10, "DIRECT LEVEL"), knob(9, "INPUT GAIN")}},
     {66, 66, 66}},
    {"BOX 3", Side::Dark, 2, {
        {knob(3, "STEP 3"), knob(4, "STEP 4"), knob(8, "LFO")},
        {knob(5, "TIME"), knob(7, "FEEDBACK"), knob(11, "DELAY LEVEL")}},
     {80, 80}},
    {"MORE", Side::Dark, 3, {
        {knob(21, "SEQ RATE"), knob(23, "TAP TEMPO"), knob(24, "LFO DEPTH")},
        {list(25, "LFO SHAPE"), knob(29, "WIDTH"), knob(26, "TONE")},
        {knob(32, "LOW CUT"), knob(27, "NOISE"), knob(28, "AGE")}},
     {66, 66, 66}},
    {"MORE 2", Side::Dark, 2, {
        {knob(30, "PING"), knob(31, "DUCK"), list(33, "RUNAWAY")},
        {choice(22, "SYNC", "MPC", "Tap"), none(), none()}},
     {80, 80}},
    {"BENT", Side::Board, 3, {
        {knob(34, "FINGER"), knob(35, "STUCK"), knob(36, "BIT ROT")},
        {knob(37, "CROSS"), knob(38, "STARVE"), knob(39, "COLD JOINT")},
        {list(40, "CHIP"), toggle(41, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 6, 42, 18, {{-1, -1}, {18, -1}}, nullptr, {"", ""}, 1};
} // namespace
KIT_PANEL(panel)

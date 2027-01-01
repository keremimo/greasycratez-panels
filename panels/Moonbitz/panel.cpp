// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Moonbitz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(219, 220, 222), rgb(168, 169, 171), rgb(16, 16, 18), rgb(55, 55, 57), rgb(164, 75, 45), rgb(255, 255, 255)},
    {rgb(68, 69, 72), rgb(42, 43, 45), rgb(255, 255, 255), rgb(195, 195, 196), rgb(197, 109, 78), rgb(16, 16, 18)},
    {rgb(64, 31, 36), rgb(32, 16, 18), rgb(18, 9, 10), rgb(213, 206, 207), rgb(190, 179, 181), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(188, 85, 49)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {toggle(15, "AMBIENCE"), toggle(14, "REPEATER"), toggle(13, "SEQUENCER")},
        {list(1, "STEP SIZE"), list(2, "MODE"), knob(3, "RATE")}},
     {61, 61}, -1, picture, 78},
    {"PEDAL 2", Side::Dark, 3, {
        {knob(5, "CRUSH"), knob(6, "SAMPLE RATE"), knob(4, "CLOCK")},
        {knob(7, "REPEAT LEVEL"), knob(8, "TIME"), knob(9, "FEEDBACK")},
        {knob(11, "DIFFUSION"), knob(10, "REVERB LEVEL"), knob(12, "FILTER")}},
     {66, 66, 66}},
    {"PEDAL 3", Side::Dark, 2, {
        {knob(0, "VOLUME"), toggle(16, "TAP"), toggle(17, "KILL DRY REP")},
        {toggle(18, "KILL DRY AMB"), none(), none()}},
     {80, 60}},
    {"SETUP", Side::Dark, 3, {
        {list(19, "SEQ CLOCK"), list(20, "DIVISION"), list(22, "CLOCK MOVES")},
        {knob(23, "STEP GLIDE"), knob(24, "WIDTH"), knob(25, "CLOCK NOISE")},
        {toggle(21, "STEP"), toggle(26, "TAILS"), none()}},
     {66, 66, 46}},
    {"BENT", Side::Board, 3, {
        {knob(27, "JITTER"), knob(28, "STUCK"), knob(29, "ROT")},
        {knob(30, "WHINE"), knob(31, "CROSS"), knob(32, "STARVE")},
        {knob(33, "SLIP"), toggle(34, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 5, 35, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, 1};
} // namespace
KIT_PANEL(panel)

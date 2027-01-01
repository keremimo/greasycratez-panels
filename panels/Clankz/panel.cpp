// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Clankz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(39, 40, 41), rgb(18, 19, 20), rgb(255, 255, 255), rgb(187, 188, 188), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(31, 31, 33), rgb(11, 11, 12), rgb(255, 255, 255), rgb(185, 185, 185), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(50, 17, 22), rgb(25, 9, 11), rgb(14, 5, 6), rgb(210, 203, 204), rgb(185, 174, 176), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {toggle(12, "DISTORTION"), knob(0, "MASTER"), knob(3, "BLEND")},
        {knob(2, "LEVEL"), knob(1, "DRIVE"), foot(13, "ENGAGE", true)}},
     {61, 61}, -1, picture, 78},
    {"PEDAL 2", Side::Dark, 2, {
        {knob(4, "BASS"), knob(5, "LO MIDS"), knob(6, "HI MIDS")},
        {knob(7, "TREBLE"), choice(8, "ATTACK", "Cut", "Flat", "Boost"), choice(9, "GRUNT", "Cut", "Flat", "Boost")}},
     {80, 80}},
    {"PEDAL 3", Side::Dark, 2, {
        {list(10, "LO MID FREQ"), list(11, "HI MID FREQ"), knob(14, "GATE")},
        {knob(15, "TIGHT"), none(), none()}},
     {80, 80}},
    {"MORE", Side::Dark, 2, {
        {knob(20, "INPUT"), knob(17, "CLEAN LP"), list(19, "CABINET")},
        {choice(18, "CLEAN PHASE", "Normal", "Flipped"), toggle(16, "KEEP LOWS"), none()}},
     {80, 80}},
    {"BENT", Side::Board, 3, {
        {knob(21, "LOOSE RIVET"), knob(22, "STARVE"), knob(23, "RING LEAK")},
        {knob(24, "RAIL SAG"), knob(25, "DEAD ZONE"), knob(26, "FOLD BACK")},
        {knob(27, "CHATTER"), toggle(28, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 5, 29, 13, {{-1, -1}, {13, -1}}, nullptr, {"", ""}, 1};
} // namespace
KIT_PANEL(panel)

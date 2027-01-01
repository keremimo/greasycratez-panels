// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Novaz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(189, 56, 84), rgb(145, 34, 56), rgb(255, 255, 255), rgb(249, 240, 242), rgb(214, 166, 176), rgb(16, 16, 18)},
    {rgb(177, 52, 78), rgb(135, 30, 52), rgb(255, 255, 255), rgb(241, 225, 228), rgb(207, 152, 163), rgb(16, 16, 18)},
    {rgb(110, 26, 41), rgb(55, 13, 21), rgb(30, 7, 12), rgb(223, 205, 208), rgb(206, 177, 182), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {toggle(10, "STRETCH"), list(1, "PRESET"), knob(4, "LENGTH")},
        {list(5, "MODE"), knob(6, "DEPTH"), foot(13, "ENGAGE", true)}},
     {61, 61}, -1, picture, 78},
    {"PEDAL 2", Side::Dark, 2, {
        {knob(7, "RATE"), knob(8, "TONE"), knob(9, "MIX")},
        {knob(12, "BEND TIME"), knob(2, "EXPRESSION"), list(3, "EXP TARGET")}},
     {80, 80}},
    {"MORE", Side::Dark, 2, {
        {knob(0, "OUTPUT"), knob(22, "DRY"), knob(17, "WIDTH")},
        {knob(18, "DUCK"), knob(15, "PRE-DELAY"), knob(16, "LOW CUT")}},
     {80, 80}},
    {"MORE 2", Side::Dark, 2, {
        {knob(19, "SIZE"), knob(21, "VOICE LEVEL"), choice(23, "STRETCH DIR", "Down", "Up")},
        {choice(14, "BYPASS", "Tails", "Full"), toggle(20, "FREEZE"), toggle(11, "STRETCH HOLD")}},
     {80, 80}},
    {"BENT", Side::Board, 3, {
        {knob(24, "SHUFFLE"), knob(25, "SOUR"), knob(26, "DROOP")},
        {knob(27, "BIT ROT"), knob(28, "SHORT"), knob(29, "STUTTER")},
        {knob(30, "HOWL"), toggle(31, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 5, 32, 13, {{-1, -1}, {13, -1}}, nullptr, {"", ""}, 1};
} // namespace
KIT_PANEL(panel)

// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Barkz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(182, 182, 182), rgb(137, 137, 137), rgb(16, 16, 18), rgb(26, 26, 28), rgb(9, 79, 62), rgb(255, 255, 255)},
    {rgb(179, 179, 180), rgb(140, 140, 141), rgb(16, 16, 18), rgb(36, 36, 38), rgb(8, 89, 69), rgb(255, 255, 255)},
    {rgb(101, 68, 73), rgb(51, 35, 37), rgb(28, 19, 20), rgb(221, 214, 215), rgb(203, 191, 193), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(0, "LEVEL"), knob(1, "BLEND"), knob(2, "MID")},
        {knob(3, "CHARACTER"), knob(4, "DRIVE"), foot(11, "ENGAGE", true)}},
     {61, 61}, -1, picture, 78},
    {"PEDAL 2", Side::Dark, 2, {
        {knob(5, "LOW"), knob(6, "HIGH"), knob(12, "INPUT")},
        {knob(13, "LOW KEEP"), knob(14, "SAG"), knob(15, "GATE")}},
     {80, 80}},
    {"PEDAL 3", Side::Dark, 2, {
        {toggle(7, "+10 DB"), toggle(8, "-20 DB"), toggle(9, "BITE")},
        {toggle(10, "SPEAKER"), none(), none()}},
     {60, 60}},
    {"BENT", Side::Board, 3, {
        {knob(16, "COLD BIAS"), knob(17, "CONE RATTLE"), knob(18, "HUM LEAK")},
        {knob(19, "HOWL"), knob(20, "ARCING"), knob(21, "BAD RECTIFIER")},
        {knob(22, "ERA DRIFT"), toggle(23, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 4, 24, 11, {{-1, -1}, {11, -1}}, nullptr, {"", ""}, 1};
} // namespace
KIT_PANEL(panel)

// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Grainz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(191, 169, 141), rgb(155, 137, 113), rgb(16, 16, 18), rgb(38, 35, 33), rgb(16, 16, 18), rgb(255, 255, 255)},
    {rgb(186, 164, 139), rgb(150, 132, 110), rgb(16, 16, 18), rgb(27, 25, 25), rgb(16, 16, 18), rgb(255, 255, 255)},
    {rgb(101, 58, 51), rgb(51, 30, 26), rgb(28, 16, 14), rgb(221, 212, 210), rgb(203, 188, 186), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {toggle(15, "FREEZE"), list(1, "KIND A"), list(2, "KIND B")},
        {knob(3, "MORPH"), knob(4, "MIX"), foot(16, "ENGAGE", true)}},
     {61, 61}, -1, picture, 78},
    {"PEDAL 2", Side::Dark, 2, {
        {knob(5, "DEPTH"), knob(6, "RATE"), knob(7, "SIZE")},
        {knob(8, "DENSITY"), knob(9, "SPREAD"), knob(10, "SCATTER")}},
     {80, 80}},
    {"PEDAL 3", Side::Dark, 2, {
        {knob(11, "SHAPE"), knob(12, "FEEDBACK"), knob(13, "TONE")},
        {knob(14, "BASS KEEP"), knob(0, "OUTPUT"), none()}},
     {80, 80}},
    {"MORE", Side::Dark, 2, {
        {list(18, "DIVISION"), knob(21, "REVERSE"), knob(19, "PITCH")},
        {list(20, "SCALE"), knob(22, "WIDTH"), toggle(17, "SYNC")}},
     {80, 80}},
    {"BENT", Side::Board, 3, {
        {knob(23, "SHUFFLE"), knob(24, "SOUR"), knob(25, "DRAG")},
        {knob(26, "STUCK"), knob(27, "HOLES"), knob(28, "HOWL")},
        {knob(29, "INVERT"), toggle(30, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 5, 31, 16, {{-1, -1}, {16, -1}}, nullptr, {"", ""}, 1};
} // namespace
KIT_PANEL(panel)

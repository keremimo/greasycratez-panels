// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Ammonitez, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(94, 194, 168), rgb(74, 157, 135), rgb(16, 16, 18), rgb(26, 38, 37), rgb(30, 82, 70), rgb(255, 255, 255)},
    {rgb(54, 74, 75), rgb(30, 47, 48), rgb(255, 255, 255), rgb(191, 196, 197), rgb(55, 206, 167), rgb(16, 16, 18)},
    {rgb(58, 33, 37), rgb(30, 17, 19), rgb(16, 9, 10), rgb(212, 206, 207), rgb(188, 180, 181), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(55, 206, 167)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(5, "SEEK"), list(6, "MODE"), choice(9, "RATE", "48", "24", "12")},
        {knob(1, "WINDOW"), knob(2, "GLITCH"), foot(12, "ENGAGE", true)}},
     {61, 61}, -1, picture, 78},
    {"PEDAL 2", Side::Dark, 2, {
        {knob(3, "BEND"), knob(4, "ERODE"), knob(7, "FADE")},
        {knob(8, "THRESHOLD"), knob(10, "INPUT"), knob(11, "BLEND")}},
     {80, 80}},
    {"PEDAL 3", Side::Dark, 2, {
        {knob(0, "OUTPUT"), list(15, "DIRECTION"), choice(14, "BEND LOCK", "Free", "Octaves")},
        {toggle(16, "GRAB"), toggle(13, "FREEZE"), none()}},
     {80, 60}},
    {"MORE", Side::Dark, 2, {
        {knob(17, "TAPE"), list(18, "TAPE SYNC"), list(19, "GRAB FROM")},
        {list(20, "AUTO GRAB"), knob(21, "SWEEP TIME"), knob(22, "ROAM")}},
     {80, 80}},
    {"MORE 2", Side::Dark, 2, {
        {list(23, "BEND SHAPE"), list(24, "SPEED"), choice(25, "ERODE TYPE", "Both", "Bits", "Wear")},
        {knob(26, "TONE"), knob(27, "WIDTH"), knob(28, "DUCK")}},
     {80, 80}},
    {"BENT", Side::Board, 3, {
        {knob(29, "SPLICE"), knob(30, "MAGNET"), knob(31, "STRETCH")},
        {knob(33, "PINCH"), knob(32, "CROSSTALK"), knob(34, "ADDRESS")},
        {knob(35, "LEAK"), toggle(36, "BENT"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 6, 37, 12, {{-1, -1}, {12, -1}}, nullptr, {"", ""}, 1};
} // namespace
KIT_PANEL(panel)

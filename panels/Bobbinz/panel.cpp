// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Bobbinz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(85, 93, 63), rgb(56, 63, 38), rgb(255, 255, 255), rgb(214, 216, 210), rgb(213, 143, 81), rgb(16, 16, 18)},
    {rgb(81, 89, 61), rgb(53, 60, 36), rgb(255, 255, 255), rgb(214, 215, 209), rgb(213, 143, 81), rgb(16, 16, 18)},
    {rgb(68, 38, 32), rgb(35, 19, 16), rgb(19, 10, 9), rgb(214, 207, 206), rgb(191, 181, 179), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(213, 143, 81)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(1, "WEAVE"), knob(2, "MIX"), knob(3, "SPACE")},
        {knob(4, "TONE"), knob(5, "STRAND 1"), knob(6, "STRAND 2")}},
     {61, 61}, -1, picture, 78},
    {"PEDAL 2", Side::Dark, 2, {
        {knob(7, "STRAND 3"), knob(0, "OUTPUT"), knob(12, "DENSITY")},
        {list(13, "RANGE"), list(14, "AUTO REC"), choice(8, "MODE", "Texture", "Rhythm")}},
     {80, 80}},
    {"PEDAL 3", Side::Dark, 2, {
        {choice(9, "PITCH", "Root", "Random"), toggle(10, "RECORD"), toggle(11, "HOLD IT")},
        {toggle(15, "AGAIN"), none(), none()}},
     {80, 60}},
    {"STRANDS", Side::Dark, 3, {
        {knob(16, "SPEED BIAS 1"), knob(17, "REVERSE 1"), knob(18, "WIDTH 1")},
        {knob(19, "DELAY 1"), knob(20, "SPEED BIAS 2"), knob(21, "REVERSE 2")},
        {knob(22, "WIDTH 2"), knob(23, "DELAY 2"), knob(24, "SPEED BIAS 3")}},
     {66, 66, 66}},
    {"STRANDS 2", Side::Dark, 3, {
        {knob(25, "REVERSE 3"), knob(26, "WIDTH 3"), knob(27, "DELAY 3")},
        {knob(28, "SWING"), list(29, "RATE"), knob(30, "FADE")},
        {knob(31, "DRY DUCK"), choice(32, "DEAL", "Fresh", "Recall"), none()}},
     {66, 66, 66}},
    {"BENT", Side::Board, 3, {
        {knob(33, "FRAY"), knob(34, "KNOT"), knob(35, "SLACK")},
        {knob(36, "MOTH"), knob(37, "TANGLE"), knob(38, "WOBBLE")},
        {knob(39, "SNAG"), toggle(40, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 6, 41, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, 1};
} // namespace
KIT_PANEL(panel)

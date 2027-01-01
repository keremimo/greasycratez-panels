// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// HelheimOverMod, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(79, 71, 183), rgb(51, 44, 139), rgb(255, 255, 255), rgb(213, 212, 234), rgb(152, 145, 210), rgb(16, 16, 18)},
    {rgb(78, 71, 182), rgb(51, 44, 138), rgb(255, 255, 255), rgb(213, 212, 234), rgb(152, 145, 210), rgb(16, 16, 18)},
    {rgb(68, 32, 76), rgb(34, 16, 39), rgb(19, 9, 21), rgb(214, 206, 216), rgb(191, 179, 194), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"MOD", Side::Face, 2, {
        {knob(1, "MIX"), knob(2, "DEPTH"), knob(3, "WIDTH")},
        {knob(0, "OUTPUT"), knob(4, "DELAY"), knob(5, "FEEDBACK")}},
     {61, 61}, -1, picture, 78},
    {"MOD 2", Side::Dark, 2, {
        {list(7, "SYNC"), choice(31, "SPEED", "1X", "1/2X"), knob(8, "SLOW RATE")},
        {knob(9, "SLOW DEPTH"), knob(10, "VIB RATE"), knob(11, "VIB DEPTH")}},
     {80, 80}},
    {"MOD 3", Side::Dark, 2, {
        {knob(12, "OVERMOD"), knob(24, "HIGH CUT"), knob(25, "LOW CUT")},
        {list(6, "MODE"), none(), none()}},
     {80, 80}},
    {"TAPS", Side::Dark, 2, {
        {knob(13, "SPREAD"), knob(14, "SLOPE"), knob(15, "SKEW")},
        {knob(16, "RANDOM"), knob(19, "DIFFUSION"), knob(20, "DIFF SIZE")}},
     {80, 80}},
    {"TAPS 2", Side::Dark, 2, {
        {toggle(18, "DIFF"), knob(21, "DIFF RATE"), knob(22, "DIFF DEPTH")},
        {knob(17, "TAP GAIN"), none(), none()}},
     {80, 80}},
    {"DRIVE", Side::Dark, 3, {
        {knob(26, "SPATIAL EQ"), choice(23, "COLOR", "Bright", "Dark"), knob(28, "DRIVE IN")},
        {knob(29, "DRIVE OUT"), knob(30, "NOISE"), choice(27, "DRIVE", "Off", "Pre", "Post")},
        {knob(32, "FB MIX"), knob(33, "SMOOTHING"), list(34, "INPUT")}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 6, 35, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, 1};
} // namespace
KIT_PANEL(panel)

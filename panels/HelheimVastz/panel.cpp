// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// HelheimVastz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(76, 69, 179), rgb(49, 43, 135), rgb(255, 255, 255), rgb(213, 211, 233), rgb(146, 142, 207), rgb(16, 16, 18)},
    {rgb(78, 71, 182), rgb(51, 44, 138), rgb(255, 255, 255), rgb(213, 212, 234), rgb(146, 142, 207), rgb(16, 16, 18)},
    {rgb(68, 32, 76), rgb(34, 16, 39), rgb(19, 9, 21), rgb(214, 206, 216), rgb(191, 179, 194), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"HELHEIM", Side::Face, 2, {
        {knob(1, "MIX"), knob(2, "WIDTH"), knob(15, "DUCK")},
        {knob(0, "OUTPUT"), knob(3, "DELAY"), knob(4, "WARP")}},
     {61, 61}, -1, picture, 78},
    {"HELHEIM 2", Side::Dark, 2, {
        {list(5, "SYNC"), toggle(13, "CLEAR"), knob(6, "FEEDBACK")},
        {knob(7, "DENSITY"), knob(8, "MOD RATE"), knob(9, "MOD DEPTH")}},
     {80, 80}},
    {"HELHEIM 3", Side::Dark, 2, {
        {knob(10, "HIGH CUT"), knob(11, "LOW CUT"), list(12, "REALM")},
        {toggle(14, "HOLD"), none(), none()}},
     {80, 60}}};
constexpr Spec panel {&theme, pages, 3, 16, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, 1};
} // namespace
KIT_PANEL(panel)

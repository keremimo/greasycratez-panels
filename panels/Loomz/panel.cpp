// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Loomz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(254, 252, 246), rgb(198, 197, 191), rgb(16, 16, 18), rgb(79, 78, 78), rgb(167, 102, 63), rgb(255, 255, 255)},
    {rgb(211, 200, 179), rgb(162, 153, 135), rgb(16, 16, 18), rgb(40, 38, 37), rgb(112, 71, 47), rgb(255, 255, 255)},
    {rgb(116, 79, 75), rgb(59, 40, 38), rgb(32, 22, 21), rgb(224, 216, 215), rgb(208, 195, 194), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(167, 102, 63)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {list(5, "ALGORITHM"), toggle(12, "QUANTISE"), choice(8, "HOLD MODE", "Endless", "Frozen")},
        {toggle(10, "HOLD"), knob(1, "P1"), foot(11, "ENGAGE", true)}},
     {61, 61}, -1, picture, 78},
    {"PEDAL 2", Side::Dark, 2, {
        {knob(2, "VOLUME"), knob(3, "MIX"), knob(4, "P2")},
        {knob(6, "FEED"), knob(7, "LOOP"), knob(9, "EQ")}},
     {80, 80}},
    {"PEDAL 3", Side::Dark, 2, {
        {knob(13, "STEREO"), knob(15, "CLOCK"), knob(16, "DUCK")},
        {knob(0, "LEVEL"), knob(17, "LOW CUT"), toggle(14, "SYNC")}},
     {80, 80}},
    {"BENT", Side::Board, 3, {
        {knob(18, "ADDRESS"), knob(19, "STUCK"), knob(20, "CROSS")},
        {knob(21, "STARVE"), knob(22, "CHATTER"), knob(23, "FLOAT")},
        {choice(24, "WIRE", "Low", "Mid", "High"), toggle(25, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 4, 26, 11, {{-1, -1}, {11, -1}}, nullptr, {"", ""}, 1};
} // namespace
KIT_PANEL(panel)

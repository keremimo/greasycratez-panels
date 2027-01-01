// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Centz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(191, 35, 44), rgb(145, 14, 22), rgb(255, 255, 255), rgb(243, 223, 224), rgb(202, 155, 158), rgb(16, 16, 18)},
    {rgb(186, 31, 41), rgb(141, 11, 20), rgb(255, 255, 255), rgb(242, 222, 223), rgb(202, 155, 158), rgb(16, 16, 18)},
    {rgb(106, 17, 25), rgb(54, 9, 13), rgb(30, 5, 7), rgb(222, 203, 204), rgb(204, 174, 177), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {toggle(12, "FLEX"), knob(1, "MIX"), knob(2, "PITCH A")},
        {knob(3, "PITCH B"), knob(4, "DEPTH"), foot(13, "ENGAGE", true)}},
     {61, 61}, -1, picture, 78},
    {"PEDAL 2", Side::Dark, 2, {
        {knob(5, "RATE"), knob(6, "PITCH MIX"), knob(7, "DELAY A")},
        {knob(8, "DELAY B"), knob(9, "FEEDBACK"), knob(10, "TONE")}},
     {80, 80}},
    {"PEDAL 3", Side::Dark, 2, {
        {knob(0, "OUTPUT"), list(11, "MOD"), choice(14, "SYNC", "Free", "Sync")},
        {toggle(15, "RETRIGGER"), none(), none()}},
     {80, 60}},
    {"MORE", Side::Dark, 2, {
        {knob(16, "WIDTH"), knob(17, "BASS MONO"), knob(19, "PING")},
        {list(18, "LFO SHAPE"), toggle(20, "TAILS"), toggle(21, "KILL DRY")}},
     {80, 80}},
    {"BENT", Side::Board, 3, {
        {knob(22, "CLOCK"), knob(23, "DRUNK"), knob(24, "ADDRESS")},
        {knob(25, "BLIND"), knob(26, "ROT"), knob(27, "SURGE")},
        {knob(28, "WARBLE"), toggle(29, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 5, 30, 13, {{-1, -1}, {13, -1}}, nullptr, {"", ""}, 1};
} // namespace
KIT_PANEL(panel)

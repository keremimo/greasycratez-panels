// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Sixteenz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(36, 36, 37), rgb(15, 15, 16), rgb(255, 255, 255), rgb(186, 186, 186), rgb(35, 133, 106), rgb(255, 255, 255)},
    {rgb(32, 33, 35), rgb(12, 12, 14), rgb(255, 255, 255), rgb(185, 185, 186), rgb(35, 133, 106), rgb(255, 255, 255)},
    {rgb(50, 18, 22), rgb(25, 9, 11), rgb(14, 5, 6), rgb(210, 203, 204), rgb(185, 174, 176), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(35, 133, 106)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"MEMORY", Side::Face, 2, {
        {toggle(7, "INFINITE"), choice(5, "SLOW/FAST", "Slow", "Fast"), list(11, "CLIX RATE")},
        {list(1, "COARSE"), knob(2, "FINE"), foot(8, "EFFECT", true)}},
     {61, 61}, -1, picture, 78},
    {"MEMORY 2", Side::Dark, 2, {
        {knob(9, "SPEED"), knob(10, "DEPTH"), knob(3, "FEEDBACK")},
        {knob(4, "BLEND"), knob(12, "CLIX LEVEL"), knob(0, "OUTPUT")}},
     {80, 80}},
    {"MEMORY 3", Side::Dark, 2, {
        {toggle(6, "REVERSE"), choice(13, "MODE", "Memory", "Bars"), toggle(23, "CLEAR")},
        {toggle(24, "REPEAT"), toggle(28, "SYNC"), none()}},
     {80, 60}},
    {"BARS", Side::Dark, 3, {
        {list(16, "LENGTH"), knob(17, "TEMPO"), choice(20, "LOOP STYLE", "Continuous", "Single")},
        {choice(21, "FINE MODE", "Pitch", "Tempo"), choice(18, "TEMPO FROM", "MPC", "Own"), toggle(22, "UNDO")},
        {toggle(14, "RECORD"), toggle(15, "PLAY"), toggle(19, "COUNT IN")}},
     {66, 66, 46}},
    {"MORE", Side::Dark, 3, {
        {knob(29, "TONE"), knob(30, "LOW KEEP"), knob(31, "DUCK")},
        {knob(32, "WIDTH"), choice(25, "BITS", "12 bit", "8 bit"), choice(27, "MEMORY", "Mono", "Stereo")},
        {toggle(26, "CLIX TO MEMORY"), none(), none()}},
     {66, 66, 46}},
    {"BENT", Side::Board, 3, {
        {knob(33, "ADDRESS"), knob(34, "STARVE"), knob(35, "CHIP PULL")},
        {knob(36, "BIT OUT"), knob(37, "MISTRACK"), knob(38, "REFRESH")},
        {knob(39, "GHOST"), toggle(40, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 6, 41, 8, {{-1, -1}, {8, -1}}, nullptr, {"", ""}, 1};
} // namespace
KIT_PANEL(panel)

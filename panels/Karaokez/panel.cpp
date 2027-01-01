// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Karaokez, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(36, 36, 37), rgb(16, 16, 16), rgb(255, 255, 255), rgb(186, 186, 186), rgb(227, 124, 39), rgb(16, 16, 18)},
    {rgb(32, 32, 33), rgb(12, 12, 12), rgb(255, 255, 255), rgb(185, 185, 185), rgb(227, 124, 39), rgb(16, 16, 18)},
    {rgb(50, 17, 22), rgb(25, 9, 11), rgb(14, 5, 6), rgb(210, 203, 204), rgb(185, 174, 176), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(227, 124, 39)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"MAIN", Side::Face, 2, {
        {knob(1, "TIME"), knob(2, "FEEDBACK"), knob(3, "MIX")},
        {knob(4, "INPUT"), toggle(5, "CRUSH MUSH"), toggle(6, "CRUSH CLOCK")}},
     {61, 61}, -1, picture, 78},
    {"MAIN 2", Side::Dark, 2, {
        {toggle(7, "CRUSH MEMORY"), toggle(8, "HAVOC"), knob(9, "CUTOFF")},
        {knob(10, "PEAK"), list(11, "PLACE"), knob(12, "HISS")}},
     {80, 80}},
    {"MAIN 3", Side::Dark, 2, {
        {knob(13, "RATE"), knob(14, "DEPTH"), knob(15, "SHAPE")},
        {list(16, "TARGET"), none(), none()}},
     {80, 80}},
    {"MORE", Side::Dark, 2, {
        {choice(17, "WAVE", "Triangle", "Square"), choice(18, "TIME SYNC", "Free", "Tempo"), choice(19, "LFO SYNC", "Free", "Tempo")},
        {knob(0, "LEVEL"), knob(20, "STEREO"), toggle(21, "PING-PONG")}},
     {80, 80}},
    {"MORE 2", Side::Dark, 2, {
        {knob(22, "DUCK"), knob(23, "LOW KEEP"), list(24, "GATE MUSH")},
        {list(25, "GATE CLOCK"), list(26, "GATE MEMORY"), none()}},
     {80, 80}},
    {"BENT", Side::Board, 3, {
        {knob(27, "PIN SHORT"), knob(28, "STARVE"), knob(29, "ADDRESS")},
        {knob(30, "REF SAG"), knob(31, "LATCH UP"), knob(32, "HUM")},
        {toggle(33, "BEND"), none(), none()}},
     {66, 66, 46}}};
constexpr Spec panel {&theme, pages, 6, 34, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, 1};
} // namespace
KIT_PANEL(panel)

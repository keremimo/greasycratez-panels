// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Rapidz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(97, 181, 187), rgb(80, 150, 156), rgb(16, 16, 18), rgb(26, 37, 40), rgb(20, 87, 97), rgb(255, 255, 255)},
    {rgb(47, 76, 80), rgb(24, 48, 52), rgb(255, 255, 255), rgb(189, 197, 198), rgb(82, 140, 148), rgb(16, 16, 18)},
    {rgb(56, 33, 39), rgb(28, 17, 20), rgb(15, 9, 11), rgb(211, 206, 207), rgb(187, 180, 182), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {toggle(7, "SWAP"), toggle(10, "DRIVE ON"), toggle(11, "VIBE ON")},
        {knob(2, "SPEED"), knob(1, "VIBE"), knob(3, "INTENSITY")}},
     {61, 61}, -1, picture, 78},
    {"PEDAL 2", Side::Dark, 3, {
        {knob(4, "DRIVE"), knob(5, "TONE"), knob(6, "LEVEL")},
        {knob(13, "WIDTH"), knob(14, "LOW CUT"), choice(9, "VIBE VOICE", "Swirl", "Deep")},
        {choice(8, "DRIVE VOICE", "Crunch", "Open"), choice(12, "SYNC", "Free", "Sync"), none()}},
     {66, 66, 66}},
    {"SHAPE", Side::Dark, 1, {
        {knob(15, "THROB"), knob(0, "OUTPUT"), toggle(16, "GATE")}},
     {90}},
    {"BENT", Side::Board, 3, {
        {knob(17, "BURNOUT"), knob(18, "DEAD CELL"), knob(19, "STARVE")},
        {knob(20, "DRAG"), knob(21, "FLAP"), knob(22, "RECTIFY")},
        {knob(23, "THUMP"), toggle(24, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 4, 25, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, 1};
} // namespace
KIT_PANEL(panel)

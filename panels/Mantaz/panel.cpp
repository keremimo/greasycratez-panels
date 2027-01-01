// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Mantaz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(140, 182, 221), rgb(102, 138, 170), rgb(16, 16, 18), rgb(23, 26, 30), rgb(53, 69, 87), rgb(255, 255, 255)},
    {rgb(146, 185, 220), rgb(112, 145, 175), rgb(16, 16, 18), rgb(32, 37, 43), rgb(59, 78, 98), rgb(255, 255, 255)},
    {rgb(88, 70, 88), rgb(44, 36, 45), rgb(24, 20, 25), rgb(218, 214, 218), rgb(198, 192, 198), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(1, "LEVEL"), knob(2, "LOW FILTER"), knob(3, "RATE")},
        {knob(4, "DEPTH"), knob(6, "SPLIT FREQ"), foot(5, "ENGAGE", true)}},
     {61, 61}, -1, picture, 78},
    {"PEDAL 2", Side::Dark, 2, {
        {knob(7, "WIDTH"), knob(10, "BASS"), knob(11, "TREBLE")},
        {knob(0, "MASTER"), knob(14, "MIX"), list(15, "SYNC")}},
     {80, 80}},
    {"PEDAL 3", Side::Dark, 2, {
        {choice(8, "VOICES", "One", "Two", "Three"), list(9, "SHAPE"), toggle(12, "VIBRATO")},
        {toggle(13, "FLANGER"), none(), none()}},
     {80, 60}},
    {"MORE", Side::Dark, 3, {
        {knob(18, "DELAY"), knob(17, "REGEN"), knob(19, "TONE")},
        {knob(22, "GRIT"), knob(21, "LOW LEVEL"), list(20, "STEREO")},
        {toggle(16, "X-OVER"), none(), none()}},
     {66, 66, 46}},
    {"BENT", Side::Board, 3, {
        {knob(23, "STARVE"), knob(24, "LEAK"), knob(25, "STUCK")},
        {knob(26, "WHINE"), knob(27, "FLIP"), knob(28, "SAG")},
        {knob(29, "JITTER"), toggle(30, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 5, 31, 5, {{-1, -1}, {5, -1}}, nullptr, {"", ""}, 1};
} // namespace
KIT_PANEL(panel)

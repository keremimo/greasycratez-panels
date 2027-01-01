// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Contrailz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(228, 228, 237), rgb(176, 176, 184), rgb(16, 16, 18), rgb(57, 57, 60), rgb(173, 74, 70), rgb(255, 255, 255)},
    {rgb(60, 62, 67), rgb(35, 37, 41), rgb(255, 255, 255), rgb(193, 194, 195), rgb(228, 95, 89), rgb(16, 16, 18)},
    {rgb(61, 28, 34), rgb(31, 14, 17), rgb(17, 8, 9), rgb(212, 205, 206), rgb(189, 178, 180), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(228, 95, 89)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {toggle(13, "A"), toggle(14, "B"), toggle(23, "RECORD DRIVE")},
        {knob(6, "DIMENSION"), list(3, "TRIGGER MODE"), foot(15, "ENGAGE", true)}},
     {61, 61}, -1, picture, 78},
    {"PEDAL 2", Side::Dark, 2, {
        {knob(1, "ENV SHAPE"), knob(2, "ENV TIME"), knob(4, "DRIVE")},
        {knob(5, "DRY"), list(7, "VOICE"), knob(8, "TONE")}},
     {80, 80}},
    {"PEDAL 3", Side::Dark, 2, {
        {knob(0, "VOLUME"), knob(11, "LFO DEPTH"), knob(10, "LFO FREQ")},
        {list(9, "LFO SHAPE"), choice(12, "MOD SOURCE", "LFO", "Envelope"), none()}},
     {80, 80}},
    {"SETUP", Side::Dark, 2, {
        {knob(16, "SENSITIVITY"), list(18, "FOOT MODE"), knob(20, "WIDTH")},
        {list(21, "LFO SYNC"), toggle(17, "LEARN"), toggle(19, "AUTO GAIN")}},
     {80, 80}},
    {"SETUP 2", Side::Dark, 2, {
        {toggle(22, "RECORD DIM"), toggle(24, "SAVE USER A"), toggle(25, "SAVE USER B")},
        {toggle(26, "DEFAULTS"), toggle(27, "TAILS"), none()}},
     {60, 60}},
    {"BENT", Side::Board, 3, {
        {knob(28, "FLUTTER"), knob(30, "SKEW"), knob(29, "HAZE")},
        {knob(32, "STATIC"), knob(33, "CROSSWIND"), knob(34, "SAG")},
        {knob(31, "MISFIRE"), toggle(35, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 6, 36, 15, {{-1, -1}, {15, -1}}, nullptr, {"", ""}, 1};
} // namespace
KIT_PANEL(panel)

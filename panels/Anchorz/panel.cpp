// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Anchorz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(65, 62, 60), rgb(40, 37, 35), rgb(255, 255, 255), rgb(194, 194, 193), rgb(253, 185, 42), rgb(16, 16, 18)},
    {rgb(52, 49, 46), rgb(29, 26, 23), rgb(255, 255, 255), rgb(190, 190, 189), rgb(253, 185, 42), rgb(16, 16, 18)},
    {rgb(58, 23, 27), rgb(29, 12, 14), rgb(16, 7, 8), rgb(212, 204, 205), rgb(188, 176, 177), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(253, 185, 42)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(1, "GAIN"), knob(2, "THRESHOLD"), knob(3, "RATIO")},
        {knob(4, "ATTACK"), knob(5, "RELEASE"), foot(15, "ENGAGE", true)}},
     {61, 61}, -1, picture, 78},
    {"PEDAL 2", Side::Dark, 2, {
        {knob(0, "VOLUME"), knob(6, "SPLIT"), knob(7, "LINK")},
        {knob(8, "LOW SQUEEZE"), knob(9, "HIGH SQUEEZE"), knob(10, "LOW LEVEL")}},
     {80, 80}},
    {"PEDAL 3", Side::Dark, 2, {
        {knob(11, "HIGH LEVEL"), knob(12, "VALVE"), knob(13, "BLEND")},
        {toggle(14, "AUTO LEVEL"), none(), none()}},
     {80, 60}},
    {"MORE", Side::Dark, 2, {
        {knob(16, "KNEE"), knob(18, "SIDECHAIN"), knob(19, "STEREO LINK")},
        {choice(17, "DETECTOR", "Peak", "RMS"), none(), none()}},
     {80, 80}},
    {"BENT", Side::Board, 3, {
        {knob(20, "OVERBOARD"), knob(21, "CHATTER"), knob(22, "CROSSED")},
        {knob(23, "COLD VALVE"), knob(24, "DRIFT"), knob(25, "SEASICK")},
        {knob(26, "SAG"), toggle(27, "BENT"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 5, 28, 15, {{-1, -1}, {15, -1}}, nullptr, {"", ""}, 1};
} // namespace
KIT_PANEL(panel)

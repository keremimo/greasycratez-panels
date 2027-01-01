// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Thingz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(17, 106, 178), rgb(2, 76, 136), rgb(255, 255, 255), rgb(221, 232, 241), rgb(104, 178, 237), rgb(16, 16, 18)},
    {rgb(17, 106, 178), rgb(2, 76, 136), rgb(255, 255, 255), rgb(221, 232, 241), rgb(104, 178, 237), rgb(16, 16, 18)},
    {rgb(46, 52, 88), rgb(24, 27, 44), rgb(13, 15, 24), rgb(209, 210, 218), rgb(184, 186, 198), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(51, 150, 230)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(30, "ROOM"), knob(1, "PITCH 1"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"DRONE", Side::Dark, 3, {
        {toggle(12, "POWER"), toggle(16, "OSC 1"), toggle(17, "OSC 2")},
        {toggle(18, "OSC 3"), toggle(19, "OSC 4"), toggle(20, "OSC 5")},
        {toggle(21, "OSC 6"), knob(5, "PITCH 5"), knob(8, "LOW-PASS")}},
     {46, 46, 66}},
    {"DRONE 2", Side::Dark, 2, {
        {knob(2, "PITCH 2"), knob(6, "PITCH 6"), knob(9, "DRIFT")},
        {knob(7, "STARVE"), knob(3, "PITCH 3"), knob(4, "PITCH 4")}},
     {80, 80}},
    {"DRONE 3", Side::Dark, 2, {
        {knob(10, "CROSS-TALK"), knob(11, "WIDTH"), knob(15, "GLIDE")},
        {toggle(13, "KEY HOLD"), toggle(14, "KEY TRACK"), none()}},
     {80, 60}},
    {"VOICE", Side::Dark, 3, {
        {knob(24, "ATTACK"), knob(28, "DUTY"), knob(25, "RELEASE")},
        {knob(29, "BODY"), knob(26, "LFO PITCH"), list(22, "SNAP")},
        {list(23, "ROOT"), knob(27, "LFO LEVEL"), knob(31, "ROOM SIZE")}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 5, 32, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, 1};
} // namespace
KIT_PANEL(panel)

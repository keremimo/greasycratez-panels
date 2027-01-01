// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Etchez, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(161, 172, 158), rgb(130, 139, 127), rgb(16, 16, 18), rgb(25, 26, 27), rgb(125, 29, 30), rgb(255, 255, 255)},
    {rgb(161, 172, 158), rgb(130, 139, 127), rgb(16, 16, 18), rgb(25, 26, 27), rgb(125, 29, 30), rgb(255, 255, 255)},
    {rgb(91, 62, 60), rgb(46, 32, 30), rgb(25, 18, 16), rgb(219, 213, 212), rgb(199, 189, 189), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(16, "SPACE"), knob(1, "DRAW X"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PLAY", Side::Dark, 3, {
        {knob(2, "DRAW Y"), knob(3, "ECHO"), knob(4, "RHYTHM")},
        {toggle(19, "START GAME"), toggle(20, "PLAY STOP"), toggle(24, "STOP")},
        {toggle(21, "SHAKE"), toggle(23, "KEEP PLAYING"), none()}},
     {66, 46, 46}},
    {"TUNE", Side::Dark, 2, {
        {list(5, "KEY"), list(6, "SCALE"), list(7, "CHORDS")},
        {list(8, "VOICE"), list(9, "GROOVE"), choice(10, "SNAP", "1/8", "1/16", "1/8 T")}},
     {80, 80}},
    {"TUNE 2", Side::Dark, 2, {
        {knob(11, "SWING"), list(12, "SWEEP"), knob(13, "LEAD")},
        {knob(14, "PAD"), knob(15, "BASS"), list(17, "LINES LAST")}},
     {80, 80}},
    {"SCORES", Side::Dark, 1, {
        {list(18, "GAME LENGTH"), toggle(22, "CLEAR SCORES"), none()}},
     {90}}};
constexpr Spec panel {&theme, pages, 5, 25, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, 1};
} // namespace
KIT_PANEL(panel)

// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Groanz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(37, 39, 47), rgb(16, 18, 24), rgb(255, 255, 255), rgb(186, 187, 189), rgb(192, 166, 125), rgb(16, 16, 18)},
    {rgb(37, 39, 47), rgb(16, 18, 24), rgb(255, 255, 255), rgb(186, 187, 189), rgb(192, 166, 125), rgb(16, 16, 18)},
    {rgb(52, 20, 27), rgb(27, 10, 14), rgb(15, 6, 8), rgb(210, 203, 205), rgb(186, 175, 177), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(8, "CUT"), knob(2, "A0"), knob(22, "REVERB")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"GROAN", Side::Dark, 2, {
        {list(1, "EQUATION"), choice(38, "EQUATION DOWN", "-", "Go"), choice(39, "EQUATION UP", "-", "Go")},
        {choice(37, "STOP", "-", "Stop"), toggle(23, "FREEZE"), knob(3, "A1")}},
     {80, 80}},
    {"GROAN 2", Side::Dark, 2, {
        {knob(4, "A2"), knob(5, "SAMPLE RATE"), knob(9, "REZ")},
        {knob(10, "MOD"), knob(12, "LFO RATE"), knob(17, "DELAY MIX")}},
     {80, 80}},
    {"SPACE", Side::Dark, 2, {
        {knob(15, "DELAY TIME"), list(16, "DELAY SYNC"), knob(18, "FEEDBACK")},
        {knob(19, "REVERSE"), knob(20, "GRIT"), knob(14, "LFO TO TIME")}},
     {80, 80}},
    {"SPACE 2", Side::Dark, 2, {
        {knob(21, "REVERB DECAY"), knob(0, "OUT LEVEL"), knob(6, "OSC LEVEL")},
        {knob(7, "NOISE LEVEL"), knob(32, "WIDTH"), none()}},
     {80, 80}},
    {"MOVE", Side::Dark, 3, {
        {toggle(24, "HOLD"), toggle(25, "KEY TRACK"), toggle(26, "RESTART ON KEY")},
        {toggle(31, "PADS PICK EQ"), list(11, "LFO WAVE"), list(13, "LFO SYNC")},
        {knob(34, "WANDER"), knob(35, "WANDER RATE"), knob(36, "SEED")}},
     {46, 66, 66}},
    {"MOVE 2", Side::Dark, 2, {
        {knob(33, "A SLEW"), knob(27, "VELOCITY"), knob(28, "WHEEL TO CUT")},
        {knob(29, "FADE IN"), knob(30, "FADE OUT"), none()}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 7, 40, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

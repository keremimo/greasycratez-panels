// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Speckz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(66, 78, 102), rgb(41, 51, 70), rgb(255, 255, 255), rgb(195, 198, 204), rgb(227, 136, 92), rgb(16, 16, 18)},
    {rgb(66, 78, 102), rgb(41, 51, 70), rgb(255, 255, 255), rgb(195, 198, 204), rgb(227, 136, 92), rgb(16, 16, 18)},
    {rgb(63, 34, 46), rgb(32, 17, 24), rgb(18, 9, 13), rgb(213, 206, 209), rgb(190, 180, 184), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(227, 136, 92)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
constexpr Files files {85, 74, 8, 93, 82, 83, 84, -1, -1};
constexpr Steps steps0 {41, 16};

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(9, "1 LEVEL"), knob(10, "2 LEVEL"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"FILES", Side::Files, 1, {
        {none(), none(), none()}},
     {4}, -1, nullptr, 196, nullptr, false, -1, 0, &files},
    {"LENS", Side::Dark, 1, {
        {toggle(1, "PLAY"), none(), none()}},
     {90}},
    {"LENS 2", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps0},
    {"LENS 3", Side::Dark, 3, {
        {knob(11, "3 LEVEL"), knob(12, "4 LEVEL"), knob(13, "5 LEVEL")},
        {knob(14, "6 LEVEL"), knob(15, "7 LEVEL"), knob(16, "8 LEVEL")},
        {knob(2, "SHRINK"), knob(3, "CHANCE"), knob(4, "CHAOS")}},
     {66, 66, 66}},
    {"LENS 4", Side::Dark, 2, {
        {knob(5, "FREEZE"), knob(6, "SWING"), list(65, "PATTERN")},
        {list(7, "LANE"), none(), none()}},
     {80, 80}},
    {"STEPS", Side::Dark, 2, {
        {knob(58, "VELOCITY"), knob(59, "STEP CHANCE"), list(60, "RETRIG")},
        {knob(61, "RAMP"), knob(62, "STEP PITCH"), list(63, "LOOP")}},
     {80, 80}},
    {"STEPS 2", Side::Dark, 2, {
        {knob(64, "LOOP PITCH"), list(38, "EDIT LENGTH"), list(57, "STEP")},
        {list(40, "STEP SHOWS"), list(39, "EDIT RATE"), none()}},
     {80, 80}},
    {"LANE", Side::Dark, 3, {
        {toggle(37, "EDIT SLICE"), toggle(69, "DICE"), toggle(70, "MUTATE")},
        {toggle(71, "UNDO"), list(25, "EDIT SOURCE"), knob(26, "EDIT PITCH")},
        {knob(27, "EDIT SIZE"), knob(28, "EDIT TONE"), knob(29, "EDIT SHAPE")}},
     {46, 66, 66}},
    {"LANE 2", Side::Dark, 3, {
        {knob(30, "EDIT EXTRA"), knob(31, "EDIT SCATTER"), knob(36, "EDIT REVERSE")},
        {knob(32, "EDIT LEVEL"), knob(33, "EDIT PAN"), knob(34, "EDIT SEND")},
        {list(66, "EUCLID STEPS"), list(67, "EUCLID HITS"), list(68, "EUCLID ROTATE")}},
     {66, 66, 66}},
    {"FILES 2", Side::Dark, 1, {
        {toggle(73, "RESCAN"), list(35, "EDIT CRUMB"), knob(72, "YOUR FILE")}},
     {90}},
    {"FX", Side::Dark, 3, {
        {toggle(24, "LENS LIGHTS"), knob(17, "ECHO TIME"), knob(18, "ECHO FEEDBACK")},
        {knob(19, "ECHO LEVEL"), knob(23, "LOW CUT"), knob(20, "ROOM LEVEL")},
        {knob(21, "ROOM SIZE"), knob(22, "CRUSH"), knob(8, "PROGRAM TRIM")}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 12, 94, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

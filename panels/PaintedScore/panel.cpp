// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Painted Score, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(22, 29, 31), rgb(4, 9, 11), rgb(255, 255, 255), rgb(182, 184, 185), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(22, 29, 31), rgb(4, 9, 11), rgb(255, 255, 255), rgb(182, 184, 185), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(47, 16, 21), rgb(24, 8, 11), rgb(13, 4, 6), rgb(209, 202, 204), rgb(184, 174, 175), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
constexpr Files files {62, 54, 8, 75, 73, 70, 71, -1, -1};

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(12, "TONE"), knob(27, "SPACE"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"FILES", Side::Files, 1, {
        {knob(76, "BANK"), none(), none()}},
     {62}, -1, nullptr, 138, nullptr, false, -1, 0, &files},
    {"PLAY", Side::Dark, 3, {
        {knob(4, "START"), list(2, "SCAN"), choice(29, "FOLLOW", "Key", "Song")},
        {list(3, "BEATS"), knob(5, "LENGTH"), knob(11, "BLUR")},
        {knob(23, "AIR"), none(), none()}},
     {66, 66, 66}},
    {"DRAW", Side::Dark, 3, {
        {knob(33, "VIEW X"), list(34, "VIEW Y"), choice(32, "ZOOM", "1x", "2x", "4x")},
        {list(31, "TOOL"), list(16, "INK"), toggle(40, "LEFT")},
        {toggle(38, "UP"), toggle(39, "DOWN"), toggle(41, "RIGHT")}},
     {66, 66, 46}},
    {"DRAW 2", Side::Dark, 2, {
        {toggle(17, "UNDO"), toggle(35, "REDO"), toggle(18, "MIRROR")},
        {toggle(42, "FLIP"), toggle(19, "INVERT"), toggle(43, "GLOW")}},
     {60, 60}},
    {"DRAW 3", Side::Dark, 2, {
        {toggle(36, "COPY"), toggle(37, "PASTE"), toggle(44, "SEED")},
        {toggle(21, "CLEAR"), list(6, "BRUSH"), none()}},
     {60, 80}},
    {"PHOTO", Side::Dark, 1, {
        {toggle(74, "DRIVES"), toggle(72, "REFRESH"), knob(53, "LIST")}},
     {90}},
    {"LANES", Side::Dark, 3, {
        {list(46, "LANE"), toggle(47, "FLAT"), toggle(48, "RAMP UP")},
        {toggle(49, "RAMP DOWN"), toggle(50, "HILL"), toggle(51, "SCATTER")},
        {toggle(52, "SMOOTH"), list(22, "WAVE"), knob(30, "BEND")}},
     {66, 46, 66}},
    {"SOUND", Side::Dark, 2, {
        {list(1, "TUNING"), list(10, "OCTAVE"), knob(25, "STRETCH")},
        {knob(26, "GLIDE"), knob(8, "ATTACK"), knob(9, "RELEASE")}},
     {80, 80}},
    {"SOUND 2", Side::Dark, 2, {
        {knob(28, "TOUCH"), knob(15, "CONTRAST"), knob(24, "DRIFT")},
        {knob(13, "WIDTH"), knob(14, "ECHO"), none()}},
     {80, 80}},
    {"PICTURES", Side::Dark, 1, {
        {list(7, "PHOTO"), toggle(20, "LOAD"), toggle(45, "NEXT PHOTO")}},
     {90}}};
constexpr Spec panel {&theme, pages, 11, 77, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

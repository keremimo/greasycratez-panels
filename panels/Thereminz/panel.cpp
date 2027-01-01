// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Thereminz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(113, 97, 93), rgb(80, 66, 63), rgb(255, 255, 255), rgb(233, 231, 230), rgb(237, 141, 110), rgb(16, 16, 18)},
    {rgb(113, 97, 93), rgb(80, 66, 63), rgb(255, 255, 255), rgb(233, 231, 230), rgb(237, 141, 110), rgb(16, 16, 18)},
    {rgb(80, 41, 44), rgb(40, 21, 22), rgb(22, 12, 12), rgb(216, 208, 209), rgb(196, 182, 183), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(234, 122, 86)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(8, "BRIGHTNESS"), knob(63, "TONE"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PLAY", Side::Dark, 3, {
        {knob(1, "PITCH HAND"), toggle(4, "HOLD"), toggle(74, "RECORD HAND")},
        {knob(5, "PULL"), knob(6, "VIBRATO"), knob(7, "WAVEFORM")},
        {knob(2, "VOLUME HAND"), knob(3, "GLIDE"), none()}},
     {66, 66, 66}},
    {"HANDS", Side::Dark, 3, {
        {list(9, "SCALE"), list(10, "KEY"), knob(11, "TUNE")},
        {knob(12, "LOW NOTE"), list(13, "RANGE"), knob(14, "FIELD CURVE")},
        {knob(15, "VIBRATO RATE"), knob(16, "VIBRATO DELAY"), knob(17, "HUMAN")}},
     {66, 66, 66}},
    {"HANDS 2", Side::Dark, 2, {
        {knob(18, "OPEN"), knob(19, "CLOSE"), knob(20, "SWELL")},
        {knob(21, "TREMBLE"), none(), none()}},
     {80, 80}},
    {"SOUND", Side::Dark, 2, {
        {knob(22, "TAPER"), knob(23, "COUPLING"), knob(24, "VOICE")},
        {knob(25, "VOWEL"), knob(26, "BREATH"), knob(27, "SUB")}},
     {80, 80}},
    {"SOUND 2", Side::Dark, 2, {
        {knob(28, "TUBE"), knob(29, "BIAS"), list(30, "CABINET")},
        {knob(31, "CABINET MIX"), none(), none()}},
     {80, 80}},
    {"GHOSTS", Side::Dark, 2, {
        {list(32, "1"), knob(33, "1 REACH"), knob(34, "1 LEVEL")},
        {knob(35, "1 PAN"), list(36, "2"), knob(37, "2 REACH")}},
     {80, 80}},
    {"GHOSTS 2", Side::Dark, 2, {
        {knob(38, "2 LEVEL"), knob(39, "2 PAN"), list(40, "3")},
        {knob(41, "3 REACH"), knob(42, "3 LEVEL"), knob(43, "3 PAN")}},
     {80, 80}},
    {"FIELD", Side::Dark, 3, {
        {list(44, "LOOP"), list(45, "LOOP LENGTH"), knob(46, "LOOP LEVEL")},
        {knob(47, "LOOP SHIFT"), knob(48, "WEATHER"), knob(49, "SPARK")},
        {knob(50, "FEEDBACK"), knob(51, "RING"), toggle(75, "CLEAR LOOPS")}},
     {66, 66, 66}},
    {"SPACE", Side::Dark, 3, {
        {knob(52, "ECHO"), list(53, "ECHO TIME"), knob(54, "ECHO REPEATS")},
        {knob(55, "ECHO TONE"), knob(56, "HALL"), knob(57, "HALL SIZE")},
        {knob(58, "HALL DAMP"), knob(59, "SHIMMER"), knob(60, "ENSEMBLE")}},
     {66, 66, 66}},
    {"SPACE 2", Side::Dark, 2, {
        {knob(61, "WOW"), knob(62, "GLOW"), knob(64, "WIDTH")},
        {knob(65, "LOW CUT"), none(), none()}},
     {80, 80}},
    {"SETUP", Side::Dark, 3, {
        {choice(66, "KEYS", "Legato", "Slide"), list(67, "KEY OCTAVE"), knob(68, "KEY VELOCITY")},
        {list(69, "BEND RANGE"), knob(70, "PRESS VOLUME"), knob(71, "PRESS BRIGHT")},
        {knob(72, "WHEEL VIBRATO"), knob(73, "WHEEL WAVE"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 12, 76, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

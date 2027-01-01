// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Sporez, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(179, 180, 183), rgb(140, 141, 144), rgb(16, 16, 18), rgb(36, 36, 38), rgb(16, 16, 18), rgb(255, 255, 255)},
    {rgb(179, 180, 183), rgb(140, 141, 144), rgb(16, 16, 18), rgb(36, 36, 38), rgb(16, 16, 18), rgb(255, 255, 255)},
    {rgb(101, 69, 74), rgb(51, 35, 37), rgb(28, 19, 20), rgb(221, 214, 215), rgb(203, 192, 193), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
constexpr Steps steps0 {80, 12};

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(60, "CUTOFF"), knob(9, "SPACE"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"GROW", Side::Dark, 2, {
        {list(5, "BRANCH"), list(6, "ROTATE"), knob(1, "GROW")},
        {knob(2, "ATONALITY"), knob(3, "SEED"), knob(8, "RELEASE")}},
     {80, 80}},
    {"GROW 2", Side::Dark, 2, {
        {knob(10, "TUNE"), knob(11, "VELOCITY"), toggle(93, "BACK")},
        {toggle(92, "SHUFFLE"), list(4, "MAP"), toggle(7, "REPLANT")}},
     {80, 80}},
    {"BRANCH", Side::Dark, 3, {
        {knob(12, "01  C"), knob(13, "02  C#"), knob(14, "03  D")},
        {knob(15, "04  D#"), knob(16, "05  E"), knob(17, "06  F")},
        {knob(18, "07  F#"), knob(19, "08  G"), knob(20, "09  G#")}},
     {66, 66, 66}},
    {"BRANCH 2", Side::Dark, 3, {
        {knob(21, "10  A"), knob(22, "11  A#"), knob(23, "12  B")},
        {list(24, "LAYERS"), list(25, "STRIDE"), list(26, "VOICES")},
        {knob(27, "GLIDE"), none(), none()}},
     {66, 66, 66}},
    {"CONTOUR", Side::Dark, 3, {
        {knob(28, "TIME"), knob(29, "LOOP"), knob(30, "TILT")},
        {knob(31, "TIME KEY"), knob(32, "RISE"), knob(33, "DECAY")},
        {knob(34, "SUSTAIN"), knob(35, "FADE"), knob(36, "MOD RISE")}},
     {66, 66, 66}},
    {"CONTOUR 2", Side::Dark, 3, {
        {knob(37, "MOD FALL"), knob(38, "MOD STEP"), knob(39, "MOD VEL")},
        {knob(40, "LFO RATE"), knob(41, "LFO AMT"), knob(42, "LFO MIX")},
        {knob(43, "LFO WAIT"), none(), none()}},
     {66, 66, 66}},
    {"TONE", Side::Dark, 3, {
        {knob(44, "A FORM"), knob(45, "A NOISE"), knob(46, "A COLOR")},
        {knob(47, "A SWEEP"), knob(48, "B FORM"), knob(49, "B NOISE")},
        {knob(50, "B HOLD"), knob(51, "B SWEEP"), knob(52, "PITCH")}},
     {66, 66, 66}},
    {"TONE 2", Side::Dark, 3, {
        {knob(53, "B RATIO"), knob(54, "SUB"), knob(55, "A TO B")},
        {knob(56, "FM"), knob(57, "FM ENV"), knob(58, "MIX ENV")},
        {knob(59, "DRIVE"), none(), none()}},
     {66, 66, 66}},
    {"FILTER", Side::Dark, 3, {
        {knob(61, "RESONANCE"), knob(62, "FILTER ENV"), knob(63, "KEY TRACK")},
        {knob(64, "FILTER"), knob(65, "SPREAD"), knob(66, "BASS")},
        {knob(67, "TREBLE"), knob(68, "SEND"), knob(69, "BLOOM")}},
     {66, 66, 66}},
    {"FILTER 2", Side::Dark, 2, {
        {knob(70, "TAIL"), knob(71, "DAMPING"), knob(72, "CHORUS")},
        {knob(73, "SIZE"), knob(74, "WIDTH"), knob(75, "SOFT CLIP")}},
     {80, 80}},
    {"PERFORM", Side::Dark, 2, {
        {list(76, "WHEEL"), knob(77, "PRESSURE"), list(78, "BEND")},
        {list(79, "SYNC"), none(), none()}},
     {80, 80}},
    {"PERFORM 2", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps0}};
constexpr Spec panel {&theme, pages, 13, 94, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

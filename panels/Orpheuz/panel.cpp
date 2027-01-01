// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Orpheuz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(225, 222, 213), rgb(174, 171, 164), rgb(16, 16, 18), rgb(56, 56, 55), rgb(16, 16, 18), rgb(255, 255, 255)},
    {rgb(225, 222, 213), rgb(174, 171, 164), rgb(16, 16, 18), rgb(56, 56, 55), rgb(16, 16, 18), rgb(255, 255, 255)},
    {rgb(121, 86, 87), rgb(61, 44, 44), rgb(34, 24, 24), rgb(226, 218, 218), rgb(209, 198, 198), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(1, "TUNE 1"), knob(2, "TUNE 2"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"ORPHEUZ", Side::Dark, 3, {
        {knob(9, "SHARP 12"), knob(13, "MOD 12"), knob(3, "TUNE 3")},
        {knob(4, "TUNE 4"), knob(10, "SHARP 34"), knob(14, "MOD 34")},
        {knob(5, "TUNE 5"), knob(6, "TUNE 6"), knob(11, "SHARP 56")}},
     {66, 66, 66}},
    {"ORPHEUZ 2", Side::Dark, 3, {
        {knob(15, "MOD 56"), knob(7, "TUNE 7"), knob(8, "TUNE 8")},
        {knob(12, "SHARP 78"), knob(16, "MOD 78"), toggle(32, "LATCH")},
        {toggle(21, "FAST 12"), list(17, "SOURCE 12"), toggle(22, "FAST 34")}},
     {66, 66, 66}},
    {"ORPHEUZ 3", Side::Dark, 2, {
        {list(18, "SOURCE 34"), toggle(23, "FAST 56"), list(19, "SOURCE 56")},
        {toggle(24, "FAST 78"), list(20, "SOURCE 78"), none()}},
     {80, 80}},
    {"GROUPS", Side::Dark, 3, {
        {knob(25, "HOLD 1234"), knob(26, "PITCH 1234"), toggle(29, "TOTAL FB")},
        {toggle(30, "VIBRATO"), list(31, "STRUCTURE"), knob(27, "HOLD 5678")},
        {knob(28, "PITCH 5678"), none(), none()}},
     {66, 66, 66}},
    {"SPACE", Side::Dark, 3, {
        {knob(33, "FREQ A"), knob(34, "FREQ B"), choice(35, "AND / OR", "Or", "And")},
        {toggle(36, "LINK"), knob(37, "TIME 1"), knob(38, "TIME 2")},
        {knob(39, "FEEDBACK"), knob(40, "DELAY MIX"), knob(41, "DELAY MOD 1")}},
     {66, 66, 66}},
    {"SPACE 2", Side::Dark, 2, {
        {knob(42, "DELAY MOD 2"), choice(43, "SELF / LFO", "LFO", "Self"), choice(44, "LFO WAVE", "Triangle", "Square")},
        {knob(45, "DRIVE"), knob(46, "DIST MIX"), none()}},
     {80, 80}},
    {"TUNING", Side::Dark, 3, {
        {list(47, "TUNING SET"), list(48, "ROOT"), list(49, "SNAP")},
        {list(50, "SCALE"), knob(51, "SPREAD"), knob(54, "FINE TUNE")},
        {list(52, "PLAY"), knob(53, "GLIDE"), none()}},
     {66, 66, 66}},
    {"EXTRA", Side::Dark, 2, {
        {knob(55, "DRIFT"), knob(56, "BLEED"), knob(57, "SLOW HAND")},
        {knob(58, "WARMTH"), knob(59, "WIDTH"), knob(60, "BREATH")}},
     {80, 80}},
    {"EXTRA 2", Side::Dark, 2, {
        {knob(61, "BREATH SPEED"), list(62, "HOLD WAKES"), knob(63, "VELOCITY")},
        {knob(64, "PRESS"), knob(65, "BEND"), knob(66, "WHEEL TO MOD")}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 10, 67, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

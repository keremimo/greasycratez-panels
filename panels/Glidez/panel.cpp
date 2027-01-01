// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Glidez, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(166, 48, 55), rgb(124, 25, 31), rgb(255, 255, 255), rgb(231, 207, 208), rgb(207, 135, 130), rgb(16, 16, 18)},
    {rgb(166, 48, 55), rgb(124, 25, 31), rgb(255, 255, 255), rgb(231, 207, 208), rgb(207, 135, 130), rgb(16, 16, 18)},
    {rgb(99, 23, 30), rgb(50, 12, 15), rgb(28, 7, 8), rgb(221, 204, 206), rgb(202, 176, 178), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(180, 67, 58)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(14, "CUTOFF"), knob(15, "SPACE"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"SURFACE", Side::Dark, 3, {
        {list(5, "SPAN"), list(6, "OCTAVE"), knob(1, "A MACRO 1")},
        {list(16, "MODEL A"), knob(2, "A MACRO 2"), knob(3, "A MACRO 3")},
        {knob(4, "A MACRO 4"), list(7, "RIBBON"), list(8, "DOUBLE")}},
     {66, 66, 66}},
    {"SURFACE 2", Side::Dark, 2, {
        {list(9, "PRESS FROM"), knob(10, "ROUNDING"), knob(11, "ROUND SPEED")},
        {knob(12, "GLIDE"), knob(13, "MORPH"), toggle(78, "MPE ON")}},
     {80, 80}},
    {"MPE", Side::Dark, 3, {
        {toggle(77, "PARAMETER LOCK"), list(79, "ZONE"), list(80, "CHANNELS")},
        {knob(81, "BEND RANGE"), toggle(82, "PERF PARAM LOCK"), toggle(83, "PRESS ON")},
        {toggle(84, "SLIDE ON"), none(), none()}},
     {66, 66, 46}},
    {"VOICE", Side::Dark, 2, {
        {list(17, "MODEL B"), choice(18, "MORPH BY", "Knob", "Y", "Press"), knob(19, "B TUNE")},
        {knob(20, "B MACRO 1"), knob(21, "B MACRO 2"), knob(22, "B MACRO 3")}},
     {80, 80}},
    {"VOICE 2", Side::Dark, 2, {
        {knob(23, "B MACRO 4"), list(24, "FILTER"), knob(25, "RESONANCE")},
        {knob(26, "PRESS TO CUTOFF"), none(), none()}},
     {80, 80}},
    {"SHAPE", Side::Dark, 2, {
        {knob(27, "ATTACK"), knob(28, "RELEASE"), knob(29, "PRESS CURVE")},
        {knob(30, "PRESS FLOOR"), knob(31, "VELOCITY"), knob(32, "VIBRATO")}},
     {80, 80}},
    {"SHAPE 2", Side::Dark, 2, {
        {knob(33, "VIBRATO RATE"), list(34, "ROUND WHEN"), knob(35, "DOUBLE LEVEL")},
        {list(36, "KEY"), list(37, "SCALE"), knob(38, "BEND RANGE")}},
     {80, 80}},
    {"MATRIX", Side::Dark, 3, {
        {list(39, "1 SOURCE"), list(40, "1 TO"), knob(41, "1 AMOUNT")},
        {list(42, "1 CURVE"), list(43, "2 SOURCE"), list(44, "2 TO")},
        {knob(45, "2 AMOUNT"), list(46, "2 CURVE"), list(47, "3 SOURCE")}},
     {66, 66, 66}},
    {"MATRIX 2", Side::Dark, 3, {
        {list(48, "3 TO"), knob(49, "3 AMOUNT"), list(50, "3 CURVE")},
        {list(51, "4 SOURCE"), list(52, "4 TO"), knob(53, "4 AMOUNT")},
        {list(54, "4 CURVE"), none(), none()}},
     {66, 66, 66}},
    {"MATRIX 2", Side::Dark, 2, {
        {list(55, "5 SOURCE"), list(56, "5 TO"), knob(57, "5 AMOUNT")},
        {list(58, "5 CURVE"), list(59, "6 SOURCE"), list(60, "6 TO")}},
     {80, 80}},
    {"MATRIX 2B", Side::Dark, 2, {
        {knob(61, "SLOT 6 AMOUNT"), list(62, "SLOT 6 CURVE"), knob(63, "SHAPE 1 RATE")},
        {list(64, "SHAPE 1"), knob(65, "SHAPE 2 RATE"), list(66, "SHAPE 2")}},
     {80, 80}},
    {"SPACE", Side::Dark, 2, {
        {list(67, "SPACE KIND"), knob(68, "SPACE TIME"), knob(69, "SPACE TONE")},
        {knob(70, "SPACE MOD"), knob(71, "PRE DELAY"), knob(72, "WIDTH")}},
     {80, 80}},
    {"SPACE 2", Side::Dark, 2, {
        {knob(73, "FEEDBACK"), knob(74, "DRIVE"), knob(75, "LOW")},
        {knob(76, "HIGH"), none(), none()}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 14, 85, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

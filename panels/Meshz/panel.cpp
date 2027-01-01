// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Meshz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(50, 48, 48), rgb(27, 25, 25), rgb(255, 255, 255), rgb(190, 189, 189), rgb(254, 205, 109), rgb(16, 16, 18)},
    {rgb(50, 48, 48), rgb(27, 25, 25), rgb(255, 255, 255), rgb(190, 189, 189), rgb(254, 205, 109), rgb(16, 16, 18)},
    {rgb(57, 23, 27), rgb(29, 12, 14), rgb(16, 7, 8), rgb(211, 204, 205), rgb(188, 176, 177), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(254, 205, 109)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 76, 77, 78, 79, at); }
void env1(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 80, 81, 82, 83, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(61, "IN CUTOFF"), knob(108, "REVERB"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"MESH", Side::Dark, 3, {
        {knob(3, "CROSS AMT"), knob(1, "MORPH"), toggle(124, "WEAVE")},
        {knob(125, "WEAVE AMT"), knob(2, "FEEDBACK"), knob(4, "SPREAD")},
        {list(5, "EXC TYPE"), knob(6, "EXC DECAY"), knob(7, "EXC COLOR")}},
     {66, 66, 66}},
    {"MESH 2", Side::Dark, 2, {
        {knob(8, "EXC LEVEL"), knob(9, "EXC REPEAT"), list(10, "EXC RATE")},
        {knob(11, "LOOP DAMP"), none(), none()}},
     {80, 80}},
    {"LINES", Side::Dark, 3, {
        {knob(12, "L1 SEMI"), list(13, "L1 HARM"), list(14, "L1 ECHO")},
        {knob(15, "L1 LEVEL"), knob(16, "L2 SEMI"), list(17, "L2 HARM")},
        {list(18, "L2 ECHO"), knob(19, "L2 LEVEL"), knob(20, "L3 SEMI")}},
     {66, 66, 66}},
    {"LINES 2", Side::Dark, 3, {
        {list(21, "L3 HARM"), list(22, "L3 ECHO"), knob(23, "L3 LEVEL")},
        {knob(24, "L4 SEMI"), list(25, "L4 HARM"), list(26, "L4 ECHO")},
        {knob(27, "L4 LEVEL"), none(), none()}},
     {66, 66, 66}},
    {"DETAIL", Side::Dark, 3, {
        {knob(28, "L1 FINE"), knob(29, "L1 PAN"), knob(30, "L1 IN CUT")},
        {knob(31, "L1 FB CUT"), knob(32, "L2 FINE"), knob(33, "L2 PAN")},
        {knob(34, "L2 IN CUT"), knob(35, "L2 FB CUT"), knob(36, "L3 FINE")}},
     {66, 66, 66}},
    {"DETAIL 2", Side::Dark, 3, {
        {knob(37, "L3 PAN"), knob(38, "L3 IN CUT"), knob(39, "L3 FB CUT")},
        {knob(40, "L4 FINE"), knob(41, "L4 PAN"), knob(42, "L4 IN CUT")},
        {knob(43, "L4 FB CUT"), none(), none()}},
     {66, 66, 66}},
    {"MATRIX", Side::Dark, 3, {
        {knob(44, "L1 TO L1"), knob(45, "L1 TO L2"), knob(46, "L1 TO L3")},
        {knob(47, "L1 TO L4"), knob(48, "L2 TO L1"), knob(49, "L2 TO L2")},
        {knob(50, "L2 TO L3"), knob(51, "L2 TO L4"), knob(52, "L3 TO L1")}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 44, 9},
    {"MATRIX 2", Side::Dark, 3, {
        {knob(53, "L3 TO L2"), knob(54, "L3 TO L3"), knob(55, "L3 TO L4")},
        {knob(56, "L4 TO L1"), knob(57, "L4 TO L2"), knob(58, "L4 TO L3")},
        {knob(59, "L4 TO L4"), none(), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 53, 7},
    {"FILTER", Side::Dark, 3, {
        {list(60, "IN TYPE"), knob(62, "IN RESO"), knob(63, "IN MIX")},
        {list(64, "FB TYPE"), knob(65, "FB CUTOFF"), knob(66, "FB RESO")},
        {knob(67, "FB KEY"), list(68, "OUT TYPE"), knob(69, "OUT CUTOFF")}},
     {66, 66, 66}},
    {"FILTER 2", Side::Dark, 2, {
        {knob(70, "OUT RESO"), knob(71, "OUT ENV"), knob(72, "FB LIMIT")},
        {list(73, "PHASE MODE"), knob(74, "DRY EXC"), knob(75, "OUT KEY")}},
     {80, 80}},
    {"ENV", Side::Dark, 2, {
        {knob(76, "ATTACK"), knob(77, "DECAY"), knob(78, "SUSTAIN")},
        {knob(79, "RELEASE"), none(), none()}},
     {66, 66}, -1, env0, 64},
    {"ENV 2", Side::Dark, 2, {
        {knob(80, "ATTACK"), knob(81, "DECAY"), knob(82, "SUSTAIN")},
        {knob(83, "RELEASE"), none(), none()}},
     {66, 66}, -1, env1, 64},
    {"ENV 3", Side::Dark, 3, {
        {knob(84, "1 RATE"), list(85, "1 SHAPE"), list(86, "1 SYNC")},
        {knob(87, "1 FADE"), knob(88, "2 RATE"), list(89, "2 SHAPE")},
        {list(90, "2 SYNC"), knob(91, "2 FADE"), none()}},
     {66, 66, 66}},
    {"MOD", Side::Dark, 2, {
        {list(92, "1 SOURCE"), list(93, "1 TARGET"), knob(94, "1 AMOUNT")},
        {list(95, "2 SOURCE"), list(96, "2 TARGET"), knob(97, "2 AMOUNT")}},
     {80, 80}},
    {"MOD 2", Side::Dark, 2, {
        {list(98, "3 SOURCE"), list(99, "3 TARGET"), knob(100, "3 AMOUNT")},
        {list(101, "4 SOURCE"), list(102, "4 TARGET"), knob(103, "4 AMOUNT")}},
     {80, 80}},
    {"FX", Side::Dark, 2, {
        {knob(104, "CHORUS"), knob(105, "CHORUS RATE"), knob(106, "CHORUS DEPTH")},
        {knob(107, "WIDTH"), knob(109, "REVERB SIZE"), knob(110, "REVERB DAMP")}},
     {80, 80}},
    {"FX 2", Side::Dark, 2, {
        {knob(111, "REVERB MOD"), knob(112, "DRIVE"), knob(113, "LOW")},
        {knob(114, "HIGH"), knob(115, "MORPH GLIDE"), none()}},
     {80, 80}},
    {"PLAY", Side::Dark, 3, {
        {list(116, "VOICES"), knob(117, "GLIDE"), list(118, "BEND")},
        {knob(119, "FINE TUNE"), knob(120, "VEL LEVEL"), knob(121, "VEL EXC")},
        {knob(122, "DRIFT"), knob(123, "ENV FOLLOW"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 19, 126, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

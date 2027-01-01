// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Glimmerz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(40, 42, 44), rgb(19, 20, 22), rgb(255, 255, 255), rgb(188, 188, 188), rgb(208, 96, 77), rgb(16, 16, 18)},
    {rgb(40, 42, 44), rgb(19, 20, 22), rgb(255, 255, 255), rgb(188, 188, 188), rgb(208, 96, 77), rgb(16, 16, 18)},
    {rgb(53, 21, 26), rgb(27, 11, 13), rgb(15, 6, 7), rgb(211, 204, 205), rgb(186, 175, 177), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(208, 96, 77)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 33, 34, 35, 36, at); }
void env1(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 37, 38, 39, 40, at); }
void env2(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 41, 42, 43, 44, at); }
void env3(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 81, 82, 83, 84, at); }
void env4(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 85, 86, 87, 88, at); }
void env5(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 89, 90, 91, 92, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(26, "A CUTOFF"), knob(2, "BRIGHT"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"GLIMMERZ", Side::Dark, 3, {
        {list(9, "A1 WAVE"), list(57, "B1 WAVE"), knob(1, "SCAN")},
        {knob(3, "SHIMMER"), knob(4, "WASH"), knob(5, "WILD")},
        {knob(6, "BLEND A-B"), list(7, "KEY MODE"), knob(8, "SPLIT KEY")}},
     {66, 66, 66}},
    {"GLIMMERZ 2", Side::Dark, 2, {
        {toggle(105, "ARP"), list(106, "ARP PATTERN"), list(107, "ARP RATE")},
        {list(108, "ARP RANGE"), none(), none()}},
     {80, 80}},
    {"LAYER A", Side::Dark, 3, {
        {knob(10, "A1 FRAME"), list(13, "A2 WAVE"), knob(14, "A2 FRAME")},
        {knob(11, "A1 SEMI"), knob(12, "A1 FINE"), knob(15, "A2 SEMI")},
        {knob(16, "A2 FINE"), list(17, "A SCAN SOURCE 1"), knob(18, "A SCAN AMT 1")}},
     {66, 66, 66}},
    {"LAYER A 2", Side::Dark, 2, {
        {list(19, "SCAN SOURCE 2"), knob(20, "SCAN AMOUNT 2"), knob(21, "BALANCE 1-2")},
        {knob(22, "LEVEL"), knob(23, "PAN"), knob(24, "APART")}},
     {80, 80}},
    {"A FILTER", Side::Dark, 3, {
        {list(25, "FILTER TYPE"), knob(27, "RESONANCE"), knob(28, "FILTER KEYS")},
        {knob(29, "FILTER ENV"), list(30, "FILTER SOURCE"), knob(31, "FILTER AMOUNT")},
        {knob(32, "FILTER DRIVE"), none(), none()}},
     {66, 66, 66}},
    {"A FILTER 2", Side::Dark, 2, {
        {knob(33, "FILTER ATTACK"), knob(34, "FILTER DECAY"), knob(35, "FLT SUSTAIN")},
        {knob(36, "FILTER REL"), none(), none()}},
     {66, 66}, -1, env0, 64},
    {"A FILTER 3", Side::Dark, 2, {
        {knob(37, "AMP ATTACK"), knob(38, "AMP DECAY"), knob(39, "AMP SUSTAIN")},
        {knob(40, "AMP RELEASE"), none(), none()}},
     {66, 66}, -1, env1, 64},
    {"A MOD", Side::Dark, 2, {
        {knob(41, "MOD ATTACK"), knob(42, "MOD DECAY"), knob(43, "MOD SUSTAIN")},
        {knob(44, "MOD RELEASE"), none(), none()}},
     {66, 66}, -1, env2, 64},
    {"A MOD 2", Side::Dark, 2, {
        {knob(45, "LFO RATE"), list(46, "LFO SHAPE"), list(47, "LFO SYNC")},
        {knob(48, "LFO DELAY"), knob(49, "NOISE RATE"), list(50, "NOISE SYNC")}},
     {80, 80}},
    {"A MOD 3", Side::Dark, 2, {
        {knob(51, "NOISE SMOOTH"), knob(52, "VELOCITY"), list(53, "PITCH SOURCE 1")},
        {knob(54, "PITCH AMT 1"), list(55, "PITCH SOURCE 2"), knob(56, "PITCH AMT 2")}},
     {80, 80}},
    {"LAYER B", Side::Dark, 3, {
        {knob(58, "B1 FRAME"), list(61, "B2 WAVE"), knob(62, "B2 FRAME")},
        {knob(59, "B1 SEMI"), knob(60, "B1 FINE"), knob(63, "B2 SEMI")},
        {knob(64, "B2 FINE"), list(65, "B SCAN SOURCE 1"), knob(66, "B SCAN AMT 1")}},
     {66, 66, 66}},
    {"LAYER B 2", Side::Dark, 2, {
        {list(67, "SCAN SOURCE 2"), knob(68, "SCAN AMOUNT 2"), knob(69, "BALANCE 1-2")},
        {knob(70, "LEVEL"), knob(71, "PAN"), knob(72, "APART")}},
     {80, 80}},
    {"B FILTER", Side::Dark, 3, {
        {list(73, "FILTER TYPE"), knob(74, "CUTOFF"), knob(75, "RESONANCE")},
        {knob(76, "FILTER KEYS"), knob(77, "FILTER ENV"), list(78, "FILTER SOURCE")},
        {knob(79, "FILTER AMOUNT"), knob(80, "FILTER DRIVE"), none()}},
     {66, 66, 66}},
    {"B FILTER 2", Side::Dark, 2, {
        {knob(81, "FILTER ATTACK"), knob(82, "FILTER DECAY"), knob(83, "FLT SUSTAIN")},
        {knob(84, "FILTER REL"), none(), none()}},
     {66, 66}, -1, env3, 64},
    {"B FILTER 3", Side::Dark, 2, {
        {knob(85, "AMP ATTACK"), knob(86, "AMP DECAY"), knob(87, "AMP SUSTAIN")},
        {knob(88, "AMP RELEASE"), none(), none()}},
     {66, 66}, -1, env4, 64},
    {"B MOD", Side::Dark, 2, {
        {knob(89, "MOD ATTACK"), knob(90, "MOD DECAY"), knob(91, "MOD SUSTAIN")},
        {knob(92, "MOD RELEASE"), none(), none()}},
     {66, 66}, -1, env5, 64},
    {"B MOD 2", Side::Dark, 2, {
        {knob(93, "LFO RATE"), list(94, "LFO SHAPE"), list(95, "LFO SYNC")},
        {knob(96, "LFO DELAY"), knob(97, "NOISE RATE"), list(98, "NOISE SYNC")}},
     {80, 80}},
    {"B MOD 3", Side::Dark, 2, {
        {knob(99, "NOISE SMOOTH"), knob(100, "VELOCITY"), list(101, "PITCH SOURCE 1")},
        {knob(102, "PITCH AMT 1"), list(103, "PITCH SOURCE 2"), knob(104, "PITCH AMT 2")}},
     {80, 80}},
    {"ARP", Side::Dark, 3, {
        {knob(110, "SWING"), knob(109, "GATE"), toggle(113, "HOLD")},
        {list(114, "PLAYS"), knob(111, "ACCENT"), knob(112, "SCAN")},
        {list(115, "ADD"), knob(116, "CHANCE"), none()}},
     {66, 66, 66}},
    {"FX", Side::Dark, 3, {
        {list(117, "INSERT TYPE"), knob(118, "INSERT TIME"), knob(119, "INSERT TONE")},
        {knob(120, "INSERT MIX"), list(121, "SPACE TYPE"), knob(122, "SPACE TIME")},
        {knob(123, "SPACE TONE"), knob(124, "SPACE MIX"), knob(125, "INSERT DEPTH")}},
     {66, 66, 66}},
    {"FX 2", Side::Dark, 2, {
        {knob(126, "SPACE DEPTH"), knob(127, "WIDTH"), list(128, "FX ROUTE")},
        {knob(129, "LOW"), knob(130, "MID"), knob(131, "HIGH")}},
     {80, 80}},
    {"PLAY", Side::Dark, 2, {
        {list(132, "VOICES"), knob(133, "GLIDE"), list(134, "BEND")},
        {list(135, "OCTAVE"), knob(136, "WHEEL SCAN"), knob(137, "WHEEL VIBRATO")}},
     {80, 80}},
    {"PLAY 2", Side::Dark, 2, {
        {knob(138, "PRESS SCAN"), knob(139, "PRESS BRIGHT"), knob(140, "DRIFT")},
        {choice(141, "PHASE", "Free", "Reset"), choice(142, "FRAMES", "Stepped", "Smooth"), knob(143, "GRAIN")}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 24, 144, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

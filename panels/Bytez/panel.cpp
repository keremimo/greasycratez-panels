// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Bytez, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(44, 49, 49), rgb(22, 27, 26), rgb(255, 255, 255), rgb(188, 190, 190), rgb(253, 213, 115), rgb(16, 16, 18)},
    {rgb(44, 49, 49), rgb(22, 27, 26), rgb(255, 255, 255), rgb(188, 190, 190), rgb(253, 213, 115), rgb(16, 16, 18)},
    {rgb(55, 24, 28), rgb(28, 12, 14), rgb(15, 7, 8), rgb(211, 204, 205), rgb(187, 176, 178), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(253, 213, 115)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 56, 57, 58, 59, at); }
void env1(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 60, 61, 62, 63, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(41, "CUTOFF"), knob(92, "REVERB"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"BYTEZ", Side::Dark, 3, {
        {list(1, "FORMULA"), list(10, "BITS"), toggle(100, "MUTATE")},
        {knob(101, "MUTATE AMT"), knob(2, "VAR A"), knob(3, "VAR B")},
        {knob(4, "VAR C"), list(5, "CLOCK MODE"), knob(6, "RATE")}},
     {66, 66, 66}},
    {"BYTEZ 2", Side::Dark, 2, {
        {knob(7, "VAR D"), knob(8, "RECURS"), list(9, "CORE")},
        {knob(11, "SMOOTH"), none(), none()}},
     {80, 80}},
    {"COMPOSE", Side::Dark, 3, {
        {list(12, "OP 1"), list(13, "SHIFT 1"), knob(14, "MULT 1")},
        {knob(15, "MASK 1"), list(16, "OP 2"), list(17, "SHIFT 2")},
        {list(18, "VAR LINK"), knob(19, "MASK 2"), list(20, "JOIN OP")}},
     {66, 66, 66}},
    {"COMPOSE 2", Side::Dark, 3, {
        {list(21, "SHIFT 3"), knob(22, "BIT FOLD"), knob(23, "STEREO DT")},
        {list(24, "LOOP MODE"), knob(25, "LOOP START"), list(26, "LOOP LEN")},
        {list(27, "DIRECTION"), none(), none()}},
     {66, 66, 66}},
    {"LAYER B", Side::Dark, 2, {
        {list(28, "FORMULA"), knob(29, "VAR A"), knob(30, "VAR B")},
        {knob(31, "LEVEL"), list(32, "ROLE"), knob(33, "RATIO")}},
     {80, 80}},
    {"LAYER B 2", Side::Dark, 2, {
        {list(34, "B BITS"), knob(35, "B PAN"), knob(36, "CV RATE")},
        {list(37, "CV TARGET"), knob(38, "CV DEPTH"), knob(39, "CV SLEW")}},
     {80, 80}},
    {"FILTER", Side::Dark, 3, {
        {list(40, "FLT TYPE"), knob(42, "RESO"), knob(43, "FLT ENV")},
        {knob(44, "KEY TRACK"), knob(45, "VEL CUT"), knob(46, "DRIVE")},
        {knob(47, "FOLD"), knob(48, "SUB OSC"), choice(49, "SUB WAVE", "Sine", "Tri", "Square")}},
     {66, 66, 66}},
    {"FILTER 2", Side::Dark, 2, {
        {knob(50, "HI CUT"), knob(51, "DC HIGH"), knob(52, "LOW")},
        {knob(53, "MID"), knob(54, "HIGH"), knob(55, "WIDTH")}},
     {80, 80}},
    {"ENV", Side::Dark, 2, {
        {knob(56, "ATTACK"), knob(57, "DECAY"), knob(58, "SUSTAIN")},
        {knob(59, "RELEASE"), none(), none()}},
     {66, 66}, -1, env0, 64},
    {"ENV 2", Side::Dark, 2, {
        {knob(60, "ATTACK"), knob(61, "DECAY"), knob(62, "SUSTAIN")},
        {knob(63, "RELEASE"), none(), none()}},
     {66, 66}, -1, env1, 64},
    {"ENV 3", Side::Dark, 3, {
        {knob(64, "1 RATE"), list(65, "1 SHAPE"), list(66, "1 SYNC")},
        {knob(67, "1 FADE"), knob(68, "2 RATE"), list(69, "2 SHAPE")},
        {list(70, "2 SYNC"), knob(71, "2 FADE"), none()}},
     {66, 66, 66}},
    {"MOD", Side::Dark, 2, {
        {list(72, "1 SOURCE"), list(73, "1 TARGET"), knob(74, "1 AMOUNT")},
        {list(75, "2 SOURCE"), list(76, "2 TARGET"), knob(77, "2 AMOUNT")}},
     {80, 80}},
    {"MOD 2", Side::Dark, 2, {
        {list(78, "3 SOURCE"), list(79, "3 TARGET"), knob(80, "3 AMOUNT")},
        {list(81, "4 SOURCE"), list(82, "4 TARGET"), knob(83, "4 AMOUNT")}},
     {80, 80}},
    {"FX", Side::Dark, 3, {
        {knob(84, "CHORUS"), knob(85, "CH RATE"), knob(86, "CH DEPTH")},
        {knob(87, "CH SPREAD"), knob(88, "DELAY MIX"), list(89, "DELAY TIME")},
        {knob(90, "DELAY FB"), knob(91, "DELAY TONE"), knob(93, "REV SIZE")}},
     {66, 66, 66}},
    {"FX 2", Side::Dark, 2, {
        {knob(94, "REV DAMP"), knob(95, "SHIMMER"), list(96, "VOICES")},
        {knob(97, "GLIDE"), list(98, "BEND"), knob(99, "VEL LEVEL")}},
     {80, 80}},
    {"BENT", Side::Board, 3, {
        {knob(102, "XTAL SAG"), knob(103, "BIT FLIP"), knob(104, "ADDR SHORT")},
        {knob(105, "RAIL STARVE"), knob(106, "BUS LEAK"), knob(107, "GLITCH HOLD")},
        {list(108, "ALU CHIP"), toggle(109, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 17, 110, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

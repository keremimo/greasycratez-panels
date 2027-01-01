// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Phazes, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(114, 209, 202), rgb(80, 161, 154), rgb(16, 16, 18), rgb(27, 40, 40), rgb(50, 86, 84), rgb(255, 255, 255)},
    {rgb(114, 209, 202), rgb(80, 161, 154), rgb(16, 16, 18), rgb(27, 40, 40), rgb(50, 86, 84), rgb(255, 255, 255)},
    {rgb(80, 82, 83), rgb(41, 41, 42), rgb(23, 23, 23), rgb(216, 217, 217), rgb(196, 196, 197), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 17, 18, 19, 20, at); }
void env1(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 21, 22, 23, 24, at); }
void env2(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 33, 34, 35, 36, at); }
void env3(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 37, 38, 39, 40, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(69, "REVERB"), knob(3, "L1 SHAPE"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PHAZE", Side::Dark, 2, {
        {list(1, "L1 WAVE"), list(5, "L2 WAVE"), knob(7, "L2 SHAPE")},
        {knob(9, "TWIN"), knob(10, "RING"), knob(11, "CROSS")}},
     {80, 80}},
    {"PHAZE 2", Side::Dark, 2, {
        {knob(12, "NOISE"), list(2, "L1 WAVE B"), knob(4, "L1 LEVEL")},
        {list(6, "L2 WAVE B"), knob(8, "L2 LEVEL"), none()}},
     {80, 80}},
    {"LINE 1", Side::Dark, 2, {
        {list(13, "OCTAVE"), knob(14, "SEMI"), knob(15, "FINE")},
        {knob(16, "PAN"), none(), none()}},
     {80, 80}},
    {"LINE 1B", Side::Dark, 2, {
        {knob(17, "SHAPE ATTACK"), knob(18, "SHAPE DECAY"), knob(19, "SHAPE SUSTAIN")},
        {knob(20, "SHAPE RELEASE"), none(), none()}},
     {66, 66}, -1, env0, 64},
    {"LINE 1C", Side::Dark, 2, {
        {knob(21, "AMP ATTACK"), knob(22, "AMP DECAY"), knob(23, "AMP SUSTAIN")},
        {knob(24, "AMP RELEASE"), none(), none()}},
     {66, 66}, -1, env1, 64},
    {"LINE 1D", Side::Dark, 2, {
        {knob(25, "ENV AMOUNT"), knob(26, "KEY FOLLOW"), knob(27, "VELOCITY")},
        {knob(28, "LFO"), none(), none()}},
     {80, 80}},
    {"LINE 2", Side::Dark, 2, {
        {list(29, "OCTAVE"), knob(30, "SEMI"), knob(31, "FINE")},
        {knob(32, "PAN"), none(), none()}},
     {80, 80}},
    {"LINE 2B", Side::Dark, 2, {
        {knob(33, "SHAPE ATTACK"), knob(34, "SHAPE DECAY"), knob(35, "SHAPE SUSTAIN")},
        {knob(36, "SHAPE RELEASE"), none(), none()}},
     {66, 66}, -1, env2, 64},
    {"LINE 2C", Side::Dark, 2, {
        {knob(37, "AMP ATTACK"), knob(38, "AMP DECAY"), knob(39, "AMP SUSTAIN")},
        {knob(40, "AMP RELEASE"), none(), none()}},
     {66, 66}, -1, env3, 64},
    {"LINE 2D", Side::Dark, 2, {
        {knob(41, "ENV AMOUNT"), knob(42, "KEY FOLLOW"), knob(43, "VELOCITY")},
        {knob(44, "LFO"), none(), none()}},
     {80, 80}},
    {"MOD", Side::Dark, 3, {
        {knob(45, "VIBRATO"), knob(46, "VIBRATO RATE"), list(47, "VIBRATO SHAPE")},
        {knob(48, "VIBRATO DELAY"), knob(49, "LFO RATE"), list(50, "LFO SHAPE")},
        {list(51, "LFO SYNC"), knob(52, "LFO SPREAD"), knob(53, "PITCH AMOUNT")}},
     {66, 66, 66}},
    {"MOD 2", Side::Dark, 3, {
        {knob(54, "PITCH TIME"), list(55, "PITCH TO"), knob(56, "DRIFT")},
        {knob(57, "PRESS SHAPE"), knob(58, "WHEEL SHAPE"), knob(59, "WHEEL VIBRATO")},
        {knob(60, "PRESS LEVEL"), none(), none()}},
     {66, 66, 66}},
    {"FX", Side::Dark, 3, {
        {knob(61, "CHORUS"), knob(62, "CHORUS RATE"), knob(63, "CHORUS DEPTH")},
        {knob(64, "WIDTH"), knob(65, "DELAY"), list(66, "DELAY TIME")},
        {knob(67, "DELAY REPEAT"), knob(68, "DELAY TONE"), knob(70, "REVERB SIZE")}},
     {66, 66, 66}},
    {"FX 2", Side::Dark, 2, {
        {knob(71, "REVERB DAMP"), knob(72, "REVERB MOD"), knob(73, "DRIVE")},
        {knob(74, "LOW"), knob(75, "HIGH"), none()}},
     {80, 80}},
    {"PLAY", Side::Dark, 3, {
        {list(76, "VOICES"), knob(77, "GLIDE"), list(78, "BEND")},
        {knob(79, "VEL LEVEL"), list(80, "OCTAVE"), knob(81, "FINE TUNE")},
        {knob(82, "SUB"), knob(83, "ENV KEY FOLLOW"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 16, 84, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

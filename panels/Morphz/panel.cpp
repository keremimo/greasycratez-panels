// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Morphz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(49, 51, 61), rgb(26, 28, 36), rgb(255, 255, 255), rgb(190, 190, 193), rgb(201, 142, 63), rgb(16, 16, 18)},
    {rgb(49, 51, 61), rgb(26, 28, 36), rgb(255, 255, 255), rgb(190, 190, 193), rgb(201, 142, 63), rgb(16, 16, 18)},
    {rgb(56, 25, 32), rgb(28, 13, 16), rgb(15, 7, 9), rgb(211, 204, 206), rgb(187, 177, 179), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(201, 142, 63)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 40, 41, 42, 43, at); }
void env1(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 44, 45, 46, 47, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(32, "CUTOFF"), knob(64, "REVERB"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"MORPH", Side::Dark, 3, {
        {list(12, "A MODEL"), list(16, "B MODEL"), list(20, "C MODEL")},
        {list(24, "D MODEL"), knob(1, "MORPH X"), knob(2, "MORPH Y")},
        {list(5, "PATH"), knob(3, "PATH SIZE"), knob(4, "PATH RATE")}},
     {66, 66, 66}},
    {"MORPH 2", Side::Dark, 2, {
        {list(6, "PATH SYNC"), choice(7, "PATH START", "Free", "Note", "Once"), knob(8, "PATH TURN")},
        {knob(9, "BRIGHT"), knob(10, "FORMANT"), knob(11, "TIME")}},
     {80, 80}},
    {"SOURCES", Side::Dark, 2, {
        {knob(13, "A LEVEL"), knob(14, "A TUNE"), knob(15, "A TONE")},
        {knob(17, "B LEVEL"), knob(18, "B TUNE"), knob(19, "B TONE")}},
     {80, 80}},
    {"SOURCES 2", Side::Dark, 2, {
        {knob(21, "C LEVEL"), knob(22, "C TUNE"), knob(23, "C TONE")},
        {knob(25, "D LEVEL"), knob(26, "D TUNE"), knob(27, "D TONE")}},
     {80, 80}},
    {"SHAPE", Side::Dark, 2, {
        {knob(28, "ODD EVEN"), knob(29, "STRETCH"), knob(30, "DRIFT")},
        {knob(31, "SPREAD"), knob(33, "PEAK"), knob(34, "FILTER ENV")}},
     {80, 80}},
    {"SHAPE 2", Side::Dark, 2, {
        {knob(35, "FILTER KEY"), knob(36, "VOWEL"), knob(37, "VOWEL MIX")},
        {knob(38, "NOISE"), knob(39, "NOISE TONE"), none()}},
     {80, 80}},
    {"ENV", Side::Dark, 2, {
        {knob(40, "ATTACK"), knob(41, "DECAY"), knob(42, "SUSTAIN")},
        {knob(43, "RELEASE"), none(), none()}},
     {66, 66}, -1, env0, 64},
    {"ENV 2", Side::Dark, 2, {
        {knob(44, "ATTACK"), knob(45, "DECAY"), knob(46, "SUSTAIN")},
        {knob(47, "RELEASE"), none(), none()}},
     {66, 66}, -1, env1, 64},
    {"ENV 3", Side::Dark, 3, {
        {knob(48, "LFO RATE"), knob(49, "VIBRATO"), knob(50, "WOBBLE")},
        {knob(51, "LFO DELAY"), knob(52, "ENV TO X"), knob(53, "ENV TO Y")},
        {knob(54, "VEL BRIGHT"), knob(55, "VEL LEVEL"), none()}},
     {66, 66, 66}},
    {"FX", Side::Dark, 3, {
        {knob(56, "CHORUS"), knob(57, "CHORUS RATE"), knob(58, "CHORUS DEPTH")},
        {knob(59, "WIDTH"), knob(60, "DELAY"), list(61, "DELAY TIME")},
        {knob(62, "DELAY REPEAT"), knob(63, "DELAY TONE"), knob(65, "REVERB SIZE")}},
     {66, 66, 66}},
    {"FX 2", Side::Dark, 2, {
        {knob(66, "REVERB DAMP"), knob(67, "REVERB MOD"), knob(68, "DRIVE")},
        {knob(69, "LOW"), knob(70, "HIGH"), none()}},
     {80, 80}},
    {"PLAY", Side::Dark, 3, {
        {list(71, "VOICES"), knob(72, "GLIDE"), list(73, "BEND")},
        {knob(74, "FINE TUNE"), list(75, "WHEEL"), knob(76, "WHEEL AMT")},
        {list(77, "PRESSURE"), knob(78, "PRESS AMT"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 13, 79, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

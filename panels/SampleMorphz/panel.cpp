// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// SampleMorphz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(195, 164, 104), rgb(159, 132, 82), rgb(16, 16, 18), rgb(27, 25, 23), rgb(114, 49, 42), rgb(255, 255, 255)},
    {rgb(195, 164, 104), rgb(159, 132, 82), rgb(16, 16, 18), rgb(27, 25, 23), rgb(114, 49, 42), rgb(255, 255, 255)},
    {rgb(105, 58, 37), rgb(53, 30, 19), rgb(29, 16, 10), rgb(222, 212, 207), rgb(204, 188, 181), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
constexpr Files files {134, 126, 7, 133, 118, 119, 120, 121, 3};
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 75, 76, 77, 78, at); }
void env1(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 79, 80, 81, 82, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(67, "CUTOFF"), knob(99, "REVERB"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"FILES", Side::Files, 1, {
        {knob(141, "BANK"), none(), list(24, "LOAD TO")}},
     {62}, -1, nullptr, 138, nullptr, false, -1, 0, &files},
    {"MORPH", Side::Dark, 3, {
        {knob(4, "MORPH X"), knob(5, "MORPH Y"), toggle(114, "RECORD")},
        {toggle(115, "PLAY MOTION"), knob(6, "PATH SIZE"), knob(7, "PATH TURN")},
        {list(8, "PATH"), list(9, "TAKE"), knob(10, "SPEED")}},
     {66, 66, 66}},
    {"MORPH 2", Side::Dark, 2, {
        {choice(11, "PATH START", "Free", "Note", "Once"), knob(1, "BRIGHT"), knob(2, "FORMANT")},
        {knob(3, "TIME"), none(), none()}},
     {80, 80}},
    {"MOTION", Side::Dark, 3, {
        {toggle(116, "UNDO MOTION"), toggle(117, "CLEAR MOTION"), list(12, "RECORD LENGTH")},
        {choice(13, "RECORD BEGIN", "Touch", "Note", "Bar"), choice(14, "RECORD MODE", "New", "Overdub"), choice(15, "RECORD SNAP", "Off", "Beat", "Bar")},
        {list(16, "DIRECTION"), list(17, "STEP"), knob(18, "SMOOTH")}},
     {66, 66, 66}},
    {"MOTION 2", Side::Dark, 2, {
        {knob(19, "HUMAN"), list(20, "PATH SYNC"), knob(21, "PATH RATE")},
        {knob(22, "FAN"), knob(23, "VEL SIZE"), none()}},
     {80, 80}},
    {"SAMPLES", Side::Dark, 2, {
        {toggle(122, "TO A"), toggle(123, "TO B"), toggle(124, "TO C")},
        {toggle(125, "TO D"), knob(25, "BROWSE"), list(26, "KEEP")}},
     {60, 80}},
    {"SAMPLES 2", Side::Dark, 2, {
        {knob(27, "MAX LENGTH"), knob(28, "REAL ATTACK"), knob(29, "KEEP BODY")},
        {knob(30, "PITCH LIFE"), none(), none()}},
     {80, 80}},
    {"SOURCES", Side::Dark, 3, {
        {list(31, "A SOURCE"), list(35, "B SOURCE"), list(39, "C SOURCE")},
        {list(43, "D SOURCE"), knob(32, "A LEVEL"), knob(33, "A TUNE")},
        {knob(34, "A TONE"), knob(36, "B LEVEL"), knob(37, "B TUNE")}},
     {66, 66, 66}},
    {"SOURCES 2", Side::Dark, 3, {
        {knob(38, "B TONE"), knob(40, "C LEVEL"), knob(41, "C TUNE")},
        {knob(42, "C TONE"), knob(44, "D LEVEL"), knob(45, "D TUNE")},
        {knob(46, "D TONE"), none(), none()}},
     {66, 66, 66}},
    {"CUT", Side::Dark, 3, {
        {knob(47, "A START"), knob(51, "B START"), knob(55, "C START")},
        {knob(59, "D START"), list(48, "A LOOP"), knob(49, "A REAL")},
        {knob(50, "A ROOT"), list(52, "B LOOP"), knob(53, "B REAL")}},
     {66, 66, 66}},
    {"CUT 2", Side::Dark, 3, {
        {knob(54, "B ROOT"), list(56, "C LOOP"), knob(57, "C REAL")},
        {knob(58, "C ROOT"), list(60, "D LOOP"), knob(61, "D REAL")},
        {knob(62, "D ROOT"), none(), none()}},
     {66, 66, 66}},
    {"SHAPE", Side::Dark, 2, {
        {knob(63, "ODD EVEN"), knob(64, "STRETCH"), knob(65, "DRIFT")},
        {knob(66, "SPREAD"), knob(68, "PEAK"), knob(69, "FILTER ENV")}},
     {80, 80}},
    {"SHAPE 2", Side::Dark, 2, {
        {knob(70, "FILTER KEY"), knob(71, "VOWEL"), knob(72, "VOWEL MIX")},
        {knob(73, "NOISE"), knob(74, "NOISE TONE"), none()}},
     {80, 80}},
    {"ENV", Side::Dark, 2, {
        {knob(75, "ATTACK"), knob(76, "DECAY"), knob(77, "SUSTAIN")},
        {knob(78, "RELEASE"), none(), none()}},
     {66, 66}, -1, env0, 64},
    {"ENV 2", Side::Dark, 2, {
        {knob(79, "ATTACK"), knob(80, "DECAY"), knob(81, "SUSTAIN")},
        {knob(82, "RELEASE"), none(), none()}},
     {66, 66}, -1, env1, 64},
    {"ENV 3", Side::Dark, 3, {
        {knob(83, "LFO RATE"), knob(84, "VIBRATO"), knob(85, "WOBBLE")},
        {knob(86, "LFO DELAY"), knob(87, "ENV TO X"), knob(88, "ENV TO Y")},
        {knob(89, "VEL BRIGHT"), knob(90, "VEL LEVEL"), none()}},
     {66, 66, 66}},
    {"FX", Side::Dark, 3, {
        {knob(91, "CHORUS"), knob(92, "CHORUS RATE"), knob(93, "CHORUS DEPTH")},
        {knob(94, "WIDTH"), knob(95, "DELAY"), list(96, "DELAY TIME")},
        {knob(97, "DELAY REPEAT"), knob(98, "DELAY TONE"), knob(100, "REVERB SIZE")}},
     {66, 66, 66}},
    {"FX 2", Side::Dark, 2, {
        {knob(101, "REVERB DAMP"), knob(102, "REVERB MOD"), knob(103, "DRIVE")},
        {knob(104, "LOW"), knob(105, "HIGH"), none()}},
     {80, 80}},
    {"PLAY", Side::Dark, 3, {
        {list(106, "VOICES"), knob(107, "GLIDE"), list(108, "BEND")},
        {knob(109, "FINE TUNE"), list(110, "WHEEL"), knob(111, "WHEEL AMT")},
        {list(112, "PRESSURE"), knob(113, "PRESS AMT"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 20, 142, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

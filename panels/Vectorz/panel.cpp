// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Vectorz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(39, 41, 49), rgb(18, 20, 26), rgb(255, 255, 255), rgb(187, 188, 190), rgb(62, 111, 223), rgb(255, 255, 255)},
    {rgb(39, 41, 49), rgb(18, 20, 26), rgb(255, 255, 255), rgb(187, 188, 190), rgb(62, 111, 223), rgb(255, 255, 255)},
    {rgb(53, 21, 28), rgb(27, 11, 14), rgb(15, 6, 8), rgb(211, 204, 205), rgb(186, 175, 178), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(62, 111, 223)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 85, 86, 87, 88, at); }
void env1(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 89, 90, 91, 92, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(9, "CUTOFF"), knob(121, "REVERB"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"VECTOR", Side::Dark, 3, {
        {list(25, "A WAVE 1"), list(29, "B WAVE 1"), list(33, "C WAVE 1")},
        {list(37, "D WAVE 1"), knob(1, "MIX A-C"), knob(2, "MIX B-D")},
        {knob(3, "DETUNE"), knob(4, "GRIT"), knob(5, "PATH DEPTH")}},
     {66, 66, 66}},
    {"VECTOR 2", Side::Dark, 2, {
        {knob(6, "PATH SPEED"), list(7, "PATH LOOP"), toggle(8, "PATH SYNC")},
        {knob(10, "RESONANCE"), knob(11, "FILTER ENV"), knob(12, "FILTER DRIVE")}},
     {80, 80}},
    {"PATH", Side::Dark, 2, {
        {knob(21, "TIME 1 TO 2"), knob(22, "TIME 2 TO 3"), knob(23, "TIME 3 TO 4")},
        {knob(24, "TIME 4 TO 1"), knob(13, "POINT 1 A-C"), knob(14, "POINT 1 B-D")}},
     {80, 80}},
    {"PATH 2", Side::Dark, 2, {
        {knob(15, "2 A-C"), knob(16, "2 B-D"), knob(17, "3 A-C")},
        {knob(18, "3 B-D"), knob(19, "4 A-C"), knob(20, "4 B-D")}},
     {80, 80}},
    {"WAVES", Side::Dark, 2, {
        {list(26, "A WAVE 2"), list(27, "A WAVE 3"), list(28, "A WAVE 4")},
        {list(30, "B WAVE 2"), list(31, "B WAVE 3"), list(32, "B WAVE 4")}},
     {80, 80}},
    {"WAVES 2", Side::Dark, 2, {
        {list(34, "C WAVE 2"), list(35, "C WAVE 3"), list(36, "C WAVE 4")},
        {list(38, "D WAVE 2"), list(39, "D WAVE 3"), list(40, "D WAVE 4")}},
     {80, 80}},
    {"OSC", Side::Dark, 3, {
        {list(41, "A STEPS"), list(42, "A SPEED"), knob(43, "A SEMI")},
        {knob(44, "A FINE"), list(45, "B STEPS"), list(46, "B SPEED")},
        {knob(47, "B SEMI"), knob(48, "B FINE"), list(49, "C STEPS")}},
     {66, 66, 66}},
    {"OSC 2", Side::Dark, 3, {
        {list(50, "C SPEED"), knob(51, "C SEMI"), knob(52, "C FINE")},
        {list(53, "D STEPS"), list(54, "D SPEED"), knob(55, "D SEMI")},
        {knob(56, "D FINE"), none(), none()}},
     {66, 66, 66}},
    {"SEQ", Side::Dark, 3, {
        {knob(65, "LEVEL 1"), knob(73, "PITCH 1"), knob(66, "LEVEL 2")},
        {knob(74, "PITCH 2"), knob(67, "LEVEL 3"), knob(75, "PITCH 3")},
        {knob(68, "LEVEL 4"), knob(76, "PITCH 4"), knob(69, "LEVEL 5")}},
     {66, 66, 66}},
    {"SEQ 2", Side::Dark, 3, {
        {knob(77, "PITCH 5"), knob(70, "LEVEL 6"), knob(78, "PITCH 6")},
        {knob(71, "LEVEL 7"), knob(79, "PITCH 7"), knob(72, "LEVEL 8")},
        {knob(80, "PITCH 8"), list(61, "RHYTHM STEPS"), list(57, "STEP")}},
     {66, 66, 66}},
    {"SEQ 3", Side::Dark, 2, {
        {knob(58, "CROSSFADE"), knob(59, "SWING"), choice(60, "RUN", "Key", "Song")},
        {knob(62, "PULSE"), knob(63, "LEVEL DEPTH"), list(64, "PITCH TO")}},
     {80, 80}},
    {"FILTER", Side::Dark, 2, {
        {list(81, "TYPE"), knob(82, "KEYS"), knob(83, "VELOCITY")},
        {knob(84, "PRESSURE"), none(), none()}},
     {80, 80}},
    {"FILTER 2", Side::Dark, 2, {
        {knob(85, "ATTACK"), knob(86, "DECAY"), knob(87, "SUSTAIN")},
        {knob(88, "RELEASE"), none(), none()}},
     {66, 66}, -1, env0, 64},
    {"FILTER 3", Side::Dark, 2, {
        {knob(89, "ATTACK"), knob(90, "DECAY"), knob(91, "SUSTAIN")},
        {knob(92, "RELEASE"), none(), none()}},
     {66, 66}, -1, env1, 64},
    {"FILTER 4", Side::Dark, 2, {
        {knob(93, "STEREO"), knob(94, "DRIFT"), choice(95, "PHASE", "Free", "Reset")},
        {knob(96, "VEL LEVEL"), none(), none()}},
     {80, 80}},
    {"MOD", Side::Dark, 3, {
        {knob(97, "1 RATE"), list(98, "1 SHAPE"), list(99, "1 SYNC")},
        {knob(100, "1 FADE"), knob(101, "1 PITCH"), knob(102, "1 FILTER")},
        {knob(103, "1 MIX A-C"), knob(104, "1 MIX B-D"), knob(105, "2 RATE")}},
     {66, 66, 66}},
    {"MOD 2", Side::Dark, 3, {
        {list(106, "2 SHAPE"), list(107, "2 SYNC"), knob(108, "2 TURN")},
        {knob(109, "2 MIX A-C"), knob(110, "2 MIX B-D"), knob(111, "2 FILTER")},
        {knob(112, "2 LEVEL"), none(), none()}},
     {66, 66, 66}},
    {"FX", Side::Dark, 3, {
        {knob(113, "CHORUS"), knob(114, "CHORUS RATE"), knob(115, "CHORUS DEPTH")},
        {knob(116, "WIDTH"), knob(117, "DELAY"), list(118, "DELAY TIME")},
        {knob(119, "DELAY REPEAT"), knob(120, "DELAY TONE"), knob(122, "REVERB SIZE")}},
     {66, 66, 66}},
    {"FX 2", Side::Dark, 2, {
        {knob(123, "REVERB DAMP"), knob(124, "REVERB MOD"), knob(125, "DRIVE")},
        {knob(126, "LOW"), knob(127, "HIGH"), none()}},
     {80, 80}},
    {"PLAY", Side::Dark, 3, {
        {list(128, "VOICES"), knob(129, "GLIDE"), list(130, "BEND")},
        {list(131, "OCTAVE"), knob(132, "WHEEL VIBRATO"), knob(133, "WHEEL MIX A-C")},
        {knob(134, "PRESS MIX B-D"), knob(135, "VEL MIX A-C"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 21, 136, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

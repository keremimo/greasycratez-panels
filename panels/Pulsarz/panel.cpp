// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Pulsarz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(187, 187, 181), rgb(142, 142, 136), rgb(16, 16, 18), rgb(37, 37, 38), rgb(16, 16, 18), rgb(255, 255, 255)},
    {rgb(187, 187, 181), rgb(142, 142, 136), rgb(16, 16, 18), rgb(37, 37, 38), rgb(16, 16, 18), rgb(255, 255, 255)},
    {rgb(106, 74, 76), rgb(54, 37, 38), rgb(30, 20, 21), rgb(222, 215, 216), rgb(204, 193, 194), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 40, 41, 42, 43, at); }
void env1(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 44, 45, 46, 47, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(13, "F1 FREQ"), knob(64, "REVERB"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PULSAR", Side::Dark, 3, {
        {knob(17, "F2 FREQ"), knob(21, "F3 FREQ"), knob(25, "VOWEL")},
        {knob(26, "VOWEL AMOUNT"), list(1, "WAVE"), list(2, "ENVELOPE")},
        {list(3, "CYCLES"), knob(4, "PULSE DECAY"), list(5, "BURST ON")}},
     {66, 66, 66}},
    {"PULSAR 2", Side::Dark, 3, {
        {list(6, "BURST OFF"), knob(7, "CHANCE"), knob(8, "JITTER")},
        {knob(9, "CHIRP"), knob(10, "SCATTER"), knob(11, "SUB")},
        {knob(12, "AIR"), none(), none()}},
     {66, 66, 66}},
    {"FORMANT", Side::Dark, 2, {
        {knob(14, "F1 LEVEL"), knob(15, "F1 PAN"), knob(16, "F1 TRACK")},
        {knob(18, "F2 LEVEL"), knob(19, "F2 PAN"), knob(20, "F2 TRACK")}},
     {80, 80}},
    {"FORMANT 2", Side::Dark, 2, {
        {knob(22, "F3 LEVEL"), knob(23, "F3 PAN"), knob(24, "F3 TRACK")},
        {knob(27, "FORMANT SHIFT"), none(), none()}},
     {80, 80}},
    {"MOVE", Side::Dark, 2, {
        {knob(28, "ENV FORMANT"), knob(29, "ENV VOWEL"), knob(30, "ENV DECAY")},
        {knob(31, "ENV CHIRP"), knob(32, "VIBRATO"), knob(33, "LFO FORMANT")}},
     {80, 80}},
    {"MOVE 2", Side::Dark, 2, {
        {knob(34, "LFO VOWEL"), knob(35, "TREMOLO"), knob(36, "VEL FORMANT")},
        {knob(37, "PRESS FORMANT"), knob(38, "PRESS VOWEL"), knob(39, "WHEEL VOWEL")}},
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
        {knob(48, "LFO RATE"), list(49, "LFO SHAPE"), list(50, "LFO SYNC")},
        {knob(51, "LFO FADE"), list(52, "OCTAVE"), knob(53, "GLIDE")},
        {list(54, "BEND"), knob(55, "FINE TUNE"), none()}},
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
    {"PLAY", Side::Dark, 2, {
        {list(71, "VOICES"), knob(72, "VEL LEVEL"), knob(73, "PRESS LEVEL")},
        {knob(74, "WHEEL VIBRATO"), none(), none()}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 13, 75, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

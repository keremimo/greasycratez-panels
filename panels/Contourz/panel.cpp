// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Contourz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(40, 40, 39), rgb(19, 19, 18), rgb(255, 255, 255), rgb(188, 188, 187), rgb(72, 126, 129), rgb(255, 255, 255)},
    {rgb(40, 40, 39), rgb(19, 19, 18), rgb(255, 255, 255), rgb(188, 188, 187), rgb(72, 126, 129), rgb(255, 255, 255)},
    {rgb(53, 20, 24), rgb(27, 10, 12), rgb(15, 6, 7), rgb(211, 203, 204), rgb(186, 175, 176), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 23, 24, 25, 26, at); }
void env1(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 27, 28, 29, 30, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(9, "CUTOFF"), knob(11, "REVERB"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"MAP", Side::Dark, 3, {
        {knob(3, "X"), knob(4, "Y"), knob(1, "SIZE")},
        {knob(2, "SPIN"), list(5, "TERRAIN A"), list(6, "TERRAIN B")},
        {knob(7, "MORPH"), knob(8, "ROUGH"), knob(10, "DRIFT")}},
     {66, 66, 66}},
    {"PATH", Side::Dark, 2, {
        {knob(12, "STRETCH"), list(13, "PETALS"), knob(14, "PETAL DEPTH")},
        {knob(15, "STEREO"), knob(16, "HEADING"), knob(17, "SPIN RATE")}},
     {80, 80}},
    {"PATH 2", Side::Dark, 2, {
        {knob(18, "WANDER"), knob(19, "TWIN"), knob(20, "SUB")},
        {knob(21, "FEEDBACK"), knob(22, "KEY TRACK"), none()}},
     {80, 80}},
    {"ENV", Side::Dark, 2, {
        {knob(23, "ATTACK"), knob(24, "DECAY"), knob(25, "SUSTAIN")},
        {knob(26, "RELEASE"), none(), none()}},
     {66, 66}, -1, env0, 64},
    {"ENV 2", Side::Dark, 2, {
        {knob(27, "ATTACK"), knob(28, "DECAY"), knob(29, "SUSTAIN")},
        {knob(30, "RELEASE"), none(), none()}},
     {66, 66}, -1, env1, 64},
    {"ENV 3", Side::Dark, 3, {
        {knob(31, "ENV SIZE"), knob(32, "ENV ROUGH"), knob(33, "ENV MORPH")},
        {knob(34, "ENV CUTOFF"), knob(35, "VEL LEVEL"), knob(36, "VEL SIZE")},
        {knob(37, "PRESS SIZE"), knob(38, "WHEEL MORPH"), none()}},
     {66, 66, 66}},
    {"MOVE", Side::Dark, 3, {
        {list(39, "FILTER TYPE"), knob(40, "RESONANCE"), knob(41, "FILTER KEY")},
        {knob(42, "LFO RATE"), list(43, "LFO SHAPE"), list(44, "LFO SYNC")},
        {knob(45, "LFO FADE"), knob(46, "LFO SIZE"), knob(47, "LFO TRAVEL")}},
     {66, 66, 66}},
    {"MOVE 2", Side::Dark, 2, {
        {knob(48, "LFO MORPH"), knob(49, "LFO CUTOFF"), knob(50, "VIBRATO")},
        {knob(51, "VIBRATO RATE"), knob(52, "VIBRATO DELAY"), knob(53, "WHEEL VIBRATO")}},
     {80, 80}},
    {"FX", Side::Dark, 3, {
        {knob(54, "CHORUS"), knob(55, "CHORUS RATE"), knob(56, "CHORUS DEPTH")},
        {knob(57, "WIDTH"), knob(58, "DELAY"), list(59, "DELAY TIME")},
        {knob(60, "DELAY REPEAT"), knob(61, "DELAY TONE"), knob(62, "REVERB SIZE")}},
     {66, 66, 66}},
    {"FX 2", Side::Dark, 2, {
        {knob(63, "REVERB DAMP"), knob(64, "REVERB MOD"), knob(65, "DRIVE")},
        {knob(66, "LOW"), knob(67, "HIGH"), none()}},
     {80, 80}},
    {"PLAY", Side::Dark, 3, {
        {list(68, "VOICES"), knob(69, "GLIDE"), list(70, "BEND")},
        {list(71, "OCTAVE"), knob(72, "FINE TUNE"), knob(73, "ANALOG")},
        {knob(74, "ENV KEY FOLLOW"), list(75, "START"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 12, 76, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

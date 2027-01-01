// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Breathz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(45, 49, 49), rgb(23, 26, 27), rgb(255, 255, 255), rgb(189, 190, 190), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(45, 49, 49), rgb(23, 26, 27), rgb(255, 255, 255), rgb(189, 190, 190), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(56, 23, 28), rgb(28, 12, 14), rgb(15, 7, 8), rgb(211, 204, 205), rgb(187, 176, 178), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 13, 14, 15, 16, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(22, "CUTOFF"), knob(59, "REVERB"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PLAY", Side::Dark, 3, {
        {list(5, "BODY"), list(75, "WIND BODY"), list(1, "DRIVER")},
        {list(74, "WIND DRIVER"), knob(2, "BREATH"), knob(3, "EMBOUCHURE")},
        {knob(4, "BREATH NOISE"), knob(6, "POSITION"), knob(7, "DAMPING")}},
     {66, 66, 66}},
    {"PLAY 2", Side::Dark, 2, {
        {knob(8, "BRIGHTNESS"), knob(9, "GROWL"), knob(10, "SCREAM")},
        {knob(11, "SPLIT"), knob(12, "SPLIT POINT"), toggle(67, "MPE ON")}},
     {80, 80}},
    {"MPE", Side::Dark, 3, {
        {toggle(66, "PARAMETER LOCK"), list(68, "ZONE"), list(69, "CHANNELS")},
        {knob(70, "BEND RANGE"), toggle(71, "PERF PARAM LOCK"), toggle(72, "PRESS ON")},
        {toggle(73, "SLIDE ON"), none(), none()}},
     {66, 66, 46}},
    {"TONE", Side::Dark, 2, {
        {knob(13, "ATTACK"), knob(14, "DECAY"), knob(15, "SUSTAIN")},
        {knob(16, "RELEASE"), none(), none()}},
     {66, 66}, -1, env0, 64},
    {"TONE 2", Side::Dark, 2, {
        {knob(17, "THROAT"), knob(18, "THROAT AMOUNT"), knob(19, "EDGE")},
        {knob(20, "STIFFNESS"), list(21, "FILTER"), knob(23, "RESONANCE")}},
     {80, 80}},
    {"TONE 3", Side::Dark, 2, {
        {knob(24, "BREATH FOLLOW"), list(25, "BOX"), knob(26, "BOX SIZE")},
        {knob(27, "BOX TONE"), knob(28, "BOX MIX"), none()}},
     {80, 80}},
    {"MOVE", Side::Dark, 3, {
        {knob(29, "VIBRATO RATE"), knob(30, "VIBRATO"), knob(31, "VIBRATO DELAY")},
        {knob(32, "VIBRATO AIR"), knob(33, "GROWL RATE"), knob(34, "FLUTTER")},
        {knob(35, "FLUTTER RATE"), knob(36, "HUMANIZE"), knob(37, "VEL BREATH")}},
     {66, 66, 66}},
    {"MOVE 2", Side::Dark, 3, {
        {knob(38, "VEL TONGUE"), knob(39, "PRESS BREATH"), knob(40, "PRESS GROWL")},
        {knob(41, "WHEEL VIBRATO"), knob(42, "WHEEL GROWL"), knob(43, "WHEEL SCREAM")},
        {knob(44, "SLIDE EMBOUCHURE"), none(), none()}},
     {66, 66, 66}},
    {"KEYS", Side::Dark, 2, {
        {list(45, "VOICES"), knob(46, "GLIDE"), list(47, "OCTAVE")},
        {knob(48, "DUO"), list(49, "BEND"), knob(50, "FINE TUNE")}},
     {80, 80}},
    {"FX", Side::Dark, 3, {
        {knob(51, "CHORUS"), knob(52, "CHORUS RATE"), knob(53, "CHORUS DEPTH")},
        {knob(54, "WIDTH"), knob(55, "DELAY"), list(56, "DELAY TIME")},
        {knob(57, "DELAY REPEAT"), knob(58, "DELAY TONE"), knob(60, "REVERB SIZE")}},
     {66, 66, 66}},
    {"FX 2", Side::Dark, 2, {
        {knob(61, "REVERB DAMP"), knob(62, "REVERB MOD"), knob(63, "DRIVE")},
        {knob(64, "LOW"), knob(65, "HIGH"), none()}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 12, 76, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

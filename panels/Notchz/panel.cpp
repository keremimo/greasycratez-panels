// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Notchz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(215, 208, 191), rgb(165, 159, 145), rgb(16, 16, 18), rgb(54, 53, 51), rgb(16, 16, 18), rgb(255, 255, 255)},
    {rgb(215, 208, 191), rgb(165, 159, 145), rgb(16, 16, 18), rgb(54, 53, 51), rgb(16, 16, 18), rgb(255, 255, 255)},
    {rgb(117, 81, 80), rgb(59, 41, 40), rgb(32, 23, 22), rgb(225, 217, 216), rgb(208, 196, 196), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 29, 30, 31, 32, at); }
void env1(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 33, 34, 35, 36, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(17, "CUTOFF"), knob(53, "REVERB"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PANEL", Side::Dark, 3, {
        {knob(2, "VCO 1 TUNE"), knob(4, "VCO 1 MOD"), choice(9, "VCO 1 SOURCE", "LFO", "Env 1")},
        {knob(3, "VCO 1 WIDTH"), knob(6, "VCO 2 TUNE"), knob(8, "VCO 2 MOD")},
        {choice(10, "VCO 2 SOURCE", "LFO", "Env 2"), knob(7, "VCO 2 WIDTH"), knob(21, "FILTER MOD")}},
     {66, 66, 66}},
    {"PANEL 2", Side::Dark, 3, {
        {choice(22, "FILTER SOURCE", "Env 2", "LFO", "Env 1"), knob(13, "VCO 1"), knob(18, "RESONANCE")},
        {knob(19, "SWEEP"), toggle(20, "BAND-PASS"), knob(14, "VCO 2")},
        {toggle(12, "SYNC"), none(), none()}},
     {66, 66, 46}},
    {"ENV", Side::Dark, 2, {
        {knob(29, "1 ATTACK"), knob(30, "1 DECAY"), knob(31, "1 SUSTAIN")},
        {knob(32, "1 RELEASE"), none(), none()}},
     {66, 66}, -1, env0, 64},
    {"ENV 2", Side::Dark, 2, {
        {knob(37, "RATE"), list(38, "SHAPE"), list(39, "SYNC")},
        {knob(40, "FADE"), none(), none()}},
     {80, 80}},
    {"ENV 3", Side::Dark, 3, {
        {knob(33, "ENV 2 ATTACK"), knob(34, "ENV 2 DECAY"), knob(35, "ENV 2 SUSTAIN")},
        {knob(36, "ENV 2 RELEASE"), knob(42, "VEL LEVEL"), choice(41, "AMP MODE", "Env 1", "Gate", "Hold")},
        {knob(16, "DRIVE"), none(), none()}},
     {48, 48, 48}, -1, env1, 64},
    {"MIX", Side::Dark, 2, {
        {list(1, "VCO 1 RANGE"), list(5, "VCO 2 RANGE"), knob(11, "DRIFT")},
        {knob(15, "NOISE"), knob(28, "OVERLOAD"), knob(26, "LFO TO SWEEP")}},
     {80, 80}},
    {"MIX 2", Side::Dark, 2, {
        {knob(27, "ENV 2 TO SWEEP"), knob(25, "LFO TO CUTOFF"), knob(23, "KEY TRACK")},
        {knob(24, "FILTER VEL"), knob(63, "PRESS CUTOFF"), knob(62, "WHEEL CUTOFF")}},
     {80, 80}},
    {"FX", Side::Dark, 3, {
        {knob(45, "CHORUS"), knob(46, "CHORUS RATE"), knob(47, "LOW")},
        {knob(48, "HIGH"), knob(49, "ECHO"), list(50, "ECHO TIME")},
        {knob(51, "ECHO REPEATS"), knob(52, "ECHO TONE"), knob(54, "REVERB SIZE")}},
     {66, 66, 66}},
    {"FX 2", Side::Dark, 2, {
        {knob(55, "REVERB DAMP"), knob(56, "REV PRE-DELAY"), knob(43, "SPREAD")},
        {knob(44, "UNISON DETUNE"), none(), none()}},
     {80, 80}},
    {"PLAY", Side::Dark, 2, {
        {list(57, "VOICES"), knob(58, "GLIDE"), knob(64, "TRANSPOSE")},
        {knob(60, "FINE TUNE"), list(59, "BEND"), knob(61, "WHEEL VIBRATO")}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 11, 65, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

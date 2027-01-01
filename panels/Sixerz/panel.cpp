// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Sixerz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(56, 64, 87), rgb(32, 39, 58), rgb(255, 255, 255), rgb(192, 194, 200), rgb(211, 126, 53), rgb(16, 16, 18)},
    {rgb(56, 64, 87), rgb(32, 39, 58), rgb(255, 255, 255), rgb(192, 194, 200), rgb(211, 126, 53), rgb(16, 16, 18)},
    {rgb(59, 29, 41), rgb(30, 15, 21), rgb(16, 8, 12), rgb(212, 205, 208), rgb(188, 178, 182), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(211, 126, 53)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 18, 19, 20, 21, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(8, "CUTOFF"), knob(47, "REVERB MIX"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"SIXERZ", Side::Dark, 3, {
        {choice(3, "OCTAVE", "16'", "8'", "4'"), choice(4, "WAVEFORM", "SAW", "PW", "PWM"), knob(5, "PW / PWM")},
        {choice(7, "SUB OSC", "OFF", "1 OCT", "2 OCT"), knob(9, "RESONANCE"), knob(10, "EG INT")},
        {knob(11, "KBD TRACK"), none(), none()}},
     {66, 66, 66}},
    {"SIXERZ 2", Side::Dark, 2, {
        {knob(18, "ATTACK"), knob(19, "DECAY"), knob(20, "SUSTAIN")},
        {knob(21, "RELEASE"), list(22, "EFFECT"), knob(23, "SPEED/INT")}},
     {66, 66}, -1, env0, 64},
    {"SIXERZ 3", Side::Dark, 2, {
        {toggle(24, "ARPEGGIO"), list(32, "KEY ASSIGN"), list(50, "BANK")},
        {list(51, "NUMBER"), none(), none()}},
     {80, 80}},
    {"VOICE", Side::Dark, 3, {
        {knob(14, "MG FREQ"), knob(15, "MG DELAY"), knob(16, "MG LEVEL")},
        {choice(17, "MG MOD", "VCO", "VCF", "VCA"), knob(6, "PWM SPEED"), choice(12, "VCA MODE", "EG", "GATE")},
        {list(13, "ATTENUATOR"), none(), none()}},
     {66, 66, 66}},
    {"MOTION", Side::Dark, 2, {
        {knob(25, "SPEED"), list(26, "RANGE"), choice(27, "MODE", "UP", "DOWN", "UP/DOWN")},
        {list(29, "SYNC"), toggle(28, "LATCH"), knob(30, "GATE")}},
     {80, 80}},
    {"MOTION 2", Side::Dark, 2, {
        {toggle(31, "HOLD"), knob(33, "CHORD 2"), knob(34, "CHORD 3")},
        {knob(35, "CHORD 4"), knob(36, "CHORD 5"), knob(37, "CHORD 6")}},
     {80, 80}},
    {"FX", Side::Dark, 3, {
        {knob(43, "FX WIDTH"), knob(42, "DRIVE"), knob(44, "DELAY MIX")},
        {list(45, "DELAY TIME"), knob(46, "FEEDBACK"), knob(48, "REVERB SIZE")},
        {knob(49, "REVERB TONE"), none(), none()}},
     {66, 66, 66}},
    {"PLAY", Side::Dark, 2, {
        {knob(1, "TUNE"), list(2, "BEND RANGE"), knob(38, "VELOCITY")},
        {knob(41, "VINTAGE"), knob(39, "UNI DETUNE"), knob(40, "VOICE SPREAD")}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 9, 52, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

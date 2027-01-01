// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Sawz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(50, 58, 73), rgb(27, 34, 46), rgb(255, 255, 255), rgb(190, 192, 196), rgb(157, 117, 104), rgb(16, 16, 18)},
    {rgb(50, 58, 73), rgb(27, 34, 46), rgb(255, 255, 255), rgb(190, 192, 196), rgb(157, 117, 104), rgb(16, 16, 18)},
    {rgb(57, 27, 37), rgb(29, 14, 19), rgb(16, 8, 10), rgb(211, 205, 207), rgb(188, 177, 181), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 36, 37, 38, 39, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(26, "CUTOFF"), knob(27, "RESONANCE"), knob(35, "LEVEL")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"SAWZ", Side::Dark, 2, {
        {list(1, "OSC1 WAVE"), knob(2, "CONTROL 1"), knob(3, "CONTROL 2")},
        {choice(64, "A MOTION", "OFF", "RECORD", "PLAY"), choice(67, "B MOTION", "OFF", "RECORD", "PLAY"), list(59, "RIBBON TO")}},
     {80, 80}},
    {"SAWZ 2", Side::Dark, 2, {
        {knob(7, "PULSE WIDTH"), knob(8, "PWM DEPTH"), knob(31, "F.ATTACK")},
        {knob(32, "F.DECAY"), knob(33, "F.SUSTAIN"), knob(34, "F.RELEASE")}},
     {80, 80}},
    {"SAWZ 3", Side::Dark, 2, {
        {knob(36, "ATTACK"), knob(37, "DECAY"), knob(38, "SUSTAIN")},
        {knob(39, "RELEASE"), knob(18, "LFO1 RATE"), knob(19, "LFO1 FADE")}},
     {66, 66}, -1, env0, 64},
    {"SAWZ 4", Side::Dark, 3, {
        {knob(10, "BALANCE"), knob(11, "X-MOD"), knob(20, "LFO1 DEPTH")},
        {knob(14, "PITCH ENV"), list(4, "OSC2 WAVE"), knob(5, "OSC2 RANGE")},
        {knob(6, "OSC2 FINE"), choice(24, "FILTER TYPE", "LPF", "BPF", "HPF"), choice(25, "SLOPE", "-12dB", "-24dB")}},
     {66, 66, 66}},
    {"SAWZ 5", Side::Dark, 3, {
        {knob(28, "ENV DEPTH"), knob(30, "KEY FOLLOW"), knob(45, "CHORUS")},
        {knob(49, "DELAY"), knob(54, "PORTAMENTO"), knob(0, "VOLUME")},
        {toggle(9, "SYNC"), none(), none()}},
     {66, 66, 46}},
    {"OSC", Side::Dark, 2, {
        {toggle(12, "RING"), list(13, "ENV DEST"), knob(15, "P.ATTACK")},
        {knob(16, "P.DECAY"), none(), none()}},
     {80, 80}},
    {"FILTER", Side::Dark, 1, {
        {knob(29, "LFO DEPTH"), none(), none()}},
     {90}},
    {"MOD", Side::Dark, 2, {
        {list(17, "LFO1 WAVE"), knob(21, "LFO2 RATE"), knob(22, "LFO2 DEPTH")},
        {list(23, "LFO2 DEST"), knob(55, "BEND RANGE"), list(51, "KEY MODE")}},
     {80, 80}},
    {"MOD 2", Side::Dark, 2, {
        {toggle(52, "UNISON"), knob(53, "UNI DETUNE"), list(56, "VELO ASSIGN")},
        {knob(57, "VELO DEPTH"), choice(40, "PAN MODE", "OFF", "AUTO", "MANUAL"), knob(41, "PAN")}},
     {80, 80}},
    {"MOTION", Side::Dark, 3, {
        {knob(58, "RIBBON"), knob(60, "RIBBON DEPTH"), list(61, "RIBBON STEPS")},
        {list(63, "A TARGET"), list(65, "A LENGTH"), toggle(62, "RIBBON HOLD")},
        {list(66, "B TARGET"), list(68, "B LENGTH"), none()}},
     {66, 66, 66}},
    {"ARP", Side::Dark, 3, {
        {toggle(69, "ARPEGGIO"), list(70, "ARP MODE"), list(71, "ARP RANGE")},
        {toggle(72, "ARP HOLD"), list(73, "PHRASE"), list(74, "ARP STEP")},
        {knob(75, "ARP GATE"), knob(76, "SWING"), none()}},
     {66, 66, 66}},
    {"FX", Side::Dark, 3, {
        {list(44, "CHORUS TYPE"), knob(42, "BASS"), knob(43, "TREBLE")},
        {list(46, "DELAY TYPE"), knob(47, "DELAY TIME"), knob(48, "FEEDBACK")},
        {list(50, "DELAY SYNC"), none(), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 13, 77, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

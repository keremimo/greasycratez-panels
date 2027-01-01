// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Summerz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(42, 41, 41), rgb(20, 20, 20), rgb(255, 255, 255), rgb(188, 188, 188), rgb(223, 146, 45), rgb(16, 16, 18)},
    {rgb(42, 41, 41), rgb(20, 20, 20), rgb(255, 255, 255), rgb(188, 188, 188), rgb(223, 146, 45), rgb(16, 16, 18)},
    {rgb(54, 21, 25), rgb(27, 11, 13), rgb(15, 6, 7), rgb(211, 204, 204), rgb(187, 175, 177), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(223, 146, 45)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 18, 19, 20, 21, at); }
void env1(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 50, 51, 52, 53, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(10, "CUTOFF"), knob(65, "REVERB MIX"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"SUMMERZ", Side::Dark, 3, {
        {list(1, "MACHINE"), knob(24, "LFO RATE"), knob(25, "LFO DELAY")},
        {knob(9, "DCO LFO"), knob(7, "PWM"), knob(5, "SUB")},
        {knob(6, "NOISE"), knob(28, "HIGH PASS"), knob(11, "RESONANCE")}},
     {66, 66, 66}},
    {"SUMMERZ 2", Side::Dark, 2, {
        {knob(12, "ENV AMT"), knob(14, "VCF LFO"), knob(15, "KEY FOLLOW")},
        {list(17, "AMP LEVEL"), none(), none()}},
     {80, 80}},
    {"SUMMERZ 3", Side::Dark, 3, {
        {knob(18, "ATTACK"), knob(19, "DECAY"), knob(20, "SUSTAIN")},
        {knob(21, "RELEASE"), list(22, "CHORUS"), list(3, "PULSE")},
        {list(4, "SAW"), none(), none()}},
     {48, 48, 48}, -1, env0, 64},
    {"VOICE", Side::Dark, 2, {
        {choice(26, "LFO START", "AUTO", "HAND"), toggle(27, "LFO KEY"), list(2, "RANGE")},
        {choice(8, "PWM BY", "LFO", "HAND", "ENV"), knob(41, "TUNE"), choice(13, "ENV DIR", "NORMAL", "INVERT")}},
     {80, 80}},
    {"VOICE 2", Side::Dark, 2, {
        {knob(40, "BEND VCF"), choice(16, "AMP BY", "ENV", "GATE"), list(39, "BEND RANGE")},
        {knob(23, "HISS"), none(), none()}},
     {80, 80}},
    {"SHAPES", Side::Dark, 2, {
        {list(42, "SUB SHAPE"), knob(43, "LEVEL 1"), knob(44, "TIME 2")},
        {knob(45, "LEVEL 2"), knob(46, "ENV PITCH"), knob(48, "VELOCITY")}},
     {80, 80}},
    {"SHAPES 2", Side::Dark, 2, {
        {knob(49, "PRESSURE"), knob(29, "GLIDE"), knob(47, "CHORUS RATE")},
        {toggle(31, "CHORD MEM"), knob(69, "PWM RATE"), knob(70, "ENV FOLLOW")}},
     {80, 80}},
    {"LAYERS", Side::Dark, 3, {
        {list(55, "LAYER 1"), knob(57, "LEVEL 1 VOL"), choice(61, "FILTER TYPE", "LOW", "BAND", "HIGH")},
        {knob(68, "VOICE SPREAD"), list(56, "LAYER 2"), knob(58, "LEVEL 2 VOL")},
        {knob(59, "L2 COARSE"), knob(60, "L2 FINE"), none()}},
     {66, 66, 66}},
    {"LAYERS 2", Side::Dark, 2, {
        {knob(50, "F ATTACK"), knob(51, "F DECAY"), knob(52, "F SUSTAIN")},
        {knob(53, "F RELEASE"), knob(54, "SAW STACK"), none()}},
     {66, 66}, -1, env1, 64},
    {"MOTION", Side::Dark, 3, {
        {toggle(32, "ARPEGGIO"), choice(33, "ARP MODE", "UP", "DOWN", "UP/DOWN"), list(34, "ARP RANGE")},
        {toggle(38, "HOLD"), list(36, "ARP SYNC"), knob(35, "ARP RATE")},
        {knob(37, "ARP GATE"), list(30, "KEY MODE"), none()}},
     {66, 66, 66}},
    {"FX", Side::Dark, 2, {
        {knob(62, "DELAY MIX"), list(63, "DELAY TIME"), knob(64, "FEEDBACK")},
        {knob(66, "REVERB SIZE"), knob(67, "REVERB TONE"), none()}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 12, 71, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

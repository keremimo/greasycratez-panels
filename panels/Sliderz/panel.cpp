// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Sliderz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(84, 91, 102), rgb(55, 62, 70), rgb(255, 255, 255), rgb(214, 216, 218), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(84, 91, 102), rgb(55, 62, 70), rgb(255, 255, 255), rgb(214, 216, 218), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(69, 39, 46), rgb(35, 20, 24), rgb(19, 11, 13), rgb(214, 207, 209), rgb(192, 182, 184), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 72, 73, 74, 75, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(59, "CUTOFF"), knob(60, "RESONANCE"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"SLIDERZ", Side::Dark, 3, {
        {knob(11, "VCO1 COARSE"), knob(15, "VCO2 COARSE"), knob(20, "VCO3 COARSE")},
        {knob(9, "DRIFT"), toggle(19, "SYNC"), choice(2, "VOICES", "Mono", "Poly 4")},
        {choice(14, "VCO1 WAVE", "Saw", "Pulse"), choice(18, "VCO2 WAVE", "Saw", "Pulse"), knob(53, "MIX VCO1")}},
     {66, 66, 66}},
    {"SLIDERZ 2", Side::Dark, 3, {
        {knob(54, "MIX VCO2"), knob(55, "MIX VCO3"), knob(56, "MIX NOISE")},
        {choice(4, "TRIGGER", "Multi", "Single"), choice(43, "NOISE OR RING", "Noise", "Ring"), knob(5, "GLIDE")},
        {choice(65, "BIG FILTER", "Early", "Late"), list(7, "OCTAVE"), list(66, "SMALL FILTER")}},
     {66, 66, 66}},
    {"SLIDERZ 3", Side::Dark, 3, {
        {knob(72, "ATTACK"), knob(73, "DECAY"), knob(74, "SUSTAIN")},
        {knob(75, "RELEASE"), choice(78, "ADSR GATE", "Keys", "Repeat"), choice(80, "ENV TIME", "x1", "x2", "x3")},
        {choice(47, "VCA ENVELOPE", "AR", "ADSR"), choice(1, "MACHINE", "Big", "Small"), none()}},
     {48, 48, 48}, -1, env0, 64},
    {"OSC", Side::Dark, 3, {
        {knob(12, "VCO1 FINE"), knob(28, "VCO1 FM A"), knob(29, "VCO1 FM B")},
        {choice(13, "VCO1 RANGE", "Audio", "Low"), list(37, "VCO1 FM A SOURCE"), choice(38, "VCO1 FM B SOURCE", "S&H", "ADSR")},
        {knob(16, "VCO2 FINE"), knob(31, "VCO2 FM A"), knob(32, "VCO2 FM B")}},
     {66, 66, 66}},
    {"OSC 2", Side::Dark, 3, {
        {choice(17, "VCO2 RANGE", "Audio", "Low"), choice(39, "VCO2 FM A SOURCE", "LFO", "S&H Mix"), choice(40, "VCO2 FM B SOURCE", "S&H", "ADSR")},
        {knob(23, "VCO1 WIDTH"), knob(24, "VCO1 PWM"), knob(25, "VCO2 WIDTH")},
        {knob(26, "VCO2 PWM"), choice(41, "VCO1 PWM SOURCE", "LFO", "ADSR"), choice(42, "VCO2 PWM SOURCE", "LFO", "ADSR")}},
     {66, 66, 66}},
    {"OSC 3", Side::Dark, 2, {
        {knob(21, "FINE"), knob(27, "WIDTH"), knob(34, "FM A")},
        {choice(22, "RANGE", "Audio", "Low"), none(), none()}},
     {80, 80}},
    {"FILTER", Side::Dark, 3, {
        {knob(64, "HIGH PASS"), knob(67, "DRIVE"), knob(61, "KEY TRACK")},
        {knob(62, "ENV AMOUNT"), knob(63, "MOD AMOUNT"), knob(10, "VELOCITY")},
        {choice(44, "VCF SOURCE A", "Keyboard", "S&H Mix"), choice(45, "VCF SOURCE B", "S&H", "LFO"), choice(46, "VCF SOURCE C", "ADSR", "AR")}},
     {66, 66, 66}},
    {"FILTER 2", Side::Dark, 3, {
        {knob(52, "MIX RING"), knob(57, "RING A LEVEL"), knob(58, "RING B LEVEL")},
        {knob(68, "VCA GAIN"), knob(69, "VCA AR"), knob(70, "VCA ADSR")},
        {knob(71, "VCA RING"), none(), none()}},
     {66, 66, 66}},
    {"MOD", Side::Dark, 3, {
        {knob(76, "AR ATTACK"), knob(77, "AR RELEASE"), knob(81, "LFO RATE")},
        {knob(86, "LAG"), choice(79, "AR GATE", "Keys", "Repeat"), list(82, "LFO SYNC")},
        {knob(83, "S&H LEVEL A"), knob(84, "S&H LEVEL B"), knob(85, "S&H OUTPUT")}},
     {66, 66, 66}},
    {"MOD 2", Side::Dark, 3, {
        {knob(51, "NOISE COLOUR"), choice(50, "S&H TRIGGER", "LFO", "Keys"), choice(48, "S&H MIX A", "VCO1 Saw", "VCO1 Sqr")},
        {choice(49, "S&H MIX B", "Noise", "VCO2 Sqr"), knob(30, "VCO1 FM C"), knob(33, "VCO2 FM C")},
        {knob(35, "VCO3 FM B"), knob(36, "VCO3 FM C"), none()}},
     {66, 66, 66}},
    {"PATCH", Side::Dark, 3, {
        {list(116, "PATCH FROM"), list(117, "PATCH TAP"), list(101, "CORD VCO1 FM")},
        {list(102, "CORD VCO2 FM"), list(103, "CORD VCO2 PWM"), list(104, "CORD VCO3 FM")},
        {list(105, "CORD RING A"), list(106, "CORD RING B"), list(107, "CORD VCF IN 1")}},
     {66, 66, 66}},
    {"PATCH 2", Side::Dark, 3, {
        {list(108, "VCF IN 5"), list(109, "VCF CV 2"), list(110, "VCF CV 3")},
        {list(111, "VCA IN"), list(112, "VCA CV"), list(113, "S&H IN")},
        {list(114, "LAG IN"), list(115, "E SWITCH"), none()}},
     {66, 66, 66}},
    {"FX", Side::Dark, 3, {
        {knob(94, "ECHO"), knob(95, "ECHO TIME"), knob(96, "ECHO REPEATS")},
        {knob(97, "ECHO TONE"), knob(98, "CHORUS"), knob(99, "CHORUS RATE")},
        {knob(91, "PAN"), knob(100, "WIDTH"), knob(92, "SPRING LEFT")}},
     {66, 66, 66}},
    {"FX 2", Side::Dark, 3, {
        {knob(93, "SPRING RIGHT"), knob(89, "MIXER VCF"), knob(90, "MIXER VCA")},
        {list(6, "BEND RANGE"), knob(8, "TUNE"), knob(87, "INVERTER OFFSET")},
        {knob(88, "INVERTER KEYS"), choice(3, "PRIORITY", "Low", "High", "Last"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 15, 118, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

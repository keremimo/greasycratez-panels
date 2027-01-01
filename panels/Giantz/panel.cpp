// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Giantz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(41, 41, 41), rgb(20, 20, 20), rgb(255, 255, 255), rgb(188, 188, 188), rgb(214, 164, 55), rgb(16, 16, 18)},
    {rgb(41, 41, 41), rgb(20, 20, 20), rgb(255, 255, 255), rgb(188, 188, 188), rgb(214, 164, 55), rgb(16, 16, 18)},
    {rgb(54, 21, 25), rgb(27, 11, 13), rgb(15, 6, 7), rgb(211, 204, 204), rgb(187, 175, 177), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(214, 164, 55)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(19, "CUTOFF"), knob(66, "REVERB MIX"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"GIANTZ", Side::Dark, 3, {
        {list(40, "KEY MODE"), knob(1, "LFO RATE"), knob(2, "LFO DELAY")},
        {knob(9, "CROSS MOD"), knob(17, "SOURCE MIX"), knob(18, "HIGH PASS")},
        {knob(20, "RESONANCE"), knob(22, "ENV AMT"), knob(24, "VCF LFO")}},
     {66, 66, 66}},
    {"GIANTZ 2", Side::Dark, 2, {
        {knob(25, "KEY FOLLOW"), knob(28, "ATTACK 1"), knob(29, "DECAY 1")},
        {knob(30, "SUSTAIN 1"), knob(31, "RELEASE 1"), knob(34, "ATTACK 2")}},
     {80, 80}},
    {"GIANTZ 3", Side::Dark, 3, {
        {knob(35, "DECAY 2"), knob(36, "SUSTAIN 2"), knob(37, "RELEASE 2")},
        {list(11, "VCO1 WAVE"), list(16, "VCO2 WAVE"), knob(13, "VCO2 RANGE")},
        {knob(7, "PULSE WIDTH"), toggle(46, "ARPEGGIO"), list(47, "ARP MODE")}},
     {66, 66, 66}},
    {"GIANTZ 4", Side::Dark, 2, {
        {list(39, "ASSIGN"), choice(21, "SLOPE", "12 dB", "24 dB"), toggle(12, "SYNC")},
        {toggle(52, "HOLD"), none(), none()}},
     {80, 60}},
    {"VCO", Side::Dark, 3, {
        {knob(4, "LFO MOD"), knob(5, "PITCH ENV"), list(6, "MOD DEST")},
        {list(8, "PW BY"), list(10, "VCO1 RANGE"), knob(15, "VCO2 FINE")},
        {list(3, "LFO WAVE"), toggle(14, "LOW FREQ"), none()}},
     {66, 66, 66}},
    {"FILTER", Side::Dark, 1, {
        {choice(23, "VCF ENV", "ENV 1", "ENV 2"), none(), none()}},
     {90}},
    {"AMP", Side::Dark, 3, {
        {knob(26, "VCA LEVEL"), list(27, "TREMOLO"), knob(59, "VELOCITY")},
        {knob(61, "VOICE SPREAD"), toggle(32, "ENV 1 FOLLOW"), choice(33, "ENV 1 DIR", "NORMAL", "INVERT")},
        {toggle(38, "ENV 2 FOLLOW"), knob(58, "DRIFT"), none()}},
     {66, 66, 66}},
    {"MODES", Side::Dark, 2, {
        {knob(45, "GLIDE"), knob(60, "UNI DETUNE"), knob(41, "SPLIT KEY")},
        {list(42, "LOWER PATCH"), knob(43, "LOWER LEVEL"), list(53, "BEND RANGE")}},
     {80, 80}},
    {"MODES 2", Side::Dark, 2, {
        {knob(54, "BEND VCF"), knob(55, "WHEEL VIB"), knob(56, "WHEEL VCF")},
        {list(44, "LOWER OCT"), knob(57, "TUNE"), none()}},
     {80, 80}},
    {"ARP", Side::Dark, 2, {
        {list(48, "RANGE"), list(49, "SYNC"), knob(50, "RATE")},
        {knob(51, "GATE"), none(), none()}},
     {80, 80}},
    {"FX", Side::Dark, 2, {
        {choice(62, "CHORUS", "OFF", "I", "II"), knob(63, "DELAY MIX"), list(64, "DELAY TIME")},
        {knob(65, "FEEDBACK"), knob(67, "REVERB SIZE"), knob(68, "REVERB TONE")}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 12, 69, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

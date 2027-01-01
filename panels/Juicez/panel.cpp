// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Juicez, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(59, 59, 59), rgb(34, 34, 34), rgb(255, 255, 255), rgb(192, 192, 192), rgb(200, 98, 86), rgb(16, 16, 18)},
    {rgb(59, 59, 59), rgb(34, 34, 34), rgb(255, 255, 255), rgb(192, 192, 192), rgb(200, 98, 86), rgb(16, 16, 18)},
    {rgb(60, 27, 32), rgb(30, 14, 16), rgb(16, 8, 9), rgb(212, 205, 206), rgb(189, 177, 179), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(200, 98, 86)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 22, 23, 24, 25, at); }
void env1(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 55, 56, 57, 58, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(14, "CUTOFF"), knob(15, "RESONANCE"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"FILTER", Side::Dark, 2, {
        {list(13, "HPF"), knob(19, "PITCH FOLLOW"), knob(16, "VCF ENV")},
        {choice(17, "VCF ENV POL", "+", "-"), knob(18, "VCF LFO"), knob(38, "VELOCITY")}},
     {80, 80}},
    {"FILTER 2", Side::Dark, 3, {
        {knob(22, "ATTACK"), knob(23, "DECAY"), knob(24, "SUSTAIN")},
        {knob(25, "RELEASE"), knob(21, "VCA LEVEL"), choice(20, "VCA MODE", "Env", "Gate")},
        {toggle(29, "CHORUS"), none(), none()}},
     {48, 48, 46}, -1, env0, 64},
    {"DCO", Side::Dark, 3, {
        {knob(12, "SOURCE MIX"), choice(1, "DCO1 RANGE", "16'", "8'", "4'"), list(2, "DCO1 WAVE")},
        {choice(5, "CROSS MOD", "Off", "Sync", "Metal"), knob(6, "DCO2 TUNE"), knob(7, "DCO2 FINE")},
        {choice(3, "DCO2 RANGE", "16'", "8'", "4'"), list(4, "DCO2 WAVE"), knob(8, "DCO LFO")}},
     {66, 66, 66}},
    {"DCO 2", Side::Dark, 3, {
        {knob(9, "DCO ENV"), choice(10, "DCO ENV POL", "+", "-"), choice(11, "DCO MOD TO", "Both", "DCO2")},
        {knob(28, "LFO RATE"), knob(27, "LFO DELAY"), list(26, "LFO WAVE")},
        {knob(31, "MOD WHEEL"), none(), none()}},
     {66, 66, 66}},
    {"PLAY", Side::Dark, 3, {
        {list(34, "VOICE MODE"), knob(35, "GLIDE"), knob(36, "UNI DETUNE")},
        {knob(37, "DRIFT"), knob(33, "TRANSPOSE"), choice(30, "BEND RANGE", "Narrow", "Mid", "Wide")},
        {toggle(32, "HOLD"), list(39, "ARP"), list(40, "ARP RATE")}},
     {66, 66, 66}},
    {"PLAY 2", Side::Dark, 2, {
        {list(41, "ARP OCTAVES"), knob(42, "ARP GATE"), knob(86, "BRILLIANCE")},
        {knob(87, "CIRCUIT MOD"), knob(88, "CONDITION"), none()}},
     {80, 80}},
    {"MOD", Side::Dark, 3, {
        {toggle(47, "DCO1 LFO"), toggle(48, "DCO1 ENV"), knob(51, "DCO1 PW")},
        {knob(53, "PWM DEPTH"), toggle(49, "DCO2 LFO"), toggle(50, "DCO2 ENV")},
        {knob(52, "DCO2 PW"), choice(54, "PWM SOURCE", "LFO", "ENV-1", "ENV-2"), none()}},
     {66, 66, 66}},
    {"MOD 2", Side::Dark, 2, {
        {knob(55, "ATTACK"), knob(56, "DECAY"), knob(57, "SUSTAIN")},
        {knob(58, "RELEASE"), none(), none()}},
     {66, 66}, -1, env1, 64},
    {"MOD 3", Side::Dark, 2, {
        {choice(59, "VCA ENV", "ENV-1", "ENV-2"), choice(60, "LFO SYNC", "Free", "Key"), choice(61, "VEL DEST", "Both", "VCF", "VCA")},
        {list(62, "KEY ASSIGN"), none(), none()}},
     {80, 80}},
    {"SEQ", Side::Dark, 3, {
        {choice(43, "SEQUENCER", "Off", "Write", "Play"), list(44, "SEQ RATE"), knob(85, "SEQ GATE")},
        {knob(75, "SEQ STEP"), toggle(76, "SEQ EDIT"), toggle(81, "STEP REST")},
        {toggle(82, "STEP TIE"), toggle(77, "STEP UP"), toggle(78, "STEP DOWN")}},
     {66, 66, 46}},
    {"SEQ 2", Side::Dark, 2, {
        {toggle(79, "STEP OCT UP"), toggle(80, "STEP OCT DOWN"), toggle(83, "STEP INSERT")},
        {toggle(84, "STEP DELETE"), toggle(45, "SEQ REST"), toggle(46, "SEQ TIE")}},
     {60, 60}},
    {"PATCH", Side::Dark, 2, {
        {knob(72, "PATCH"), toggle(73, "PATCH PREV"), toggle(74, "PATCH NEXT")},
        {list(70, "GEN TYPE"), toggle(71, "GENERATE"), toggle(69, "CHORD")}},
     {80, 80}},
    {"PATCH 2", Side::Dark, 2, {
        {list(63, "ASSIGN1 SRC"), list(64, "ASSIGN1 DST"), knob(65, "ASSIGN1 AMT")},
        {list(66, "ASSIGN2 SRC"), list(67, "ASSIGN2 DST"), knob(68, "ASSIGN2 AMT")}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 14, 89, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

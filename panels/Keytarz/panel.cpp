// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Keytarz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(36, 38, 45), rgb(15, 17, 23), rgb(255, 255, 255), rgb(186, 187, 189), rgb(44, 165, 169), rgb(16, 16, 18)},
    {rgb(36, 38, 45), rgb(15, 17, 23), rgb(255, 255, 255), rgb(186, 187, 189), rgb(44, 165, 169), rgb(16, 16, 18)},
    {rgb(52, 20, 26), rgb(26, 10, 13), rgb(14, 6, 7), rgb(210, 203, 205), rgb(186, 175, 177), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(44, 165, 169)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
constexpr Steps steps0 {72, 8};
void env1(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 26, 27, 30, 31, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(19, "VCF CUTOFF"), knob(81, "SEQ SPEED"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"KEYTARZ", Side::Dark, 2, {
        {list(83, "PARAMETER NO"), list(48, "BEND"), toggle(67, "SEQ STEP")},
        {toggle(66, "SEQ START"), choice(64, "KEY MODE", "Poly", "Chord"), toggle(65, "HOLD")}},
     {80, 80}},
    {"KEYTARZ 2", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps0},
    {"KEYTARZ 3", Side::Dark, 2, {
        {toggle(80, "PROG PARA"), toggle(70, "VALUE DOWN"), toggle(71, "VALUE UP")},
        {toggle(68, "SEQ WRITE"), toggle(25, "CHORUS"), list(20, "VCF RESONANCE")}},
     {60, 80}},
    {"KEYTARZ 4", Side::Dark, 2, {
        {list(23, "VCF EG INT"), list(18, "NOISE LEVEL"), knob(7, "DCO1 LEVEL")},
        {knob(15, "DCO2 LEVEL"), list(16, "DCO2 INTERVAL"), list(17, "DCO2 DETUNE")}},
     {80, 80}},
    {"KEYTARZ 5", Side::Dark, 2, {
        {knob(26, "ATTACK"), knob(27, "DECAY"), knob(30, "SUSTAIN")},
        {knob(31, "RELEASE"), none(), none()}},
     {66, 66}, -1, env1, 64},
    {"KEYTARZ 6", Side::Dark, 3, {
        {choice(1, "DCO1 OCTAVE", "Low", "Mid", "High"), choice(2, "DCO1 WAVE", "Sqr", "Saw"), toggle(3, "DCO1 16'")},
        {toggle(4, "DCO1 8'"), toggle(5, "DCO1 4'"), toggle(6, "DCO1 2'")},
        {choice(8, "DCO MODE", "Whl", "Dbl"), choice(9, "DCO2 OCTAVE", "Low", "Mid", "High"), choice(10, "DCO2 WAVE", "Sqr", "Saw")}},
     {66, 46, 66}},
    {"KEYTARZ 7", Side::Dark, 3, {
        {toggle(11, "DCO2 16'"), toggle(12, "DCO2 8'"), toggle(13, "DCO2 4'")},
        {toggle(14, "DCO2 2'"), choice(21, "VCF KBD TRACK", "Off", "Half", "Full"), choice(22, "VCF POLARITY", "Nor", "Inv")},
        {choice(24, "VCF TRIGGER", "Sgl", "Mlt"), knob(28, "DEG1 BREAK PT"), knob(29, "DEG1 SLOPE")}},
     {46, 66, 66}},
    {"KEYTARZ 8", Side::Dark, 3, {
        {knob(32, "DEG2 ATTACK"), knob(33, "DEG2 DECAY"), knob(34, "DEG2 BREAK PT")},
        {knob(35, "DEG2 SLOPE"), knob(36, "DEG2 SUSTAIN"), knob(37, "DEG2 RELEASE")},
        {knob(38, "DEG3 ATTACK"), knob(39, "DEG3 DECAY"), knob(40, "DEG3 BREAK PT")}},
     {66, 66, 66}},
    {"KEYTARZ 9", Side::Dark, 3, {
        {knob(41, "DEG3 SLOPE"), knob(42, "DEG3 SUSTAIN"), knob(43, "DEG3 RELEASE")},
        {list(44, "MG FREQUENCY"), list(45, "MG DELAY"), list(46, "MG DCO")},
        {list(47, "MG VCF"), none(), none()}},
     {66, 66, 66}},
    {"SEQ", Side::Dark, 1, {
        {toggle(69, "SEQ CLEAR"), choice(82, "SEQ CLOCK", "Speed", "MPC"), knob(49, "TUNE")}},
     {90}},
    {"FX", Side::Dark, 3, {
        {knob(50, "DELAY MIX"), knob(51, "DELAY TIME"), knob(52, "DELAY FEEDBK")},
        {knob(53, "DELAY TONE"), knob(54, "MOD CUTOFF"), list(55, "MOD RESO")},
        {knob(56, "DCO>VCF FM"), toggle(57, "SMOOTH"), knob(58, "DRIFT")}},
     {66, 66, 66}},
    {"FX 2", Side::Dark, 2, {
        {knob(59, "VEL>FILTER"), knob(60, "VEL>LEVEL"), knob(61, "SPREAD")},
        {knob(62, "DRIVE"), knob(63, "CHORUS HISS"), none()}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 13, 84, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

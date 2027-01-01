// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Brazz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(34, 33, 31), rgb(13, 12, 11), rgb(255, 255, 255), rgb(186, 185, 185), rgb(178, 118, 59), rgb(16, 16, 18)},
    {rgb(34, 33, 31), rgb(13, 12, 11), rgb(255, 255, 255), rgb(186, 185, 185), rgb(178, 118, 59), rgb(16, 16, 18)},
    {rgb(51, 18, 21), rgb(26, 9, 11), rgb(14, 5, 6), rgb(210, 203, 204), rgb(186, 174, 175), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(178, 118, 59)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(18, "CUTOFF"), knob(65, "REVERB"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"BRAZZ", Side::Dark, 3, {
        {list(9, "BORE"), list(11, "MUTE"), toggle(80, "FORGE")},
        {knob(81, "FORGE AMT"), list(1, "ENGINE"), knob(5, "BREATH")},
        {knob(6, "SHOCKWAVE"), knob(7, "FOLD"), knob(21, "FORMANT")}},
     {66, 66, 66}},
    {"BRAZZ 2", Side::Dark, 2, {
        {knob(12, "SPLIT"), knob(33, "ATTACK"), knob(36, "RELEASE")},
        {toggle(83, "MPE ON"), none(), none()}},
     {80, 60}},
    {"MPE", Side::Dark, 2, {
        {toggle(82, "PARAMETER LOCK"), list(84, "ZONE"), list(85, "CHANNELS")},
        {knob(86, "BEND RANGE"), toggle(87, "PERF PARAM LOCK"), toggle(88, "PRESS ON")}},
     {80, 80}},
    {"MPE 2", Side::Dark, 2, {
        {list(89, "PRESS DEST"), knob(90, "PRESS DEPTH"), toggle(91, "SLIDE ON")},
        {list(92, "SLIDE DEST"), knob(93, "SLIDE DEPTH"), none()}},
     {80, 80}},
    {"HORN", Side::Dark, 3, {
        {knob(2, "DETUNE"), knob(3, "LIP TENSION"), knob(4, "AIR NOISE")},
        {knob(8, "SYMMETRY"), knob(10, "BELL FLARE"), knob(13, "GONG MIX")},
        {knob(14, "GONG DECAY"), knob(15, "GROWL"), knob(16, "FLUTTER")}},
     {66, 66, 66}},
    {"FILTER", Side::Dark, 3, {
        {list(17, "FILTER MIX"), knob(19, "SNARL RESO"), knob(20, "DIODE DRIVE")},
        {knob(22, "VOWEL"), knob(23, "FORMANT Q"), knob(24, "THROAT SHIFT")},
        {knob(25, "ENV ATTACK"), knob(26, "ENV DECAY"), knob(27, "ENV SUSTAIN")}},
     {66, 66, 66}},
    {"FILTER 2", Side::Dark, 2, {
        {knob(28, "ENV DEPTH"), knob(29, "SCOOP PITCH"), knob(30, "SCOOP TIME")},
        {knob(31, "KEY TRACK"), knob(32, "VEL BLOOM"), none()}},
     {80, 80}},
    {"MOD", Side::Dark, 3, {
        {knob(34, "DECAY"), knob(35, "SUSTAIN"), knob(37, "VIB RATE")},
        {knob(38, "VIB DEPTH"), knob(39, "VIB DELAY"), knob(40, "VIB AIR")},
        {knob(41, "LFO RATE"), list(42, "LFO SHAPE"), list(43, "LFO SYNC")}},
     {66, 66, 66}},
    {"MOD 2", Side::Dark, 2, {
        {knob(44, "LFO DEPTH"), list(45, "LFO TARGET"), list(46, "ENV TARGET")},
        {knob(47, "WHEEL AMT"), knob(48, "AFTERTOUCH"), none()}},
     {80, 80}},
    {"PLAY", Side::Dark, 3, {
        {list(49, "VOICE MODE"), knob(50, "GLIDE"), knob(51, "SPREAD")},
        {knob(52, "DRIFT"), list(53, "OCTAVE"), knob(54, "FINE TUNE")},
        {list(55, "BEND RANGE"), knob(56, "VEL LEVEL"), none()}},
     {66, 66, 66}},
    {"FX", Side::Dark, 3, {
        {knob(57, "CHORUS"), knob(58, "CH RATE"), knob(59, "CH DEPTH")},
        {knob(60, "WIDTH"), knob(61, "DELAY MIX"), list(62, "DELAY TIME")},
        {knob(63, "DELAY FB"), knob(64, "DELAY TONE"), knob(66, "REV SIZE")}},
     {66, 66, 66}},
    {"FX 2", Side::Dark, 2, {
        {knob(67, "REV DAMP"), knob(68, "REV PRE"), knob(69, "LOW SHELF")},
        {knob(70, "HIGH SHELF"), knob(71, "WARMTH"), none()}},
     {80, 80}},
    {"BENT", Side::Board, 3, {
        {knob(72, "VALVE STICK"), knob(73, "SHOCK LEAK"), knob(74, "LIP STARVE")},
        {knob(75, "GONG RING"), knob(76, "DIODE BLEED"), knob(77, "CLOCK JITTER")},
        {list(78, "BORE MOD"), toggle(79, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 14, 94, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Velvetz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(65, 63, 65), rgb(40, 38, 40), rgb(255, 255, 255), rgb(194, 194, 194), rgb(193, 124, 116), rgb(16, 16, 18)},
    {rgb(65, 63, 65), rgb(40, 38, 40), rgb(255, 255, 255), rgb(194, 194, 194), rgb(193, 124, 116), rgb(16, 16, 18)},
    {rgb(62, 29, 34), rgb(32, 15, 17), rgb(18, 8, 9), rgb(213, 205, 206), rgb(189, 178, 180), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 53, 54, 55, 56, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(13, "BRIGHT"), knob(73, "REVERB"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"STAGE", Side::Dark, 2, {
        {knob(1, "REGISTER"), knob(2, "FEET"), knob(3, "CRESCENDO")},
        {knob(4, "RELEASE"), knob(5, "STRINGS"), knob(6, "CHOIR")}},
     {80, 80}},
    {"STAGE 2", Side::Dark, 2, {
        {knob(7, "SOLO"), knob(8, "BASS"), list(9, "ENSEMBLE")},
        {knob(10, "ENSEMBLE DEPTH"), knob(11, "ENSEMBLE SPEED"), knob(12, "ENSEMBLE TONE")}},
     {80, 80}},
    {"STRINGS", Side::Dark, 3, {
        {knob(14, "PLAYERS"), knob(15, "BOW NOISE"), knob(16, "DRIFT")},
        {knob(17, "ANIMATE"), knob(18, "ANIMATE RATE"), list(19, "ANIMATE SYNC")},
        {list(20, "ANIMATE SHAPE"), choice(21, "KEYING", "Each Key", "Together"), knob(22, "VELOCITY")}},
     {66, 66, 66}},
    {"STRINGS 2", Side::Dark, 2, {
        {knob(23, "SCOOP"), knob(24, "STAGGER"), knob(25, "CONTRABASS")},
        {knob(26, "BASS CELLO"), knob(27, "BASS SPLIT"), knob(28, "BASS RELEASE")}},
     {80, 80}},
    {"CHOIR", Side::Dark, 2, {
        {knob(29, "MEN / WOMEN"), knob(30, "VOWEL"), knob(31, "CHOIR FEET")},
        {knob(32, "BREATH"), knob(33, "CHOIR ATTACK"), knob(34, "CHOIR RELEASE")}},
     {80, 80}},
    {"CHOIR 2", Side::Dark, 2, {
        {knob(35, "CHOIR SIZE"), knob(36, "CHOIR FOCUS"), list(37, "WORDS")},
        {list(38, "WORDS STEP"), knob(39, "WORDS GLIDE"), knob(40, "WORDS AMOUNT")}},
     {80, 80}},
    {"VOICE", Side::Dark, 3, {
        {knob(41, "VOICE"), knob(42, "VOICE BODY"), knob(43, "VOICE S")},
        {knob(44, "MIC GAIN"), knob(45, "VOICE SHIFT"), knob(46, "VOICE SMOOTH")},
        {toggle(47, "VOICE HOLD"), knob(48, "MIC THRU"), none()}},
     {66, 66, 66}},
    {"SOLO", Side::Dark, 2, {
        {knob(49, "TONE"), list(50, "SOLO OCTAVE"), knob(51, "SOLO BRIGHT")},
        {knob(52, "SOLO CLICK"), none(), none()}},
     {80, 80}},
    {"SOLO 2", Side::Dark, 2, {
        {knob(53, "ATTACK"), knob(54, "DECAY"), knob(55, "SUSTAIN")},
        {knob(56, "RELEASE"), none(), none()}},
     {66, 66}, -1, env0, 64},
    {"SOLO 3", Side::Dark, 3, {
        {knob(57, "TREMOLO"), knob(58, "TREMOLO RATE"), knob(59, "TREMOLO PAN")},
        {knob(60, "SOLO VIBRATO"), choice(61, "SOLO ZONE", "Layer", "Low", "High"), knob(62, "SOLO SPLIT")},
        {list(63, "SOLO KEYS"), knob(64, "SOLO ENSEMBLE"), none()}},
     {66, 66, 66}},
    {"ROOM", Side::Dark, 3, {
        {knob(65, "PHASER"), knob(66, "PHASER RATE"), knob(67, "PHASER FDBK")},
        {knob(68, "PHASER COLOUR"), knob(69, "ECHO"), list(70, "ECHO TIME")},
        {knob(71, "ECHO REPEAT"), knob(72, "ECHO TONE"), knob(74, "REVERB SIZE")}},
     {66, 66, 66}},
    {"ROOM 2", Side::Dark, 2, {
        {knob(75, "REVERB DAMP"), knob(76, "REVERB MOD"), knob(77, "TAPE WOW")},
        {knob(78, "TAPE WORN"), knob(79, "TAPE HISS"), knob(80, "TAPE DRIVE")}},
     {80, 80}},
    {"PLAY", Side::Dark, 3, {
        {list(81, "CHORD"), list(82, "CHORD KEY"), list(83, "CHORD VOICING")},
        {knob(84, "CHORD STRUM"), knob(85, "VIBRATO"), knob(86, "VIBRATO RATE")},
        {knob(87, "VIBRATO DELAY"), knob(88, "WHEEL VIBRATO"), list(89, "OCTAVE")}},
     {66, 66, 66}},
    {"PLAY 2", Side::Dark, 2, {
        {knob(90, "FINE TUNE"), list(91, "BEND"), knob(92, "PRESS SWELL")},
        {knob(93, "LOW"), knob(94, "HIGH"), knob(95, "WIDTH")}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 15, 96, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

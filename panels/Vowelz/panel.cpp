// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Vowelz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(198, 179, 168), rgb(151, 135, 126), rgb(16, 16, 18), rgb(27, 26, 27), rgb(95, 62, 52), rgb(255, 255, 255)},
    {rgb(198, 179, 168), rgb(151, 135, 126), rgb(16, 16, 18), rgb(27, 26, 27), rgb(95, 62, 52), rgb(255, 255, 255)},
    {rgb(111, 70, 70), rgb(56, 36, 36), rgb(31, 20, 20), rgb(223, 214, 214), rgb(206, 192, 192), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(3, "MORPH"), knob(16, "SPACE"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"VOICE", Side::Dark, 3, {
        {knob(4, "VOWEL"), knob(6, "EFFORT"), list(1, "VOICE A")},
        {list(2, "VOICE B"), knob(5, "SIZE"), knob(7, "BREATH")},
        {knob(8, "VIBRATO"), list(9, "SINGERS"), knob(10, "CASCADE")}},
     {66, 66, 66}},
    {"VOICE 2", Side::Dark, 2, {
        {list(11, "HARMONY"), knob(12, "DETUNE"), knob(13, "FILTER")},
        {knob(14, "MOTION"), knob(15, "CHARACTER"), none()}},
     {80, 80}},
    {"SINGERS", Side::Dark, 3, {
        {knob(17, "PITCH A"), knob(18, "FINE A"), knob(19, "LEVEL A")},
        {list(20, "ONSET A"), knob(21, "SIZE A"), knob(22, "EFFORT A")},
        {knob(23, "BREATH A"), knob(24, "RING A"), knob(25, "PITCH B")}},
     {66, 66, 66}},
    {"SINGERS 2", Side::Dark, 3, {
        {knob(26, "FINE B"), knob(27, "LEVEL B"), list(28, "ONSET B")},
        {knob(29, "SIZE B"), knob(30, "EFFORT B"), knob(31, "BREATH B")},
        {knob(32, "RING B"), none(), none()}},
     {66, 66, 66}},
    {"GRAIN / FM", Side::Dark, 3, {
        {knob(33, "GRAIN SIZE"), knob(34, "GRAIN SCATTER"), knob(35, "GRAIN POSITION")},
        {toggle(36, "GRAIN FREEZE"), knob(37, "GRAIN DENSITY"), knob(38, "GRAIN PITCH")},
        {knob(39, "GRAIN REVERSE"), knob(40, "GRAIN SPREAD"), knob(41, "FM RATIO")}},
     {66, 66, 66}},
    {"GRAIN / FM 2", Side::Dark, 3, {
        {knob(42, "FM INDEX"), knob(43, "FM FADE"), knob(44, "FM FEEDBACK")},
        {knob(45, "WAVE SCAN"), knob(46, "SCAN SPEED"), knob(47, "PLUCK TIME")},
        {list(48, "OVERTONE"), none(), none()}},
     {66, 66, 66}},
    {"CHOIR", Side::Dark, 3, {
        {list(49, "CASCADE MODE"), knob(50, "STEREO"), knob(51, "HUMAN")},
        {choice(52, "DETAIL", "Eco", "Normal", "Full"), list(53, "KEY"), list(54, "SCALE")},
        {knob(55, "HARMONY LEVEL"), knob(56, "GLIDE"), list(57, "KEYS")}},
     {66, 66, 66}},
    {"CHOIR 2", Side::Dark, 3, {
        {knob(58, "BEND"), knob(59, "PRESS EFFORT"), choice(60, "MOD WHEEL", "Vowel", "Vibrato")},
        {knob(61, "SCOOP"), knob(62, "VIB SPEED"), knob(63, "VIB WAIT")},
        {knob(64, "TOUCH"), none(), none()}},
     {66, 66, 66}},
    {"SHAPE", Side::Dark, 3, {
        {knob(65, "ATTACK"), knob(66, "DECAY"), knob(67, "HOLD")},
        {knob(68, "RELEASE"), knob(69, "RESONANCE"), knob(70, "FILTER ENV")},
        {knob(71, "ENV TIME"), knob(72, "KEY FOLLOW"), knob(73, "LFO 1 SPEED")}},
     {66, 66, 66}},
    {"SHAPE 2", Side::Dark, 3, {
        {list(74, "LFO 1 TO"), knob(75, "LFO 2 SPEED"), list(76, "LFO 2 TO")},
        {knob(77, "LFO CROSS"), knob(78, "PITCH ENV"), knob(79, "PITCH TIME")},
        {knob(80, "NASAL"), none(), none()}},
     {66, 66, 66}},
    {"SPACE", Side::Dark, 3, {
        {knob(81, "ROOM SIZE"), knob(82, "ROOM DECAY"), knob(83, "ROOM DAMP")},
        {knob(84, "ROOM GAP"), knob(85, "ECHO"), list(86, "ECHO TIME")},
        {knob(87, "ECHO REPEAT"), knob(88, "ECHO TONE"), knob(89, "BIT CRUSH")}},
     {66, 66, 66}},
    {"SPACE 2", Side::Dark, 2, {
        {knob(90, "RATE CRUSH"), knob(91, "WOBBLE"), knob(92, "OLD NOISE")},
        {list(93, "CHARACTER TYPE"), knob(94, "WIDTH"), knob(95, "AIR SHINE")}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 13, 96, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

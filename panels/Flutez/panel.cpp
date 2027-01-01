// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Flutez, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(75, 59, 50), rgb(48, 34, 27), rgb(255, 255, 255), rgb(197, 192, 190), rgb(198, 155, 94), rgb(16, 16, 18)},
    {rgb(75, 59, 50), rgb(48, 34, 27), rgb(255, 255, 255), rgb(197, 192, 190), rgb(198, 155, 94), rgb(16, 16, 18)},
    {rgb(66, 27, 28), rgb(33, 14, 14), rgb(18, 8, 8), rgb(213, 205, 205), rgb(191, 177, 178), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(198, 155, 94)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(116, "ROOM"), knob(3, "OVERBLOW"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PLAY", Side::Dark, 2, {
        {list(1, "FLUTE"), list(53, "VOICES"), knob(2, "ANGLE")},
        {list(126, "TOUCH ARROW"), toggle(128, "MPE ON"), none()}},
     {80, 80}},
    {"KNOBS", Side::Dark, 2, {
        {knob(4, "SIZE"), knob(5, "BREATH"), knob(6, "AIR")},
        {knob(7, "CHIFF"), knob(8, "VIBRATO"), knob(66, "WARMTH")}},
     {80, 80}},
    {"KNOBS 2", Side::Dark, 2, {
        {knob(88, "CHORUS"), knob(112, "ECHO"), knob(24, "TONE HOLES")},
        {list(41, "ORNAMENT"), list(54, "PLAYERS"), none()}},
     {80, 80}},
    {"MPE", Side::Dark, 3, {
        {toggle(127, "PARAMETER LOCK"), list(129, "ZONE"), list(130, "CHANNELS")},
        {knob(131, "BEND RANGE"), toggle(132, "PERF PARAM LOCK"), toggle(133, "PRESS ON")},
        {toggle(134, "SLIDE ON"), none(), none()}},
     {66, 66, 46}},
    {"JET", Side::Dark, 3, {
        {knob(9, "JET FOCUS"), knob(10, "EDGE"), knob(11, "MERI BEND")},
        {knob(12, "HARMONIC"), knob(13, "WHISPER"), knob(14, "BLOW BRIGHT")},
        {knob(15, "AIR TONE"), knob(16, "BREATH BURST"), knob(17, "AIR LEAK")}},
     {66, 66, 66}},
    {"JET 2", Side::Dark, 2, {
        {knob(18, "BY TOUCH"), knob(19, "BY KEY"), knob(20, "WANDER")},
        {knob(21, "WANDER RATE"), none(), none()}},
     {80, 80}},
    {"BORE", Side::Dark, 2, {
        {knob(22, "BORE STOP"), knob(23, "BORE RING"), knob(25, "INHARMONIC")},
        {list(26, "MATERIAL"), knob(27, "BODY"), knob(28, "BODY SHIFT")}},
     {80, 80}},
    {"BORE 2", Side::Dark, 2, {
        {knob(29, "MIC"), knob(30, "KEY CLACK"), knob(31, "PAN BLEED")},
        {knob(32, "SIZE BY KEY"), knob(33, "BLOW PITCH"), none()}},
     {80, 80}},
    {"PLAYER", Side::Dark, 3, {
        {knob(34, "ATTACK"), knob(35, "TONGUE"), knob(36, "SCOOP")},
        {knob(37, "DECAY"), knob(38, "HOLD"), knob(39, "RELEASE")},
        {knob(40, "FALL"), knob(42, "ORN DEPTH"), knob(43, "ORN SPEED")}},
     {66, 66, 66}},
    {"PLAYER 2", Side::Dark, 2, {
        {knob(44, "ORN TOUCH"), knob(45, "VIBRATO RATE"), knob(46, "VIBRATO WAIT")},
        {choice(47, "VIBRATO BY", "Air", "Lip", "Throat"), knob(48, "TONGUE ROLL"), none()}},
     {80, 80}},
    {"KEYS", Side::Dark, 3, {
        {knob(49, "TOUCH CURVE"), knob(50, "DYNAMICS"), knob(51, "TOUCH TONGUE")},
        {knob(52, "GLIDE"), knob(55, "DETUNE"), knob(56, "APART")},
        {knob(57, "TRANSPOSE"), knob(58, "FINE TUNE"), knob(59, "BEND")}},
     {66, 66, 66}},
    {"KEYS 2", Side::Dark, 2, {
        {knob(60, "KEY SPREAD"), knob(61, "PRESS BREATH"), knob(62, "SLIDE ANGLE")},
        {knob(63, "SING GROWL"), list(64, "MOD WHEEL"), none()}},
     {80, 80}},
    {"COLOR", Side::Dark, 3, {
        {list(65, "PREAMP"), knob(67, "BASS"), knob(68, "HIGH")},
        {knob(69, "GRIT LOW"), knob(70, "GRIT MID"), knob(71, "GRIT HIGH")},
        {knob(72, "SQUEEZE"), list(73, "WAH"), knob(74, "WAH TONE")}},
     {66, 66, 66}},
    {"COLOR 2", Side::Dark, 2, {
        {knob(75, "WAH DEPTH"), knob(76, "WAH PEAK"), knob(77, "TALK")},
        {knob(78, "VOWEL"), knob(79, "TALK TOUCH"), knob(80, "TALK SWEEP")}},
     {80, 80}},
    {"MOTION", Side::Dark, 3, {
        {list(81, "TREMOLO TYPE"), knob(82, "TREMOLO RATE"), knob(83, "TREMOLO")},
        {knob(84, "TREMOLO SHAPE"), list(85, "CHORUS TYPE"), knob(86, "CHORUS RATE")},
        {knob(87, "CHORUS DEPTH"), knob(89, "PHASER RATE"), knob(90, "PHASER DEPTH")}},
     {66, 66, 66}},
    {"MOTION 2", Side::Dark, 2, {
        {knob(91, "PHASER PEAK"), knob(92, "PHASER"), list(93, "TREMOLO SYNC")},
        {list(94, "PHASER SYNC"), list(95, "WAH ORDER"), none()}},
     {80, 80}},
    {"LO-FI", Side::Dark, 3, {
        {knob(96, "LO-FI"), knob(97, "LOW CUT"), knob(98, "HIGH CUT")},
        {knob(99, "NARROW"), knob(100, "WOW"), knob(101, "FLUTTER")},
        {knob(102, "TAPE DRIVE"), knob(103, "DROPOUTS"), knob(104, "DUST")}},
     {66, 66, 66}},
    {"LO-FI 2", Side::Dark, 3, {
        {knob(105, "HISS"), knob(106, "HUM"), knob(107, "WARP")},
        {knob(108, "BIT CRUSH"), knob(109, "RATE CRUSH"), knob(110, "ALIAS")},
        {knob(111, "PUMP"), none(), none()}},
     {66, 66, 66}},
    {"SPACE", Side::Dark, 3, {
        {list(113, "ECHO TIME"), knob(114, "ECHO REPEAT"), knob(115, "ECHO TONE")},
        {knob(117, "ROOM SIZE"), knob(118, "ROOM DAMP"), knob(119, "ROOM AIR")},
        {knob(120, "WIDTH"), knob(121, "HUMAN"), knob(122, "SWELL")}},
     {66, 66, 66}},
    {"TOUCH", Side::Dark, 1, {
        {list(123, "KEY"), list(124, "SCALE"), choice(125, "OCTAVE", "Low", "Middle", "High")}},
     {90}}};
constexpr Spec panel {&theme, pages, 21, 135, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

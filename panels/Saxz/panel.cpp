// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Saxz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(202, 182, 142), rgb(154, 138, 105), rgb(16, 16, 18), rgb(39, 36, 33), rgb(16, 16, 18), rgb(255, 255, 255)},
    {rgb(202, 182, 142), rgb(154, 138, 105), rgb(16, 16, 18), rgb(39, 36, 33), rgb(16, 16, 18), rgb(255, 255, 255)},
    {rgb(112, 72, 62), rgb(57, 36, 31), rgb(31, 20, 17), rgb(224, 215, 213), rgb(206, 193, 189), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(115, "ROOM"), knob(1, "PIPE"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PLAY", Side::Dark, 2, {
        {knob(2, "REED"), knob(3, "SIZE"), knob(4, "LIP")},
        {knob(5, "BREATH"), knob(6, "AIR"), knob(7, "VIBRATO")}},
     {80, 80}},
    {"PLAY 2", Side::Dark, 2, {
        {knob(8, "GROWL"), knob(65, "DRIVE"), knob(87, "CHORUS")},
        {knob(111, "ECHO"), toggle(121, "MPE ON"), none()}},
     {80, 80}},
    {"MPE", Side::Dark, 3, {
        {toggle(120, "PARAMETER LOCK"), list(122, "ZONE"), list(123, "CHANNELS")},
        {knob(124, "BEND RANGE"), toggle(125, "PERF PARAM LOCK"), toggle(126, "PRESS ON")},
        {toggle(127, "SLIDE ON"), none(), none()}},
     {66, 66, 46}},
    {"REED", Side::Dark, 3, {
        {knob(9, "STRENGTH"), knob(10, "OPENING"), knob(11, "EDGE")},
        {knob(12, "BUZZ"), knob(13, "SUBTONE"), knob(14, "OVERBLOW")},
        {knob(15, "BLOW BRIGHT"), knob(16, "AIR TONE"), knob(17, "SPIT")}},
     {66, 66, 66}},
    {"REED 2", Side::Dark, 2, {
        {knob(18, "LEAK"), knob(19, "BY TOUCH"), knob(20, "BY KEY")},
        {knob(21, "WANDER"), knob(22, "WANDER RATE"), none()}},
     {80, 80}},
    {"HORN", Side::Dark, 2, {
        {knob(23, "BORE RING"), knob(24, "TONE HOLES"), knob(25, "CROOKED")},
        {knob(26, "TAPER TRACK"), knob(27, "BODY"), knob(28, "BODY SHIFT")}},
     {80, 80}},
    {"HORN 2", Side::Dark, 2, {
        {knob(29, "BELL"), knob(30, "MIC"), knob(31, "KEY CLACK")},
        {knob(32, "PAD POP"), knob(33, "SIZE BY KEY"), none()}},
     {80, 80}},
    {"PLAYER", Side::Dark, 3, {
        {knob(34, "ATTACK"), knob(35, "TONGUE"), knob(36, "SLAP")},
        {knob(37, "SCOOP"), knob(38, "DECAY"), knob(39, "HOLD")},
        {knob(40, "RELEASE"), knob(41, "FALL"), knob(42, "VIBRATO RATE")}},
     {66, 66, 66}},
    {"PLAYER 2", Side::Dark, 2, {
        {knob(43, "VIBRATO WAIT"), choice(44, "VIBRATO BY", "Jaw", "Air", "Throat"), knob(45, "TONGUE ROLL")},
        {list(46, "GROWL NOTE"), knob(47, "HUMAN"), knob(48, "SWELL")}},
     {80, 80}},
    {"KEYS", Side::Dark, 3, {
        {knob(49, "TOUCH CURVE"), knob(50, "DYNAMICS"), knob(51, "TOUCH TONGUE")},
        {knob(52, "GLIDE"), list(53, "VOICES"), list(54, "PLAYERS")},
        {knob(55, "DETUNE"), knob(56, "APART"), knob(57, "TRANSPOSE")}},
     {66, 66, 66}},
    {"KEYS 2", Side::Dark, 2, {
        {knob(58, "FINE TUNE"), knob(59, "BEND"), knob(60, "KEY SPREAD")},
        {knob(61, "PRESS BREATH"), knob(62, "SLIDE LIP"), list(63, "MOD WHEEL")}},
     {80, 80}},
    {"AMP", Side::Dark, 3, {
        {list(64, "AMP"), knob(66, "BASS"), knob(67, "HIGH")},
        {knob(68, "GRIT LOW"), knob(69, "GRIT MID"), knob(70, "GRIT HIGH")},
        {knob(71, "SQUEEZE"), list(72, "WAH"), knob(73, "WAH TONE")}},
     {66, 66, 66}},
    {"AMP 2", Side::Dark, 2, {
        {knob(74, "WAH DEPTH"), knob(75, "WAH PEAK"), knob(76, "TALK")},
        {knob(77, "VOWEL"), knob(78, "TALK TOUCH"), knob(79, "TALK SWEEP")}},
     {80, 80}},
    {"MOTION", Side::Dark, 3, {
        {list(80, "TREMOLO TYPE"), knob(81, "TREMOLO RATE"), knob(82, "TREMOLO")},
        {knob(83, "TREMOLO SHAPE"), list(84, "CHORUS TYPE"), knob(85, "CHORUS RATE")},
        {knob(86, "CHORUS DEPTH"), knob(88, "PHASER RATE"), knob(89, "PHASER DEPTH")}},
     {66, 66, 66}},
    {"MOTION 2", Side::Dark, 2, {
        {knob(90, "PHASER PEAK"), knob(91, "PHASER"), list(92, "TREMOLO SYNC")},
        {list(93, "PHASER SYNC"), list(94, "WAH ORDER"), none()}},
     {80, 80}},
    {"LO-FI", Side::Dark, 3, {
        {knob(95, "LO-FI"), knob(96, "LOW CUT"), knob(97, "HIGH CUT")},
        {knob(98, "NARROW"), knob(99, "WOW"), knob(100, "FLUTTER")},
        {knob(101, "TAPE DRIVE"), knob(102, "DROPOUTS"), knob(103, "DUST")}},
     {66, 66, 66}},
    {"LO-FI 2", Side::Dark, 3, {
        {knob(104, "HISS"), knob(105, "HUM"), knob(106, "WARP")},
        {knob(107, "BIT CRUSH"), knob(108, "RATE CRUSH"), knob(109, "ALIAS")},
        {knob(110, "PUMP"), none(), none()}},
     {66, 66, 66}},
    {"SPACE", Side::Dark, 3, {
        {list(112, "ECHO TIME"), knob(113, "ECHO REPEAT"), knob(114, "ECHO TONE")},
        {knob(116, "ROOM SIZE"), knob(117, "ROOM DAMP"), knob(118, "ROOM AIR")},
        {knob(119, "WIDTH"), none(), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 19, 128, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

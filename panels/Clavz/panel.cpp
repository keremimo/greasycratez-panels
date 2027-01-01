// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Clavz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(39, 38, 38), rgb(18, 17, 17), rgb(255, 255, 255), rgb(187, 187, 187), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(39, 38, 38), rgb(18, 17, 17), rgb(255, 255, 255), rgb(187, 187, 187), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(53, 20, 24), rgb(27, 10, 12), rgb(15, 6, 7), rgb(211, 203, 204), rgb(186, 175, 176), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(116, "ROOM"), knob(1, "ACTION"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PLAY", Side::Dark, 2, {
        {knob(2, "HEAR"), knob(3, "MUTE"), knob(4, "DECAY")},
        {knob(5, "BY TOUCH"), knob(6, "BY KEY"), knob(7, "BITE")}},
     {80, 80}},
    {"PLAY 2", Side::Dark, 2, {
        {knob(8, "RELEASE"), knob(65, "DRIVE"), list(72, "WAH")},
        {knob(91, "PHASER"), none(), none()}},
     {80, 80}},
    {"CLAV", Side::Dark, 3, {
        {choice(9, "C / D", "C  One", "D  Both"), choice(10, "A / B", "A  Warm", "B  Bright"), knob(11, "NECK PLACE")},
        {knob(12, "BRIDGE PLACE"), toggle(13, "BRILLIANT"), toggle(14, "TREBLE")},
        {toggle(15, "MEDIUM"), toggle(16, "SOFT"), knob(17, "TIP HARDNESS")}},
     {66, 66, 66}},
    {"CLAV 2", Side::Dark, 3, {
        {knob(18, "KNOCK"), knob(19, "TIP STICK"), knob(20, "PICKUP NEAR")},
        {knob(21, "PREAMP"), knob(22, "PICKUP NOISE"), knob(23, "PICKUP PAN")},
        {knob(24, "CLAV LEVEL"), none(), none()}},
     {66, 66, 66}},
    {"HARPSI", Side::Dark, 2, {
        {knob(25, "SECOND 8'"), knob(26, "4 FOOT"), knob(27, "16 FOOT")},
        {knob(28, "CHOIR DETUNE"), knob(29, "PLUCK POINT"), knob(30, "QUILL")}},
     {80, 80}},
    {"HARPSI 2", Side::Dark, 2, {
        {knob(31, "PLUCK TOUCH"), knob(32, "JACK NOISE"), knob(33, "BOARD SIZE")},
        {knob(34, "BOARD RING"), knob(35, "WOOD"), knob(36, "LID")}},
     {80, 80}},
    {"STRINGS", Side::Dark, 2, {
        {knob(37, "SHINE"), knob(38, "STIFFNESS"), knob(39, "RIPPLE")},
        {knob(40, "BUZZ"), knob(41, "PITCH FALL"), knob(42, "YARN NOISE")}},
     {80, 80}},
    {"STRINGS 2", Side::Dark, 2, {
        {knob(43, "KEY NOISE"), knob(44, "TENSION"), knob(45, "KEY PRESSURE")},
        {list(46, "BEND"), choice(47, "BEND BAR", "Even", "Whammy"), none()}},
     {80, 80}},
    {"KEYS", Side::Dark, 3, {
        {knob(48, "TOUCH CURVE"), knob(49, "DYNAMICS"), knob(50, "MELLOW")},
        {knob(51, "TOUCH OPENS"), list(52, "PITCH"), list(53, "TEMPER")},
        {list(54, "TEMPER ROOT"), knob(55, "TRANSPOSE"), knob(56, "AGE")}},
     {66, 66, 66}},
    {"KEYS 2", Side::Dark, 3, {
        {knob(57, "SERIAL NO."), knob(58, "STRETCH"), knob(59, "FINE TUNE")},
        {knob(60, "MUTE TOUCH"), knob(61, "ROLL"), choice(62, "VOICES", "Poly", "Mono")},
        {knob(63, "KEY SPREAD"), none(), none()}},
     {66, 66, 66}},
    {"AMP", Side::Dark, 3, {
        {list(64, "AMP"), knob(66, "BASS"), knob(67, "HIGH")},
        {knob(68, "GRIT LOW"), knob(69, "GRIT MID"), knob(70, "GRIT HIGH")},
        {knob(71, "SQUEEZE"), knob(73, "WAH TONE"), knob(74, "WAH DEPTH")}},
     {66, 66, 66}},
    {"AMP 2", Side::Dark, 2, {
        {knob(75, "WAH PEAK"), knob(76, "TALK"), knob(77, "VOWEL")},
        {knob(78, "TALK TOUCH"), knob(79, "TALK SWEEP"), none()}},
     {80, 80}},
    {"MOTION", Side::Dark, 3, {
        {list(80, "TREMOLO TYPE"), knob(81, "TREMOLO RATE"), knob(82, "TREMOLO")},
        {knob(83, "TREMOLO SHAPE"), list(84, "CHORUS TYPE"), knob(85, "CHORUS RATE")},
        {knob(86, "CHORUS DEPTH"), knob(87, "CHORUS"), knob(88, "PHASER RATE")}},
     {66, 66, 66}},
    {"MOTION 2", Side::Dark, 2, {
        {knob(89, "PHASER DEPTH"), knob(90, "PHASER PEAK"), list(92, "TREMOLO SYNC")},
        {list(93, "PHASER SYNC"), list(94, "MOD WHEEL"), list(95, "WAH ORDER")}},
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
        {knob(112, "ECHO"), list(113, "ECHO TIME"), knob(114, "ECHO REPEAT")},
        {knob(115, "ECHO TONE"), knob(117, "ROOM SIZE"), knob(118, "ROOM DAMP")},
        {knob(119, "ROOM AIR"), knob(120, "WIDTH"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 18, 121, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

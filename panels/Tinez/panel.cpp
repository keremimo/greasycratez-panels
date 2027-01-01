// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Tinez, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(40, 39, 39), rgb(19, 18, 18), rgb(255, 255, 255), rgb(188, 187, 187), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(40, 39, 39), rgb(19, 18, 18), rgb(255, 255, 255), rgb(188, 187, 187), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(53, 20, 24), rgb(27, 10, 12), rgb(15, 6, 7), rgb(211, 203, 204), rgb(186, 175, 176), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(1, "MORPH"), knob(111, "ROOM"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PIANO", Side::Dark, 2, {
        {knob(5, "BARK"), knob(2, "BY TOUCH"), knob(3, "BY KEY")},
        {knob(4, "FADE"), knob(6, "BELL"), knob(7, "HAMMER")}},
     {80, 80}},
    {"PIANO 2", Side::Dark, 2, {
        {knob(8, "RING"), knob(68, "TREMOLO"), knob(73, "CHORUS")},
        {knob(9, "LO-FI"), none(), none()}},
     {80, 80}},
    {"TINE", Side::Dark, 2, {
        {knob(10, "HAMMER"), knob(11, "STRIKE"), knob(12, "BELL")},
        {knob(13, "BELL RING"), knob(14, "TONE BAR"), knob(15, "BLOOM")}},
     {80, 80}},
    {"TINE 2", Side::Dark, 2, {
        {knob(16, "DECAY"), knob(17, "KNOCK"), knob(18, "POSITION")},
        {knob(19, "DISTANCE"), knob(20, "COIL"), knob(21, "LEVEL")}},
     {80, 80}},
    {"REED", Side::Dark, 2, {
        {knob(22, "HAMMER"), knob(23, "STRIKE"), knob(24, "EDGE")},
        {knob(25, "EDGE RING"), knob(26, "SOLDER"), knob(27, "BUZZ")}},
     {80, 80}},
    {"REED 2", Side::Dark, 2, {
        {knob(28, "DECAY"), knob(29, "KNOCK"), knob(30, "POSITION")},
        {knob(31, "DISTANCE"), knob(32, "THIN"), knob(33, "LEVEL")}},
     {80, 80}},
    {"KEYS", Side::Dark, 3, {
        {knob(34, "TOUCH CURVE"), knob(35, "DYNAMICS"), knob(36, "MELLOW")},
        {knob(37, "TOUCH OPENS"), knob(38, "RELEASE"), knob(39, "KEY NOISE")},
        {knob(40, "DAMPER NOISE"), knob(41, "KEY SPREAD"), knob(42, "AGE")}},
     {66, 66, 66}},
    {"KEYS 2", Side::Dark, 3, {
        {knob(43, "SERIAL NO."), knob(44, "STRETCH"), knob(45, "FINE TUNE")},
        {knob(46, "TWIN"), knob(47, "TWIN DETUNE"), list(48, "TWIN OCTAVE")},
        {knob(49, "TWIN WIDTH"), none(), none()}},
     {66, 66, 66}},
    {"AMP", Side::Dark, 3, {
        {list(50, "AMP"), knob(51, "DRIVE"), knob(52, "BASS")},
        {knob(53, "TREBLE"), knob(54, "GRIT LOW"), knob(55, "GRIT MID")},
        {knob(56, "GRIT HIGH"), knob(57, "SQUEEZE"), list(58, "WAH")}},
     {66, 66, 66}},
    {"AMP 2", Side::Dark, 3, {
        {knob(59, "WAH TONE"), knob(60, "WAH DEPTH"), knob(61, "WAH PEAK")},
        {knob(62, "GLOW"), knob(63, "GLOW SWELL"), knob(64, "GLOW SHADE")},
        {list(65, "GLOW OCTAVE"), none(), none()}},
     {66, 66, 66}},
    {"MOTION", Side::Dark, 3, {
        {list(66, "TREMOLO TYPE"), knob(67, "TREMOLO RATE"), knob(69, "TREMOLO SHAPE")},
        {list(70, "CHORUS TYPE"), knob(71, "CHORUS RATE"), knob(72, "CHORUS DEPTH")},
        {knob(74, "PHASER RATE"), knob(75, "PHASER DEPTH"), knob(76, "PHASER PEAK")}},
     {66, 66, 66}},
    {"MOTION 2", Side::Dark, 2, {
        {knob(77, "PHASER"), list(78, "TREMOLO SYNC"), list(79, "MOD WHEEL")},
        {toggle(80, "ROTARY"), choice(81, "ROTOR SPEED", "Slow", "Brake", "Fast"), none()}},
     {80, 80}},
    {"ROTARY", Side::Dark, 2, {
        {knob(82, "SLOW RATE"), knob(83, "FAST RATE"), knob(84, "INERTIA")},
        {knob(85, "HORN / DRUM"), knob(86, "HORN TONE"), knob(87, "CAB DRIVE")}},
     {80, 80}},
    {"ROTARY 2", Side::Dark, 2, {
        {knob(88, "MIC WIDTH"), knob(89, "MIC DISTANCE"), knob(90, "DOPPLER")},
        {knob(91, "ROTARY MIX"), none(), none()}},
     {80, 80}},
    {"LO-FI", Side::Dark, 3, {
        {knob(92, "LOW CUT"), knob(93, "HIGH CUT"), knob(94, "NARROW")},
        {knob(95, "WOW"), knob(96, "FLUTTER"), knob(97, "TAPE DRIVE")},
        {knob(98, "DROPOUTS"), knob(99, "DUST"), knob(100, "HISS")}},
     {66, 66, 66}},
    {"LO-FI 2", Side::Dark, 2, {
        {knob(101, "HUM"), knob(102, "WARP"), knob(103, "BIT CRUSH")},
        {knob(104, "RATE CRUSH"), knob(105, "ALIAS"), knob(106, "PUMP")}},
     {80, 80}},
    {"SPACE", Side::Dark, 2, {
        {knob(107, "ECHO"), list(108, "ECHO TIME"), knob(109, "ECHO REPEAT")},
        {knob(110, "ECHO TONE"), knob(112, "ROOM SIZE"), knob(113, "ROOM DAMP")}},
     {80, 80}},
    {"SPACE 2", Side::Dark, 2, {
        {knob(114, "ROOM AIR"), knob(115, "TRANSPOSE"), list(116, "BEND")},
        {knob(117, "WIDTH"), none(), none()}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 19, 118, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Gremlinz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(45, 44, 43), rgb(23, 22, 21), rgb(255, 255, 255), rgb(189, 188, 188), rgb(205, 83, 57), rgb(16, 16, 18)},
    {rgb(45, 44, 43), rgb(23, 22, 21), rgb(255, 255, 255), rgb(189, 188, 188), rgb(205, 83, 57), rgb(16, 16, 18)},
    {rgb(56, 22, 26), rgb(28, 11, 13), rgb(15, 6, 7), rgb(211, 204, 205), rgb(187, 176, 177), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(205, 83, 57)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(21, "CUTOFF"), knob(22, "RESONANCE"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PLAY", Side::Dark, 3, {
        {list(1, "SOUND"), list(153, "LINK"), list(130, "EDIT SOURCE")},
        {list(2, "OSC A TYPE"), list(10, "OSC B TYPE"), knob(73, "MACRO 1")},
        {knob(82, "MACRO 2"), knob(71, "MOD WHEEL"), knob(6, "OSC A WAVE")}},
     {66, 66, 66}},
    {"PLAY 2", Side::Dark, 3, {
        {knob(7, "OSC A TIMBRE"), knob(8, "OSC A SHAPE"), knob(14, "OSC B WAVE")},
        {knob(15, "OSC B TIMBRE"), knob(16, "OSC B SHAPE"), knob(23, "FILTER ENV")},
        {knob(9, "OSC A LEVEL"), knob(17, "OSC B LEVEL"), none()}},
     {66, 66, 66}},
    {"KEYS", Side::Dark, 3, {
        {list(57, "VOICE MODE"), list(58, "UNISON VOICES"), knob(59, "UNISON SPREAD")},
        {choice(60, "UNISON KEYS", "Mono", "Poly", "Para"), toggle(61, "LEGATO"), list(62, "VOICE ORDER")},
        {list(63, "VOICE STEAL"), toggle(64, "OSC FREE RUN"), knob(65, "GLIDE")}},
     {66, 66, 66}},
    {"KEYS 2", Side::Dark, 2, {
        {list(66, "GLIDE MODE"), list(67, "BEND RANGE"), knob(68, "STEREO SPREAD")},
        {list(69, "PRESS SOURCE"), list(70, "KEY SOURCE"), none()}},
     {80, 80}},
    {"OSC", Side::Dark, 3, {
        {knob(3, "OSC A TUNE"), knob(4, "OSC A FINE"), list(5, "OSC A STEPS")},
        {knob(11, "OSC B TUNE"), knob(12, "OSC B FINE"), list(13, "OSC B STEPS")},
        {knob(18, "TABLE"), knob(19, "SAMPLE"), none()}},
     {66, 66, 66}},
    {"FILTER", Side::Dark, 3, {
        {list(20, "FILTER TYPE"), knob(25, "FILTER FM"), knob(24, "VELO > FILTER")},
        {knob(33, "VELO > LOUD"), knob(34, "VELO > TIME"), knob(26, "ATTACK")},
        {knob(27, "DECAY"), knob(28, "SUSTAIN LEVEL"), knob(29, "RELEASE")}},
     {66, 66, 66}},
    {"FILTER 2", Side::Dark, 2, {
        {choice(30, "ATTACK CURVE", "Normal", "Quick"), choice(31, "DECAY CURVE", "Normal", "Snap"), choice(32, "RELEASE CURVE", "Normal", "Snap")},
        {choice(35, "ENV RETRIG", "Reset", "Continue"), none(), none()}},
     {80, 80}},
    {"CYCLE", Side::Dark, 3, {
        {knob(37, "RISE"), knob(38, "FALL"), knob(39, "HOLD")},
        {choice(36, "CYCLE MODE", "Env", "Run", "Loop"), knob(40, "RISE SHAPE"), knob(41, "FALL SHAPE")},
        {list(42, "STAGE ORDER"), list(43, "CYCLE RETRIG"), toggle(44, "CYCLE SYNC")}},
     {66, 66, 66}},
    {"LFO", Side::Dark, 2, {
        {list(45, "1 WAVE"), knob(46, "1 RATE"), list(47, "1 SYNC")},
        {list(48, "1 RETRIG"), list(49, "2 WAVE"), knob(50, "2 RATE")}},
     {80, 80}},
    {"LFO 2", Side::Dark, 2, {
        {list(51, "LFO 2 SYNC"), list(52, "LFO 2 RETRIG"), knob(55, "VIBRATO RATE")},
        {knob(56, "VIBRATO DEPTH"), none(), none()}},
     {80, 80}},
    {"STEPS", Side::Dark, 2, {
        {list(147, "EDIT STEP"), choice(146, "EDIT STEPS OF", "LFO 1", "LFO 2"), knob(148, "STEP AMP")},
        {list(149, "STEP SLOPE"), list(53, "STEPS 1 LENGTH"), list(54, "STEPS 2 LENGTH")}},
     {80, 80}},
    {"MATRIX", Side::Dark, 3, {
        {list(150, "OPEN LIST"), knob(155, "POINT"), knob(156, "POINT AMOUNT")},
        {toggle(157, "ZERO POINT"), list(145, "SLOT GOES TO"), knob(131, "W PITCH")},
        {knob(132, "W WAVE"), knob(133, "W TIMBRE"), knob(134, "W CUTOFF")}},
     {66, 66, 66}},
    {"MATRIX 2", Side::Dark, 3, {
        {knob(135, "SLOT 1"), knob(136, "SLOT 2"), knob(137, "SLOT 3")},
        {knob(138, "SLOT 4"), knob(139, "SLOT 5"), knob(140, "SLOT 6")},
        {knob(141, "SLOT 7"), knob(142, "SLOT 8"), knob(143, "SLOT 9")}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 135, 9},
    {"MATRIX 3", Side::Dark, 1, {
        {list(144, "EDIT SLOT"), none(), none()}},
     {90}},
    {"MACROS", Side::Dark, 3, {
        {list(74, "M1 TO 1"), list(75, "M1 TO 2"), list(76, "M1 TO 3")},
        {list(77, "M1 TO 4"), knob(78, "M1 AMT 1"), knob(79, "M1 AMT 2")},
        {knob(80, "M1 AMT 3"), knob(81, "M1 AMT 4"), list(83, "M2 TO 1")}},
     {66, 66, 66}},
    {"MACROS 2", Side::Dark, 3, {
        {list(84, "TO 2"), list(85, "TO 3"), list(86, "TO 4")},
        {knob(87, "AMT 1"), knob(88, "AMT 2"), knob(89, "AMT 3")},
        {knob(90, "AMT 4"), none(), none()}},
     {66, 66, 66}},
    {"LINK", Side::Dark, 3, {
        {knob(115, "PRESET"), toggle(116, "SEND PRESET"), list(119, "OUTPUT")},
        {list(118, "CHANNEL"), choice(117, "KEYS", "37", "49"), toggle(120, "NOTES TO SYNTH")},
        {toggle(121, "FOLLOW KNOBS"), toggle(122, "RECALL"), list(123, "CLOCK OUT")}},
     {66, 66, 66}},
    {"LINK 2", Side::Dark, 2, {
        {toggle(124, "PROGRAMS TO SYNTH"), toggle(126, "SEND ALL"), toggle(127, "RESEND")},
        {toggle(128, "PANIC"), knob(154, "LOAD"), none()}},
     {60, 80}},
    {"SYNTH", Side::Dark, 3, {
        {knob(93, "FX1 TIME"), knob(94, "FX1 INTENSITY"), knob(95, "FX1 AMOUNT")},
        {knob(111, "GATE"), knob(98, "FX2 TIME"), knob(99, "FX2 INTENSITY")},
        {knob(100, "FX2 AMOUNT"), knob(113, "SPICE"), knob(103, "FX3 TIME")}},
     {66, 66, 66}},
    {"SYNTH 2", Side::Dark, 2, {
        {knob(104, "FX3 INTENSITY"), knob(105, "FX3 AMOUNT"), toggle(125, "TYPE BY MACRO")},
        {knob(129, "INSIDE DELAY"), none(), none()}},
     {80, 80}},
    {"FX TYPES", Side::Dark, 3, {
        {list(91, "FX1 TYPE"), list(96, "FX2 TYPE"), list(101, "FX3 TYPE")},
        {list(92, "FX1 MODE"), list(97, "FX2 MODE"), list(102, "FX3 MODE")},
        {list(106, "FX ROUTE"), none(), none()}},
     {66, 66, 66}},
    {"ARP", Side::Dark, 3, {
        {toggle(107, "ARP"), list(108, "ARP MODE"), list(109, "ARP OCTAVES")},
        {list(110, "ARP RATE"), knob(112, "SWING"), toggle(114, "DICE")},
        {knob(72, "PEDAL"), none(), none()}},
     {66, 66, 66}},
    {"FILES", Side::Dark, 1, {
        {knob(151, "FILE"), toggle(152, "LOAD FILE"), none()}},
     {90}}};
constexpr Spec panel {&theme, pages, 24, 158, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

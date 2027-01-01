// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Polyz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(44, 45, 47), rgb(22, 23, 24), rgb(255, 255, 255), rgb(188, 189, 189), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(44, 45, 47), rgb(22, 23, 24), rgb(255, 255, 255), rgb(188, 189, 189), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(55, 22, 27), rgb(28, 11, 14), rgb(15, 6, 8), rgb(211, 204, 205), rgb(187, 176, 177), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 73, 74, 75, 76, at); }
void env1(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 80, 81, 82, 83, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(58, "CUTOFF"), knob(59, "RESONANCE"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"MAIN", Side::Dark, 3, {
        {list(1, "VOICE MODE"), list(2, "VOICES"), list(3, "UNISON")},
        {knob(4, "UNI DETUNE"), knob(6, "GLIDE"), choice(7, "GLIDE MODE", "Always", "Legato")},
        {knob(5, "UNI SPREAD"), knob(12, "ANALOG"), knob(10, "TRANSPOSE")}},
     {66, 66, 66}},
    {"MAIN 2", Side::Dark, 2, {
        {knob(11, "FINE TUNE"), knob(8, "BEND UP"), knob(9, "BEND DOWN")},
        {knob(14, "VIBRATO"), knob(15, "VIB RATE"), toggle(157, "OSC RESET")}},
     {80, 80}},
    {"OSC", Side::Dark, 1, {
        {list(16, "OSC MODEL"), none(), none()}},
     {90}},
    {"OSC 2", Side::Dark, 3, {
        {knob(158, "1.1"), knob(159, "1.2"), knob(160, "1.3")},
        {knob(161, "1.4"), knob(162, "2.1"), knob(163, "2.2")},
        {knob(164, "2.3"), knob(165, "2.4"), knob(166, "3.1")}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 158, 9},
    {"OSC 3", Side::Dark, 2, {
        {knob(167, "3.2"), knob(168, "3.3"), knob(169, "3.4")},
        {knob(170, "4.2"), knob(171, "4.3"), knob(172, "4.4")}},
     {66, 66}, -1, nullptr, 44, nullptr, false, 167, 6},
    {"OSC 4", Side::Dark, 3, {
        {list(17, "OSC1 WAVE"), list(18, "OSC1 RANGE"), list(19, "OSC2 WAVE")},
        {list(20, "OSC2 RANGE"), knob(21, "OSC2 TUNE"), list(22, "OSC3 WAVE")},
        {list(23, "OSC3 RANGE"), knob(24, "OSC3 TUNE"), toggle(25, "OSC3 KEYTRK")}},
     {66, 66, 66}},
    {"OSC 5", Side::Dark, 2, {
        {knob(28, "OSC1 LEVEL"), knob(29, "OSC2 LEVEL"), knob(30, "OSC3 LEVEL")},
        {toggle(26, "SYNC 2>1"), knob(27, "FM 3>1"), none()}},
     {80, 80}},
    {"COLOR", Side::Dark, 3, {
        {list(173, "MACHINE"), knob(174, "AMOUNT"), knob(183, "AGE")},
        {knob(184, "LEVEL"), knob(177, "BITS"), knob(178, "RATE")},
        {list(179, "CLOCK"), knob(180, "FILTER"), list(181, "DIST")}},
     {66, 66, 66}},
    {"COLOR 2", Side::Dark, 3, {
        {knob(182, "COLOR DRIVE"), list(175, "COLORMOD SRC"), knob(176, "COLORMOD AMT")},
        {toggle(185, "COLOR OSC1"), toggle(186, "COLOR OSC2"), toggle(187, "COLOR OSC3")},
        {toggle(188, "COLOR NOISE"), none(), none()}},
     {66, 46, 46}},
    {"FILTER", Side::Dark, 3, {
        {knob(60, "ENV2>CUTOFF"), knob(61, "KEY TRACK"), list(55, "FILTER MODEL")},
        {list(56, "FILTER MODE"), knob(57, "FILT MORPH"), knob(63, "DRIVE")},
        {toggle(189, "RU OVERLOAD"), toggle(190, "RU SCREAM"), knob(191, "RU STARVE")}},
     {66, 66, 66}},
    {"FILTER 2", Side::Dark, 2, {
        {knob(192, "RU GROWL"), knob(53, "HPF CUTOFF"), knob(54, "HPF PEAK")},
        {knob(64, "FILTER FM"), knob(62, "VEL>CUTOFF"), none()}},
     {80, 80}},
    {"AMP", Side::Dark, 3, {
        {knob(46, "NOISE"), choice(47, "NOISE COLOR", "White", "Pink", "Red"), knob(48, "FEEDBACK")},
        {list(49, "PITCHMOD SRC"), knob(50, "PITCHMOD AMT"), list(51, "SHAPEMOD SRC")},
        {knob(52, "SHAPEMOD AMT"), knob(69, "AMP VELOCITY"), knob(70, "PAN")}},
     {66, 66, 66}},
    {"AMP 2", Side::Dark, 2, {
        {list(71, "AMPMOD SRC"), knob(72, "AMPMOD AMT"), list(65, "FILTMOD1 SRC")},
        {knob(66, "FILTMOD1 AMT"), list(67, "FILTMOD2 SRC"), knob(68, "FILTMOD2 AMT")}},
     {80, 80}},
    {"ENV", Side::Dark, 2, {
        {knob(73, "ATTACK"), knob(74, "DECAY"), knob(75, "SUSTAIN")},
        {knob(76, "RELEASE"), none(), none()}},
     {66, 66}, -1, env0, 64},
    {"ENV 2", Side::Dark, 2, {
        {knob(80, "ATTACK"), knob(81, "DECAY"), knob(82, "SUSTAIN")},
        {knob(83, "RELEASE"), none(), none()}},
     {66, 66}, -1, env1, 64},
    {"ENV 3", Side::Dark, 2, {
        {knob(77, "ENV1 VEL"), knob(78, "ENV1 KEYFOL"), list(79, "ENV1 MODEL")},
        {knob(84, "ENV2 VEL"), knob(85, "ENV2 KEYFOL"), list(86, "ENV2 MODEL")}},
     {80, 80}},
    {"LFO", Side::Dark, 3, {
        {list(87, "LFO1 WAVE"), knob(88, "LFO1 RATE"), list(90, "LFO1 DIV")},
        {list(94, "LFO2 WAVE"), knob(95, "LFO2 RATE"), list(97, "LFO2 DIV")},
        {toggle(89, "LFO1 SYNC"), choice(91, "LFO1 RESTART", "Free", "Key", "Single"), knob(92, "LFO1 PHASE")}},
     {66, 66, 66}},
    {"LFO 2", Side::Dark, 2, {
        {knob(93, "LFO1 DELAY"), toggle(96, "LFO2 SYNC"), choice(98, "LFO2 RESTART", "Free", "Key", "Single")},
        {knob(99, "LFO2 PHASE"), knob(100, "LFO2 DELAY"), none()}},
     {80, 80}},
    {"MTX 1-4", Side::Dark, 3, {
        {list(101, "M1 SOURCE"), list(102, "M1 VIA"), list(103, "M1 DEST")},
        {knob(104, "M1 AMOUNT"), list(105, "M2 SOURCE"), list(106, "M2 VIA")},
        {list(107, "M2 DEST"), knob(108, "M2 AMOUNT"), list(109, "M3 SOURCE")}},
     {66, 66, 66}},
    {"MTX 1-4B", Side::Dark, 3, {
        {list(110, "M3 VIA"), list(111, "M3 DEST"), knob(112, "M3 AMOUNT")},
        {list(113, "M4 SOURCE"), list(114, "M4 VIA"), list(115, "M4 DEST")},
        {knob(116, "M4 AMOUNT"), none(), none()}},
     {66, 66, 66}},
    {"MTX 5-8", Side::Dark, 3, {
        {list(117, "M5 SOURCE"), list(118, "M5 VIA"), list(119, "M5 DEST")},
        {knob(120, "M5 AMOUNT"), list(121, "M6 SOURCE"), list(122, "M6 VIA")},
        {list(123, "M6 DEST"), knob(124, "M6 AMOUNT"), list(125, "M7 SOURCE")}},
     {66, 66, 66}},
    {"MTX 5-8B", Side::Dark, 3, {
        {list(126, "M7 VIA"), list(127, "M7 DEST"), knob(128, "M7 AMOUNT")},
        {list(129, "M8 SOURCE"), list(130, "M8 VIA"), list(131, "M8 DEST")},
        {knob(132, "M8 AMOUNT"), none(), none()}},
     {66, 66, 66}},
    {"FX 1", Side::Dark, 2, {
        {toggle(133, "CHORUS"), knob(135, "CHORUS RATE"), knob(136, "CHORUS DEPTH")},
        {knob(137, "CHORUS MIX"), toggle(138, "PHASER"), knob(139, "PHASER RATE")}},
     {80, 80}},
    {"FX 1B", Side::Dark, 2, {
        {knob(140, "PHASER DEPTH"), knob(141, "PHASER FDBK"), list(134, "CHORUS MODE")},
        {knob(142, "PHASER MIX"), none(), none()}},
     {80, 80}},
    {"FX 2", Side::Dark, 3, {
        {toggle(143, "DELAY"), knob(144, "DELAY TIME"), knob(147, "DELAY FDBK")},
        {knob(150, "DELAY MIX"), toggle(151, "PLATE"), knob(152, "PLATE DECAY")},
        {knob(155, "PLATE SIZE"), knob(156, "PLATE MIX"), toggle(145, "DELAY SYNC")}},
     {66, 66, 66}},
    {"FX 2B", Side::Dark, 2, {
        {list(146, "DELAY DIV"), knob(148, "DELAY TONE"), toggle(149, "DELAY PING")},
        {knob(153, "PLATE DAMP"), knob(154, "PLATE PREDLY"), none()}},
     {80, 80}},
    {"DUO", Side::Dark, 3, {
        {knob(31, "DUO1 SHAPE"), knob(32, "DUO2 SHAPE"), list(33, "DUO1 RANGE")},
        {list(34, "DUO2 RANGE"), knob(35, "DUO2 TUNE"), toggle(36, "DUO SYNC")},
        {knob(37, "DUO X-MOD"), knob(38, "DUO RING"), knob(39, "DUO MIX")}},
     {66, 66, 66}},
    {"DCO", Side::Dark, 3, {
        {knob(40, "DCO SAW"), knob(41, "DCO PULSE"), knob(42, "DCO PW")},
        {knob(43, "DCO SUB"), list(44, "DCO SUBTYPE"), list(45, "DCO RANGE")},
        {list(13, "QUALITY"), none(), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 29, 193, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

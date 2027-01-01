// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Tribalz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(205, 208, 210), rgb(157, 159, 161), rgb(16, 16, 18), rgb(52, 53, 55), rgb(35, 52, 176), rgb(255, 255, 255)},
    {rgb(205, 208, 210), rgb(157, 159, 161), rgb(16, 16, 18), rgb(52, 53, 55), rgb(35, 52, 176), rgb(255, 255, 255)},
    {rgb(113, 81, 86), rgb(57, 41, 44), rgb(31, 23, 24), rgb(224, 217, 218), rgb(207, 196, 198), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
constexpr Steps steps0 {105, 16};
constexpr Steps steps1 {173, 16};
constexpr Steps steps2 {53, 16};

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(73, "P1 CUTOFF"), knob(74, "P1 RESONANCE"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PART 1", Side::Dark, 3, {
        {knob(5, "DIAL"), knob(69, "P1 PORTAMENTO"), knob(70, "P1 OSC BALANCE")},
        {knob(71, "P1 OSC2 PITCH"), knob(72, "P1 OSC2 FINE"), knob(75, "P1 EG INT")},
        {knob(76, "P1 DECAY"), knob(77, "P1 LEVEL"), knob(78, "P1 DRIVE")}},
     {66, 66, 66}},
    {"PART 1B", Side::Dark, 2, {
        {knob(79, "P1 DEPTH"), knob(80, "P1 TIME"), toggle(16, "PATTERN SET")},
        {toggle(9, "RECORD"), toggle(8, "PLAY"), toggle(12, "TRANSP / TIE")}},
     {80, 60}},
    {"PART 1C", Side::Dark, 3, {
        {list(6, "MODE"), toggle(98, "P1 MUTE"), toggle(85, "P1 DISTORTION")},
        {toggle(13, "ROW UP"), toggle(14, "ROW DOWN"), toggle(15, "WRITE")},
        {toggle(10, "STOP"), toggle(11, "TAP / REST"), toggle(100, "P1 OSC1 KEY")}},
     {66, 46, 46}},
    {"PART 1D", Side::Dark, 2, {
        {toggle(101, "OSC2 KEY"), toggle(102, "OSC MOD KEY"), toggle(103, "MOTION KEY")},
        {toggle(104, "TYPE KEY"), none(), none()}},
     {60, 60}},
    {"PART 1E", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps0},
    {"PART 1F", Side::Dark, 2, {
        {toggle(19, "SELECT LEFT"), toggle(20, "SELECT RIGHT"), toggle(17, "KEYBOARD")},
        {toggle(18, "SHIFT"), none(), none()}},
     {60, 60}},
    {"PART 2", Side::Dark, 3, {
        {knob(137, "PORTAMENTO"), knob(138, "OSC BALANCE"), knob(139, "OSC2 PITCH")},
        {knob(140, "OSC2 FINE"), knob(141, "CUTOFF"), knob(142, "RESONANCE")},
        {knob(143, "EG INT"), knob(144, "DECAY"), knob(145, "LEVEL")}},
     {66, 66, 66}},
    {"PART 2B", Side::Dark, 2, {
        {knob(146, "DRIVE"), knob(147, "DEPTH"), knob(148, "TIME")},
        {toggle(166, "MUTE"), toggle(153, "DISTORTION"), toggle(168, "OSC1 KEY")}},
     {80, 60}},
    {"PART 2C", Side::Dark, 2, {
        {toggle(169, "OSC2 KEY"), toggle(170, "OSC MOD KEY"), toggle(171, "MOTION KEY")},
        {toggle(172, "TYPE KEY"), none(), none()}},
     {60, 60}},
    {"PART 2D", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps1},
    {"STEPS 1", Side::Dark, 1, {
        {list(99, "P1 LANE"), knob(87, "P1 LAST STEP"), none()}},
     {90}},
    {"STEPS 1B", Side::Dark, 3, {
        {knob(121, "FADER 1"), knob(122, "FADER 2"), knob(123, "FADER 3")},
        {knob(124, "FADER 4"), knob(125, "FADER 5"), knob(126, "FADER 6")},
        {knob(127, "FADER 7"), knob(128, "FADER 8"), knob(129, "FADER 9")}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 121, 9},
    {"STEPS 1C", Side::Dark, 3, {
        {knob(130, "FADER 10"), knob(131, "FADER 11"), knob(132, "FADER 12")},
        {knob(133, "FADER 13"), knob(134, "FADER 14"), knob(135, "FADER 15")},
        {knob(136, "FADER 16"), none(), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 130, 7},
    {"STEPS 2", Side::Dark, 1, {
        {list(167, "P2 LANE"), knob(155, "P2 LAST STEP"), none()}},
     {90}},
    {"STEPS 2B", Side::Dark, 3, {
        {knob(189, "FADER 1"), knob(190, "FADER 2"), knob(191, "FADER 3")},
        {knob(192, "FADER 4"), knob(193, "FADER 5"), knob(194, "FADER 6")},
        {knob(195, "FADER 7"), knob(196, "FADER 8"), knob(197, "FADER 9")}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 189, 9},
    {"STEPS 2C", Side::Dark, 3, {
        {knob(198, "FADER 10"), knob(199, "FADER 11"), knob(200, "FADER 12")},
        {knob(201, "FADER 13"), knob(202, "FADER 14"), knob(203, "FADER 15")},
        {knob(204, "FADER 16"), none(), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 198, 7},
    {"SONG", Side::Dark, 1, {
        {list(36, "SONG LANE"), toggle(33, "SONG"), none()}},
     {90}},
    {"SONG 2", Side::Dark, 3, {
        {knob(37, "FADER 1"), knob(38, "FADER 2"), knob(39, "FADER 3")},
        {knob(40, "FADER 4"), knob(41, "FADER 5"), knob(42, "FADER 6")},
        {knob(43, "FADER 7"), knob(44, "FADER 8"), knob(45, "FADER 9")}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 37, 9},
    {"SONG 3", Side::Dark, 3, {
        {knob(46, "FADER 10"), knob(47, "FADER 11"), knob(48, "FADER 12")},
        {knob(49, "FADER 13"), knob(50, "FADER 14"), knob(51, "FADER 15")},
        {knob(52, "FADER 16"), none(), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 46, 7},
    {"SONG 4", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps2},
    {"MOD", Side::Dark, 3, {
        {knob(92, "P1 LFO RATE"), knob(93, "P1 LFO DEPTH"), list(94, "P1 LFO TO")},
        {list(95, "P1 LFO WAVE"), knob(88, "P1 ATTACK"), knob(89, "P1 RELEASE")},
        {knob(90, "P1 ACCENT"), knob(91, "P1 PAN"), knob(160, "P2 LFO RATE")}},
     {66, 66, 66}},
    {"MOD 2", Side::Dark, 2, {
        {knob(161, "LFO DEPTH"), list(162, "LFO TO"), list(163, "LFO WAVE")},
        {knob(156, "ATTACK"), knob(157, "RELEASE"), knob(158, "ACCENT")}},
     {80, 80}},
    {"MOD 3", Side::Dark, 2, {
        {knob(159, "P2 PAN"), toggle(96, "P1 LFO SYNC"), toggle(97, "P1 LFO RESTART")},
        {toggle(164, "P2 LFO SYNC"), toggle(165, "P2 LFO RESTART"), none()}},
     {80, 60}},
    {"OSC", Side::Dark, 2, {
        {list(81, "P1 OSC1"), list(149, "P2 OSC1"), list(82, "P1 OSC2")},
        {list(150, "P2 OSC2"), list(83, "P1 OSC MOD"), list(151, "P2 OSC MOD")}},
     {80, 80}},
    {"OSC 2", Side::Dark, 2, {
        {list(84, "P1 MOTION SEQ"), list(152, "P2 MOTION SEQ"), list(86, "P1 EFFECT")},
        {list(154, "P2 EFFECT"), none(), none()}},
     {80, 80}},
    {"PLAY", Side::Dark, 1, {
        {knob(4, "TRANSPOSE"), none(), none()}},
     {90}},
    {"PATTERN", Side::Dark, 2, {
        {knob(1, "PATTERN"), knob(2, "TEMPO"), list(3, "SCALE")},
        {list(31, "PATTERN BANK"), list(30, "BAR"), list(7, "ROW")}},
     {80, 80}},
    {"PATTERN 2", Side::Dark, 2, {
        {knob(34, "SONG POSITION"), list(35, "SONG PAGE"), list(21, "METRONOME")},
        {choice(23, "START", "With MPC", "By Hand"), toggle(24, "PROTECT"), none()}},
     {80, 80}},
    {"SETUP", Side::Dark, 3, {
        {list(25, "MIDI KEYS"), list(26, "PART 1 CHANNEL"), list(27, "PART 2 CHANNEL")},
        {knob(28, "VELOCITY"), list(32, "KEYBOARD OCTAVE"), knob(29, "BEND RANGE")},
        {knob(22, "TUNE"), none(), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 30, 205, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Tribal Drumz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(206, 208, 210), rgb(158, 160, 161), rgb(16, 16, 18), rgb(53, 53, 55), rgb(163, 32, 58), rgb(255, 255, 255)},
    {rgb(206, 208, 210), rgb(158, 160, 161), rgb(16, 16, 18), rgb(53, 53, 55), rgb(163, 32, 58), rgb(255, 255, 255)},
    {rgb(113, 82, 86), rgb(57, 41, 44), rgb(31, 23, 24), rgb(224, 217, 218), rgb(207, 196, 198), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
constexpr Steps steps0 {130, 16};
constexpr Steps steps1 {98, 16};
constexpr Steps steps2 {177, 32};
constexpr Steps steps3 {209, 32};
constexpr Steps steps4 {241, 32};
constexpr Steps steps5 {273, 16};
constexpr Steps steps6 {289, 16};
constexpr Steps steps7 {305, 16};
constexpr Steps steps8 {321, 16};
constexpr Steps steps9 {337, 16};
constexpr Steps steps10 {63, 16};

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(15, "DIAL"), knob(82, "PART PITCH"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PANEL", Side::Dark, 3, {
        {knob(83, "PART MOD DEPTH"), knob(84, "PART MOD SPEED"), list(85, "PART MOD TYPE")},
        {knob(86, "PART DECAY"), knob(87, "PART LEVEL"), knob(88, "PART PAN")},
        {knob(89, "PART LOW BOOST"), knob(6, "DELAY DEPTH"), knob(7, "DELAY TIME")}},
     {66, 66, 66}},
    {"PANEL 2", Side::Dark, 3, {
        {knob(3, "SWING"), knob(9, "ACCENT"), toggle(26, "PATTERN SET")},
        {toggle(19, "RECORD"), toggle(18, "PLAY"), toggle(22, "ROLL")},
        {list(16, "MODE"), toggle(23, "ROW UP"), toggle(24, "ROW DOWN")}},
     {66, 46, 66}},
    {"PANEL 3", Side::Dark, 2, {
        {toggle(25, "WRITE"), toggle(20, "STOP"), toggle(21, "TAP / REST")},
        {toggle(93, "WAVE KEY"), toggle(95, "DELAY TYPE KEY"), toggle(94, "MOTION KEY")}},
     {60, 60}},
    {"PANEL 4", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps0},
    {"PANEL 5", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps1},
    {"PANEL 6", Side::Dark, 2, {
        {toggle(29, "SELECT LEFT"), toggle(30, "SELECT RIGHT"), toggle(27, "KEYBOARD")},
        {toggle(28, "SHIFT"), none(), none()}},
     {60, 60}},
    {"STEPS", Side::Dark, 2, {
        {list(92, "LANE"), knob(90, "PART LAST STEP"), toggle(91, "PART MUTE")},
        {toggle(96, "PART BEFORE"), toggle(97, "PART AFTER"), none()}},
     {80, 60}},
    {"STEPS 2", Side::Dark, 3, {
        {knob(114, "1"), knob(115, "2"), knob(116, "3")},
        {knob(117, "4"), knob(118, "5"), knob(119, "6")},
        {knob(120, "7"), knob(121, "8"), knob(122, "9")}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 114, 9},
    {"STEPS 3", Side::Dark, 3, {
        {knob(123, "10"), knob(124, "11"), knob(125, "12")},
        {knob(126, "13"), knob(127, "14"), knob(128, "15")},
        {knob(129, "16"), none(), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 123, 7},
    {"GRID 1", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps2},
    {"GRID 1B", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps3},
    {"GRID 1C", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps4},
    {"GRID 1D", Side::Dark, 1, {
        {toggle(81, "MUTE KEYS"), toggle(80, "SOLO"), toggle(34, "FOLLOW")}},
     {90}},
    {"GRID 2", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps5},
    {"GRID 2B", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps6},
    {"GRID 2C", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps7},
    {"GRID 2D", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps8},
    {"GRID 2E", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps9},
    {"SONG", Side::Dark, 1, {
        {list(46, "SONG LANE"), toggle(43, "SONG"), none()}},
     {90}},
    {"SONG 2", Side::Dark, 3, {
        {knob(47, "FADER 1"), knob(48, "FADER 2"), knob(49, "FADER 3")},
        {knob(50, "FADER 4"), knob(51, "FADER 5"), knob(52, "FADER 6")},
        {knob(53, "FADER 7"), knob(54, "FADER 8"), knob(55, "FADER 9")}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 47, 9},
    {"SONG 3", Side::Dark, 3, {
        {knob(56, "FADER 10"), knob(57, "FADER 11"), knob(58, "FADER 12")},
        {knob(59, "FADER 13"), knob(60, "FADER 14"), knob(61, "FADER 15")},
        {knob(62, "FADER 16"), none(), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 56, 7},
    {"SONG 4", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps10},
    {"MIX", Side::Dark, 3, {
        {knob(146, "S1 LEVEL"), knob(147, "S1 PAN"), knob(149, "S2 LEVEL")},
        {knob(150, "S2 PAN"), knob(152, "S3 LEVEL"), knob(153, "S3 PAN")},
        {knob(155, "S4 LEVEL"), knob(156, "S4 PAN"), knob(158, "N1 LEVEL")}},
     {66, 66, 66}},
    {"MIX 2", Side::Dark, 3, {
        {knob(159, "N1 PAN"), knob(161, "N2 LEVEL"), knob(162, "N2 PAN")},
        {knob(164, "CH LEVEL"), knob(165, "CH PAN"), knob(167, "OH LEVEL")},
        {knob(168, "OH PAN"), knob(170, "CR LEVEL"), knob(171, "CR PAN")}},
     {66, 66, 66}},
    {"MIX 3", Side::Dark, 3, {
        {knob(173, "CP LEVEL"), knob(174, "CP PAN"), knob(5, "TUNE ALL")},
        {toggle(148, "S1 MUTE"), toggle(151, "S2 MUTE"), toggle(154, "S3 MUTE")},
        {toggle(157, "S4 MUTE"), toggle(160, "N1 MUTE"), toggle(163, "N2 MUTE")}},
     {66, 46, 46}},
    {"MIX 4", Side::Dark, 2, {
        {toggle(166, "CH MUTE"), toggle(169, "OH MUTE"), toggle(172, "CR MUTE")},
        {toggle(175, "CP MUTE"), toggle(176, "ACCENT MUTE"), toggle(14, "RAW")}},
     {60, 60}},
    {"PADS", Side::Dark, 1, {
        {list(353, "LEARN"), none(), none()}},
     {90}},
    {"PART", Side::Dark, 2, {
        {list(79, "PART"), list(8, "DELAY TYPE"), toggle(11, "RING MOD 1")},
        {toggle(13, "RING MOD 2"), toggle(12, "CROSS MOD"), knob(10, "ACCENT LAST STEP")}},
     {80, 80}},
    {"PATTERN", Side::Dark, 2, {
        {knob(1, "PATTERN"), knob(2, "TEMPO"), list(4, "SCALE")},
        {list(41, "PATTERN BANK"), list(40, "BAR"), list(17, "ROW")}},
     {80, 80}},
    {"PATTERN 2", Side::Dark, 2, {
        {knob(44, "SONG POSITION"), list(45, "SONG PAGE"), list(31, "METRONOME")},
        {choice(32, "START", "With MPC", "By Hand"), toggle(33, "PROTECT"), none()}},
     {80, 80}},
    {"SETUP", Side::Dark, 2, {
        {list(35, "MIDI NOTES"), list(36, "MIDI CHANNEL"), knob(37, "VELOCITY")},
        {choice(38, "KNOBS", "Follow Pads", "Stay"), knob(39, "FIRST PAD"), list(42, "KEYBOARD OCTAVE")}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 32, 354, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

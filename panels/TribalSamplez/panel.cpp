// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Tribal Samplez, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(207, 208, 211), rgb(158, 160, 162), rgb(16, 16, 18), rgb(53, 53, 55), rgb(31, 102, 109), rgb(255, 255, 255)},
    {rgb(207, 208, 211), rgb(158, 160, 162), rgb(16, 16, 18), rgb(53, 53, 55), rgb(31, 102, 109), rgb(255, 255, 255)},
    {rgb(114, 82, 87), rgb(58, 41, 44), rgb(32, 23, 24), rgb(224, 217, 218), rgb(207, 196, 198), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(33, 116, 124)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
constexpr Files files {375, 367, 7, 382, 359, 357, 358, 360, 3};
constexpr Steps steps0 {134, 16};
constexpr Steps steps1 {102, 16};
constexpr Steps steps2 {181, 32};
constexpr Steps steps3 {213, 32};
constexpr Steps steps4 {245, 16};
constexpr Steps steps5 {261, 16};
constexpr Steps steps6 {277, 16};
constexpr Steps steps7 {293, 16};
constexpr Steps steps8 {309, 16};
constexpr Steps steps9 {325, 16};
constexpr Steps steps10 {341, 16};
constexpr Steps steps11 {67, 16};

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(19, "DIAL"), knob(86, "PART PITCH"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"FILES", Side::Files, 1, {
        {knob(383, "SAMPLE BANK"), none(), none()}},
     {62}, -1, nullptr, 138, nullptr, false, -1, 0, &files},
    {"PANEL", Side::Dark, 3, {
        {knob(87, "PART FILTER"), knob(88, "PART LEVEL"), knob(89, "PART PAN")},
        {knob(90, "PART START"), knob(91, "PART END"), toggle(92, "PART REVERSE")},
        {toggle(93, "PART EFFECT"), knob(6, "DELAY DEPTH"), knob(7, "DELAY TIME")}},
     {66, 66, 66}},
    {"PANEL 2", Side::Dark, 3, {
        {knob(11, "EFFECT EDIT 1"), knob(12, "EFFECT EDIT 2"), toggle(30, "PATTERN SET")},
        {toggle(23, "RECORD"), toggle(22, "PLAY"), toggle(26, "ROLL")},
        {toggle(8, "DELAY SYNC"), toggle(9, "DELAY MOTION"), toggle(13, "EFFECT MOTION")}},
     {66, 46, 46}},
    {"PANEL 3", Side::Dark, 3, {
        {list(20, "MODE"), toggle(27, "ROW UP"), toggle(28, "ROW DOWN")},
        {toggle(29, "WRITE"), toggle(24, "STOP"), toggle(25, "TAP / REST")},
        {toggle(97, "SAMPLE KEY"), toggle(99, "EFFECT TYPE KEY"), toggle(98, "MOTION KEY")}},
     {66, 46, 46}},
    {"PANEL 4", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps0},
    {"PANEL 5", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps1},
    {"PANEL 6", Side::Dark, 2, {
        {toggle(33, "SELECT LEFT"), toggle(34, "SELECT RIGHT"), toggle(31, "KEYBOARD")},
        {toggle(32, "SHIFT"), none(), none()}},
     {60, 60}},
    {"STEPS", Side::Dark, 2, {
        {list(96, "LANE"), knob(94, "PART LAST STEP"), toggle(95, "PART MUTE")},
        {toggle(100, "PART BEFORE"), toggle(101, "PART AFTER"), none()}},
     {80, 60}},
    {"STEPS 2", Side::Dark, 3, {
        {knob(118, "1"), knob(119, "2"), knob(120, "3")},
        {knob(121, "4"), knob(122, "5"), knob(123, "6")},
        {knob(124, "7"), knob(125, "8"), knob(126, "9")}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 118, 9},
    {"STEPS 3", Side::Dark, 3, {
        {knob(127, "10"), knob(128, "11"), knob(129, "12")},
        {knob(130, "13"), knob(131, "14"), knob(132, "15")},
        {knob(133, "16"), none(), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 127, 7},
    {"GRID 1", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps2},
    {"GRID 1B", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps3},
    {"GRID 1C", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps4},
    {"GRID 1D", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps5},
    {"GRID 1E", Side::Dark, 1, {
        {toggle(85, "MUTE KEYS"), toggle(84, "SOLO"), toggle(38, "FOLLOW")}},
     {90}},
    {"GRID 2", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps6},
    {"GRID 2B", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps7},
    {"GRID 2C", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps8},
    {"GRID 2D", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps9},
    {"GRID 2E", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps10},
    {"SAMPLE", Side::Dark, 3, {
        {knob(17, "SLICES"), knob(18, "SLICE SENS"), toggle(361, "SLOT BEFORE")},
        {toggle(362, "SLOT AFTER"), toggle(365, "PREVIEW"), toggle(363, "CLEAR SLOT")},
        {toggle(364, "NORMALIZE"), toggle(366, "RESAMPLE"), none()}},
     {66, 46, 46}},
    {"SONG", Side::Dark, 1, {
        {list(50, "SONG LANE"), toggle(47, "SONG"), none()}},
     {90}},
    {"SONG 2", Side::Dark, 3, {
        {knob(51, "FADER 1"), knob(52, "FADER 2"), knob(53, "FADER 3")},
        {knob(54, "FADER 4"), knob(55, "FADER 5"), knob(56, "FADER 6")},
        {knob(57, "FADER 7"), knob(58, "FADER 8"), knob(59, "FADER 9")}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 51, 9},
    {"SONG 3", Side::Dark, 3, {
        {knob(60, "FADER 10"), knob(61, "FADER 11"), knob(62, "FADER 12")},
        {knob(63, "FADER 13"), knob(64, "FADER 14"), knob(65, "FADER 15")},
        {knob(66, "FADER 16"), none(), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 60, 7},
    {"SONG 4", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps11},
    {"MIX", Side::Dark, 3, {
        {knob(150, "1 LEVEL"), knob(151, "1 PAN"), knob(153, "2 LEVEL")},
        {knob(154, "2 PAN"), knob(156, "3 LEVEL"), knob(157, "3 PAN")},
        {knob(159, "4 LEVEL"), knob(160, "4 PAN"), knob(162, "5 LEVEL")}},
     {66, 66, 66}},
    {"MIX 2", Side::Dark, 3, {
        {knob(163, "5 PAN"), knob(165, "6A LEVEL"), knob(166, "6A PAN")},
        {knob(168, "6B LEVEL"), knob(169, "6B PAN"), knob(171, "7A LEVEL")},
        {knob(172, "7A PAN"), knob(174, "7B LEVEL"), knob(175, "7B PAN")}},
     {66, 66, 66}},
    {"MIX 3", Side::Dark, 3, {
        {knob(177, "SL LEVEL"), knob(178, "SL PAN"), knob(14, "ACCENT")},
        {knob(5, "TUNE ALL"), knob(3, "SWING"), toggle(152, "1 MUTE")},
        {toggle(155, "2 MUTE"), toggle(158, "3 MUTE"), toggle(161, "4 MUTE")}},
     {66, 66, 46}},
    {"MIX 4", Side::Dark, 3, {
        {toggle(164, "5 MUTE"), toggle(167, "6A MUTE"), toggle(170, "6B MUTE")},
        {toggle(173, "7A MUTE"), toggle(176, "7B MUTE"), toggle(179, "SL MUTE")},
        {toggle(180, "ACCENT MUTE"), none(), none()}},
     {46, 46, 46}},
    {"PADS", Side::Dark, 1, {
        {list(374, "LEARN"), none(), none()}},
     {90}},
    {"PART", Side::Dark, 2, {
        {list(83, "PART"), list(10, "EFFECT TYPE"), choice(16, "ROLL TYPE", "2", "3", "4")},
        {knob(15, "ACCENT LAST STEP"), none(), none()}},
     {80, 80}},
    {"PATTERN", Side::Dark, 2, {
        {knob(1, "PATTERN"), knob(2, "TEMPO"), list(4, "SCALE")},
        {list(45, "PATTERN BANK"), list(44, "BAR"), list(21, "ROW")}},
     {80, 80}},
    {"PATTERN 2", Side::Dark, 2, {
        {knob(48, "SONG POSITION"), list(49, "SONG PAGE"), list(35, "METRONOME")},
        {choice(36, "START", "With MPC", "By Hand"), toggle(37, "PROTECT"), none()}},
     {80, 80}},
    {"SETUP", Side::Dark, 2, {
        {list(39, "MIDI NOTES"), list(40, "MIDI CHANNEL"), knob(41, "VELOCITY")},
        {choice(42, "KNOBS", "Follow Pads", "Stay"), knob(43, "FIRST PAD"), list(46, "KEYBOARD OCTAVE")}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 35, 384, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Tribal Groovez, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(208, 211, 213), rgb(160, 162, 164), rgb(16, 16, 18), rgb(53, 53, 55), rgb(16, 16, 18), rgb(255, 255, 255)},
    {rgb(208, 211, 213), rgb(160, 162, 164), rgb(16, 16, 18), rgb(53, 53, 55), rgb(16, 16, 18), rgb(255, 255, 255)},
    {rgb(115, 82, 87), rgb(58, 42, 44), rgb(32, 23, 24), rgb(224, 217, 218), rgb(207, 196, 198), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
constexpr Steps steps0 {138, 16};
constexpr Steps steps1 {106, 16};
constexpr Steps steps2 {186, 32};
constexpr Steps steps3 {218, 32};
constexpr Steps steps4 {250, 16};
constexpr Steps steps5 {266, 16};
constexpr Steps steps6 {282, 16};
constexpr Steps steps7 {298, 16};
constexpr Steps steps8 {314, 32};
constexpr Steps steps9 {346, 16};
constexpr Steps steps10 {362, 16};
constexpr Steps steps11 {67, 16};

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(92, "PART CUTOFF"), knob(93, "PART RESO"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PANEL", Side::Dark, 3, {
        {knob(19, "DIAL"), knob(86, "PART PITCH"), knob(87, "PART EG TIME")},
        {knob(88, "PART LEVEL"), knob(89, "PART PAN"), knob(94, "PART EG INT")},
        {knob(95, "PART DRIVE"), knob(6, "DELAY DEPTH"), knob(7, "DELAY TIME")}},
     {66, 66, 66}},
    {"PANEL 2", Side::Dark, 2, {
        {knob(11, "EFFECT EDIT 1"), knob(12, "EFFECT EDIT 2"), toggle(30, "PATTERN SET")},
        {toggle(23, "RECORD"), toggle(22, "PLAY"), toggle(26, "ROLL")}},
     {80, 60}},
    {"PANEL 3", Side::Dark, 3, {
        {toggle(8, "DELAY SYNC"), toggle(9, "DELAY MOTION"), toggle(13, "EFFECT MOTION")},
        {list(20, "MODE"), toggle(27, "ROW UP"), toggle(28, "ROW DOWN")},
        {toggle(29, "WRITE"), toggle(24, "STOP"), toggle(25, "TAP / REST")}},
     {46, 66, 46}},
    {"PANEL 4", Side::Dark, 2, {
        {toggle(100, "WAVE KEY"), toggle(102, "EFFECT TYPE KEY"), toggle(101, "MOTION KEY")},
        {toggle(103, "AMP EG KEY"), none(), none()}},
     {60, 60}},
    {"PANEL 5", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps0},
    {"PANEL 6", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps1},
    {"PANEL 7", Side::Dark, 2, {
        {toggle(33, "SELECT LEFT"), toggle(34, "SELECT RIGHT"), toggle(31, "KEYBOARD")},
        {toggle(32, "SHIFT"), none(), none()}},
     {60, 60}},
    {"STEPS", Side::Dark, 2, {
        {list(99, "LANE"), knob(97, "PART LAST STEP"), toggle(98, "PART MUTE")},
        {toggle(104, "PART BEFORE"), toggle(105, "PART AFTER"), none()}},
     {80, 60}},
    {"STEPS 2", Side::Dark, 3, {
        {knob(122, "1"), knob(123, "2"), knob(124, "3")},
        {knob(125, "4"), knob(126, "5"), knob(127, "6")},
        {knob(128, "7"), knob(129, "8"), knob(130, "9")}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 122, 9},
    {"STEPS 3", Side::Dark, 3, {
        {knob(131, "10"), knob(132, "11"), knob(133, "12")},
        {knob(134, "13"), knob(135, "14"), knob(136, "15")},
        {knob(137, "16"), none(), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 131, 7},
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
    {"GRID 1E", Side::Dark, 2, {
        {toggle(85, "MUTE KEYS"), toggle(84, "SOLO"), toggle(38, "FOLLOW")},
        {knob(96, "PART WAVE"), choice(90, "PART AMP EG", "Decay", "Held"), none()}},
     {60, 80}},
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
        {knob(154, "1 LEVEL"), knob(155, "1 PAN"), knob(157, "2 LEVEL")},
        {knob(158, "2 PAN"), knob(160, "3 LEVEL"), knob(161, "3 PAN")},
        {knob(163, "4 LEVEL"), knob(164, "4 PAN"), knob(166, "5A LEVEL")}},
     {66, 66, 66}},
    {"MIX 2", Side::Dark, 3, {
        {knob(167, "5A PAN"), knob(169, "5B LEVEL"), knob(170, "5B PAN")},
        {knob(172, "6A LEVEL"), knob(173, "6A PAN"), knob(175, "6B LEVEL")},
        {knob(176, "6B PAN"), knob(178, "S1 LEVEL"), knob(179, "S1 PAN")}},
     {66, 66, 66}},
    {"MIX 3", Side::Dark, 3, {
        {knob(181, "S2 LEVEL"), knob(182, "S2 PAN"), knob(14, "DRUM ACCENT")},
        {knob(16, "SYNTH ACCENT"), knob(3, "SWING"), knob(5, "TRANSPOSE")},
        {toggle(156, "1 MUTE"), toggle(159, "2 MUTE"), toggle(162, "3 MUTE")}},
     {66, 66, 46}},
    {"MIX 4", Side::Dark, 3, {
        {toggle(165, "4 MUTE"), toggle(168, "5A MUTE"), toggle(171, "5B MUTE")},
        {toggle(174, "6A MUTE"), toggle(177, "6B MUTE"), toggle(180, "S1 MUTE")},
        {toggle(183, "S2 MUTE"), toggle(184, "DRUM ACCENT MUTE"), toggle(185, "SYNTH ACCENT MUTE")}},
     {46, 46, 46}},
    {"PADS", Side::Dark, 1, {
        {list(378, "LEARN"), list(379, "BEND RANGE"), none()}},
     {90}},
    {"PART", Side::Dark, 2, {
        {list(83, "PART"), list(10, "EFFECT TYPE"), toggle(91, "PART EFFECT")},
        {choice(18, "ROLL TYPE", "2", "3", "4"), knob(15, "D ACCENT LAST STEP"), knob(17, "S ACCENT LAST STEP")}},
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
constexpr Spec panel {&theme, pages, 34, 380, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

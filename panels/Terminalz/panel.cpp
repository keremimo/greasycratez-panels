// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Terminalz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(62, 61, 61), rgb(37, 36, 36), rgb(255, 255, 255), rgb(194, 193, 193), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(62, 61, 61), rgb(37, 36, 36), rgb(255, 255, 255), rgb(194, 193, 193), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(62, 28, 32), rgb(31, 14, 16), rgb(17, 8, 9), rgb(213, 205, 206), rgb(189, 178, 179), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
constexpr short steps0_at[] {238, 239, 240, 235, 236, 237, 232, 233, 234};
constexpr Steps steps0 {0, 9, steps0_at};

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(49, "P1 CUTOFF"), knob(192, "JOYSTICK A-C"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"TERMINALZ", Side::Dark, 2, {
        {knob(193, "JOYSTICK B-D"), toggle(223, "CURSOR UP"), toggle(225, "CURSOR LEFT")},
        {toggle(226, "CURSOR RIGHT"), toggle(224, "CURSOR DOWN"), toggle(227, "VALUE INC")}},
     {80, 60}},
    {"TERMINALZ 2", Side::Dark, 2, {
        {toggle(228, "VALUE DEC"), toggle(229, "EXIT"), toggle(230, "JUMP")},
        {toggle(244, "COMPARE"), list(221, "LCD PAGE"), none()}},
     {60, 80}},
    {"TERMINALZ 3", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps0},
    {"TERMINALZ 4", Side::Dark, 3, {
        {toggle(241, "KEYPAD MINUS"), toggle(231, "KEYPAD 0"), toggle(242, "KEYPAD ENTER")},
        {knob(243, "VALUE DIAL"), knob(34, "P1 MIX ENV TIME"), knob(51, "P1 EXCITER")},
        {knob(52, "P1 ENV1 AMT"), knob(50, "P1 KEY TRACK"), knob(59, "P1 AMP TIME 1")}},
     {46, 66, 66}},
    {"TERMINALZ 5", Side::Dark, 3, {
        {knob(62, "P1 AMP TIME 4"), knob(42, "P1 SEQ TIME"), knob(39, "P1 SEQ START")},
        {knob(178, "P2 PART LEVEL"), knob(181, "P2 DETUNE"), knob(198, "FX1 MIX")},
        {knob(203, "FX2 MIX"), none(), none()}},
     {66, 66, 66}},
    {"PERF", Side::Dark, 3, {
        {toggle(85, "P1 PART ON"), knob(86, "P1 PART LEVEL"), knob(87, "P1 PART PAN")},
        {knob(88, "P1 TRANSPOSE"), knob(89, "P1 DETUNE"), knob(90, "P1 ZONE LOW")},
        {knob(91, "P1 ZONE HIGH"), choice(92, "P1 FX BUS", "FX 1", "FX 2", "Both"), toggle(177, "P2 PART ON")}},
     {66, 66, 66}},
    {"PERF 2", Side::Dark, 2, {
        {knob(179, "PART PAN"), knob(180, "TRANSPOSE"), knob(182, "ZONE LOW")},
        {knob(183, "ZONE HIGH"), choice(184, "FX BUS", "FX 1", "FX 2", "Both"), none()}},
     {80, 80}},
    {"PITCH", Side::Dark, 3, {
        {list(43, "P1 OCTAVE"), knob(48, "P1 GLIDE"), knob(47, "P1 VIBRATO")},
        {list(185, "VOICES"), knob(44, "P1 PITCH RAMP"), knob(45, "P1 RAMP TIME")},
        {knob(46, "P1 RAMP VEL"), list(186, "BEND RANGE"), list(135, "P2 OCTAVE")}},
     {66, 66, 66}},
    {"PITCH 2", Side::Dark, 3, {
        {knob(140, "P2 GLIDE"), knob(139, "P2 VIBRATO"), knob(187, "MASTER TUNE")},
        {knob(136, "P2 PITCH RAMP"), knob(137, "P2 RAMP TIME"), knob(138, "P2 RAMP VEL")},
        {knob(205, "PERF LEVEL"), none(), none()}},
     {66, 66, 66}},
    {"WAVES 1", Side::Dark, 3, {
        {knob(2, "A WAVE"), knob(3, "A LEVEL"), knob(4, "A SEMI")},
        {knob(5, "A FINE"), knob(6, "B WAVE"), knob(7, "B LEVEL")},
        {knob(8, "B SEMI"), knob(9, "B FINE"), knob(10, "C WAVE")}},
     {66, 66, 66}},
    {"WAVES 1B", Side::Dark, 3, {
        {knob(11, "C LEVEL"), knob(12, "C SEMI"), knob(13, "C FINE")},
        {knob(14, "D WAVE"), knob(15, "D LEVEL"), knob(16, "D SEMI")},
        {knob(17, "D FINE"), none(), none()}},
     {66, 66, 66}},
    {"WAVES 2", Side::Dark, 3, {
        {knob(94, "A WAVE"), knob(95, "A LEVEL"), knob(96, "A SEMI")},
        {knob(97, "A FINE"), knob(98, "B WAVE"), knob(99, "B LEVEL")},
        {knob(100, "B SEMI"), knob(101, "B FINE"), knob(102, "C WAVE")}},
     {66, 66, 66}},
    {"WAVES 2B", Side::Dark, 3, {
        {knob(103, "C LEVEL"), knob(104, "C SEMI"), knob(105, "C FINE")},
        {knob(106, "D WAVE"), knob(107, "D LEVEL"), knob(108, "D SEMI")},
        {knob(109, "D FINE"), none(), none()}},
     {66, 66, 66}},
    {"WAVE SEQ", Side::Dark, 3, {
        {toggle(220, "COPY TO RAM"), knob(207, "EDIT SEQUENCE"), knob(215, "SEQ LENGTH")},
        {list(218, "LOOP DIR"), knob(219, "LOOP REPEATS"), knob(216, "LOOP START")},
        {knob(217, "LOOP END"), knob(208, "EDIT STEP"), knob(209, "STEP WAVE")}},
     {66, 66, 66}},
    {"WAVE SEQ 2", Side::Dark, 2, {
        {knob(212, "LEVEL"), knob(210, "SEMI"), knob(211, "FINE")},
        {knob(213, "DURATION"), knob(214, "XFADE"), none()}},
     {80, 80}},
    {"SEQ CLOCK", Side::Dark, 2, {
        {choice(188, "SEQ SYNC", "Internal", "MPC"), knob(189, "SEQ TEMPO"), choice(190, "SEQ RUN", "Key", "Bar")},
        {choice(191, "FADE SHAPE", "Equal", "Linear"), list(40, "P1 SEQ MOD SRC"), knob(41, "P1 SEQ MOD AMT")}},
     {80, 80}},
    {"SEQ CLOCK 2", Side::Dark, 2, {
        {knob(131, "SEQ START"), knob(134, "SEQ TIME"), list(132, "SEQ MOD SRC")},
        {knob(133, "SEQ MOD AMT"), none(), none()}},
     {80, 80}},
    {"VECTOR 1", Side::Dark, 2, {
        {knob(28, "MIX TIME 1"), knob(29, "MIX TIME 2"), knob(30, "MIX TIME 3")},
        {knob(31, "MIX TIME 4"), list(1, "STRUCTURE"), list(32, "MIX LOOP")}},
     {80, 80}},
    {"VECTOR 1B", Side::Dark, 2, {
        {knob(33, "MIX REPEATS"), list(35, "MIX X SOURCE"), knob(36, "MIX X AMT")},
        {list(37, "MIX Y SOURCE"), knob(38, "MIX Y AMT"), none()}},
     {80, 80}},
    {"POINTS 1", Side::Dark, 2, {
        {knob(18, "POINT 0 A-C"), knob(19, "POINT 0 B-D"), knob(20, "POINT 1 A-C")},
        {knob(21, "POINT 1 B-D"), knob(22, "POINT 2 A-C"), knob(23, "POINT 2 B-D")}},
     {80, 80}},
    {"POINTS 1B", Side::Dark, 2, {
        {knob(24, "POINT 3 A-C"), knob(25, "POINT 3 B-D"), knob(26, "POINT 4 A-C")},
        {knob(27, "POINT 4 B-D"), none(), none()}},
     {80, 80}},
    {"VECTOR 2", Side::Dark, 2, {
        {knob(120, "MIX TIME 1"), knob(121, "MIX TIME 2"), knob(122, "MIX TIME 3")},
        {knob(123, "MIX TIME 4"), list(93, "STRUCTURE"), list(124, "MIX LOOP")}},
     {80, 80}},
    {"VECTOR 2B", Side::Dark, 2, {
        {knob(125, "MIX REPEATS"), knob(126, "MIX ENV TIME"), list(127, "MIX X SOURCE")},
        {knob(128, "MIX X AMT"), list(129, "MIX Y SOURCE"), knob(130, "MIX Y AMT")}},
     {80, 80}},
    {"POINTS 2", Side::Dark, 2, {
        {knob(110, "POINT 0 A-C"), knob(111, "POINT 0 B-D"), knob(112, "POINT 1 A-C")},
        {knob(113, "POINT 1 B-D"), knob(114, "POINT 2 A-C"), knob(115, "POINT 2 B-D")}},
     {80, 80}},
    {"POINTS 2B", Side::Dark, 2, {
        {knob(116, "POINT 3 A-C"), knob(117, "POINT 3 B-D"), knob(118, "POINT 4 A-C")},
        {knob(119, "POINT 4 B-D"), none(), none()}},
     {80, 80}},
    {"FILTER 1", Side::Dark, 2, {
        {list(53, "FILTER SRC 2"), knob(54, "FILTER AMT 2"), knob(78, "LFO1 DELAY")},
        {knob(79, "LFO1 FADE"), knob(75, "LFO1 RATE"), list(76, "LFO1 SHAPE")}},
     {80, 80}},
    {"FILTER 1B", Side::Dark, 2, {
        {knob(77, "LFO1 DEPTH"), toggle(80, "LFO1 SYNC"), knob(81, "LFO2 RATE")},
        {list(82, "LFO2 SHAPE"), knob(83, "LFO2 DEPTH"), toggle(84, "LFO2 SYNC")}},
     {80, 80}},
    {"AMP 1", Side::Dark, 3, {
        {knob(55, "AMP LEVEL 0"), knob(56, "AMP LEVEL 1"), knob(57, "AMP LEVEL 2")},
        {knob(58, "AMP LEVEL 3"), knob(60, "AMP TIME 2"), knob(61, "AMP TIME 3")},
        {knob(63, "AMP VELOCITY"), knob(64, "VEL > ATTACK"), none()}},
     {66, 66, 66}},
    {"ENV1 1", Side::Dark, 2, {
        {knob(65, "ENV1 LEVEL 0"), knob(66, "ENV1 LEVEL 1"), knob(67, "ENV1 LEVEL 2")},
        {knob(68, "ENV1 LEVEL 3"), knob(70, "ENV1 TIME 1"), knob(71, "ENV1 TIME 2")}},
     {80, 80}},
    {"ENV1 1B", Side::Dark, 2, {
        {knob(72, "ENV1 TIME 3"), knob(73, "ENV1 TIME 4"), knob(69, "ENV1 LEVEL 4")},
        {knob(74, "ENV1 VELOCITY"), none(), none()}},
     {80, 80}},
    {"FILTER 2", Side::Dark, 3, {
        {knob(141, "CUTOFF"), knob(142, "KEY TRACK"), knob(143, "EXCITER")},
        {knob(144, "ENV1 AMT"), list(145, "FILTER SRC 2"), knob(146, "FILTER AMT 2")},
        {knob(170, "LFO1 DELAY"), knob(171, "LFO1 FADE"), knob(167, "LFO1 RATE")}},
     {66, 66, 66}},
    {"FILTER 2B", Side::Dark, 3, {
        {list(168, "LFO1 SHAPE"), knob(169, "LFO1 DEPTH"), toggle(172, "LFO1 SYNC")},
        {knob(173, "LFO2 RATE"), list(174, "LFO2 SHAPE"), knob(175, "LFO2 DEPTH")},
        {toggle(176, "LFO2 SYNC"), none(), none()}},
     {66, 66, 46}},
    {"AMP 2", Side::Dark, 2, {
        {knob(147, "AMP LEVEL 0"), knob(148, "AMP LEVEL 1"), knob(149, "AMP LEVEL 2")},
        {knob(150, "AMP LEVEL 3"), knob(151, "AMP TIME 1"), knob(152, "AMP TIME 2")}},
     {80, 80}},
    {"AMP 2B", Side::Dark, 2, {
        {knob(153, "AMP TIME 3"), knob(154, "AMP TIME 4"), knob(155, "AMP VELOCITY")},
        {knob(156, "VEL > ATTACK"), none(), none()}},
     {80, 80}},
    {"ENV1 2", Side::Dark, 2, {
        {knob(157, "ENV1 LEVEL 0"), knob(158, "ENV1 LEVEL 1"), knob(159, "ENV1 LEVEL 2")},
        {knob(160, "ENV1 LEVEL 3"), knob(162, "ENV1 TIME 1"), knob(163, "ENV1 TIME 2")}},
     {80, 80}},
    {"ENV1 2B", Side::Dark, 2, {
        {knob(164, "ENV1 TIME 3"), knob(165, "ENV1 TIME 4"), knob(161, "ENV1 LEVEL 4")},
        {knob(166, "ENV1 VELOCITY"), none(), none()}},
     {80, 80}},
    {"FX", Side::Dark, 3, {
        {list(194, "FX1 TYPE"), knob(195, "FX1 PARAM A"), knob(196, "FX1 PARAM B")},
        {knob(197, "FX1 PARAM C"), list(199, "FX2 TYPE"), knob(200, "FX2 PARAM A")},
        {knob(201, "FX2 PARAM B"), knob(202, "FX2 PARAM C"), choice(204, "FX ROUTING", "Series", "Parallel")}},
     {66, 66, 66}},
    {"PERFORM", Side::Dark, 1, {
        {knob(206, "PERFORMANCE"), choice(222, "EDIT PART", "Part 1", "Part 2"), none()}},
     {90}}};
constexpr Spec panel {&theme, pages, 39, 245, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Ladderz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(50, 49, 51), rgb(27, 27, 28), rgb(255, 255, 255), rgb(190, 190, 190), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(50, 49, 51), rgb(27, 27, 28), rgb(255, 255, 255), rgb(190, 190, 190), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(57, 24, 28), rgb(29, 12, 14), rgb(16, 7, 8), rgb(211, 204, 205), rgb(188, 176, 178), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 54, 55, 56, 57, at); }
void env1(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 58, 59, 60, 61, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(1, "CUTOFF"), knob(2, "EMPHASIS"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"LADDERZ", Side::Dark, 2, {
        {list(181, "VOICES"), knob(3, "CONTOUR"), knob(4, "KEY FOLLOW")},
        {knob(5, "VCO 1"), knob(6, "VCO 2"), knob(7, "VCO 3")}},
     {80, 80}},
    {"LADDERZ 2", Side::Dark, 2, {
        {knob(8, "FEEDBACK"), knob(9, "DRIVE"), knob(10, "GLIDE")},
        {knob(11, "SPRING"), none(), none()}},
     {80, 80}},
    {"OSC", Side::Dark, 3, {
        {list(12, "VCO 1 RANGE"), list(13, "VCO 1 WAVE"), knob(14, "VCO 1 WIDTH")},
        {knob(15, "DRIFT"), list(16, "VCO 2 RANGE"), list(17, "VCO 2 WAVE")},
        {knob(18, "VCO 2 TUNE"), knob(19, "VCO 2 FINE"), list(20, "VCO 3 RANGE")}},
     {66, 66, 66}},
    {"OSC 2", Side::Dark, 3, {
        {list(21, "VCO 3 WAVE"), knob(22, "VCO 3 TUNE"), knob(23, "VCO 3 FINE")},
        {list(24, "SYNC"), knob(25, "VCO 3 FM"), choice(26, "FM TYPE", "Expo", "Linear")},
        {toggle(27, "VCO 3 KEYS"), none(), none()}},
     {66, 66, 46}},
    {"MIX", Side::Dark, 2, {
        {knob(28, "VCO 2 WIDTH"), knob(29, "VCO 3 WIDTH"), knob(30, "WIDTH MOD")},
        {knob(31, "WIDTH RATE"), knob(32, "NOISE"), knob(33, "NOISE COLOR")}},
     {80, 80}},
    {"MIX 2", Side::Dark, 2, {
        {knob(34, "RING MOD"), list(35, "RING INPUT"), knob(36, "BIAS")},
        {knob(37, "LOOP TONE"), choice(38, "LOOP PHASE", "Normal", "Flipped"), knob(39, "VCA DRIVE")}},
     {80, 80}},
    {"FILTER", Side::Dark, 3, {
        {list(40, "CIRCUIT"), knob(41, "BASS KEEP"), knob(42, "VCO 3 > LOW")},
        {knob(43, "VELO > LOW"), knob(44, "HIGH PASS"), knob(45, "HP EMPHASIS")},
        {knob(46, "HP CONTOUR"), knob(47, "HP KEY"), list(48, "COUPLER")}},
     {66, 66, 66}},
    {"FILTER 2", Side::Dark, 2, {
        {knob(49, "BAND WIDTH"), knob(50, "VELO > LOUD"), knob(51, "PRESS > LOW")},
        {list(52, "WHEEL TO"), list(53, "BEND"), none()}},
     {80, 80}},
    {"ENV", Side::Dark, 2, {
        {knob(54, "ATTACK"), knob(55, "DECAY"), knob(56, "SUSTAIN")},
        {knob(57, "RELEASE"), none(), none()}},
     {66, 66}, -1, env0, 64},
    {"ENV 2", Side::Dark, 2, {
        {knob(58, "ATTACK"), knob(59, "DECAY"), knob(60, "SUSTAIN")},
        {knob(61, "RELEASE"), none(), none()}},
     {66, 66}, -1, env1, 64},
    {"ENV 3", Side::Dark, 3, {
        {knob(62, "AR ATTACK"), knob(63, "AR RELEASE"), knob(64, "AR > PITCH")},
        {knob(65, "AR > VCO 2"), choice(66, "TRIGGER", "Single", "Multi"), knob(67, "FILT DELAY")},
        {choice(68, "REPEAT", "Off", "LFO"), knob(69, "KEYS > TIME"), none()}},
     {66, 66, 66}},
    {"FILT ENV", Side::Dark, 3, {
        {toggle(186, "PITCH"), toggle(187, "VCO 2"), toggle(188, "WIDTH")},
        {toggle(189, "LOW PASS"), toggle(190, "HIGH PASS"), toggle(191, "EMPHASIS")},
        {toggle(192, "LEVEL"), toggle(193, "PAN"), none()}},
     {46, 46, 46}},
    {"AR ENV", Side::Dark, 3, {
        {toggle(194, "PITCH"), toggle(195, "VCO 2"), toggle(196, "WIDTH")},
        {toggle(197, "LOW PASS"), toggle(198, "HIGH PASS"), toggle(199, "EMPHASIS")},
        {toggle(200, "LEVEL"), toggle(201, "PAN"), none()}},
     {46, 46, 46}},
    {"LFO", Side::Dark, 3, {
        {toggle(202, "PITCH"), toggle(203, "VCO 2"), toggle(204, "WIDTH")},
        {toggle(205, "LOW PASS"), toggle(206, "HIGH PASS"), toggle(207, "EMPHASIS")},
        {toggle(208, "LEVEL"), toggle(209, "PAN"), none()}},
     {46, 46, 46}},
    {"S+H", Side::Dark, 3, {
        {toggle(210, "PITCH"), toggle(211, "VCO 2"), toggle(212, "WIDTH")},
        {toggle(213, "LOW PASS"), toggle(214, "HIGH PASS"), toggle(215, "EMPHASIS")},
        {toggle(216, "LEVEL"), toggle(217, "PAN"), none()}},
     {46, 46, 46}},
    {"VCO 3", Side::Dark, 3, {
        {toggle(218, "PITCH"), toggle(219, "VCO 2"), toggle(220, "WIDTH")},
        {toggle(221, "LOW PASS"), toggle(222, "HIGH PASS"), toggle(223, "EMPHASIS")},
        {toggle(224, "LEVEL"), toggle(225, "PAN"), none()}},
     {46, 46, 46}},
    {"NOISE", Side::Dark, 3, {
        {toggle(226, "PITCH"), toggle(227, "VCO 2"), toggle(228, "WIDTH")},
        {toggle(229, "LOW PASS"), toggle(230, "HIGH PASS"), toggle(231, "EMPHASIS")},
        {toggle(232, "LEVEL"), toggle(233, "PAN"), none()}},
     {46, 46, 46}},
    {"VELOCITY", Side::Dark, 3, {
        {toggle(234, "PITCH"), toggle(235, "VCO 2"), toggle(236, "WIDTH")},
        {toggle(237, "LOW PASS"), toggle(238, "HIGH PASS"), toggle(239, "EMPHASIS")},
        {toggle(240, "LEVEL"), toggle(241, "PAN"), none()}},
     {46, 46, 46}},
    {"PRESS", Side::Dark, 3, {
        {toggle(242, "PITCH"), toggle(243, "VCO 2"), toggle(244, "WIDTH")},
        {toggle(245, "LOW PASS"), toggle(246, "HIGH PASS"), toggle(247, "EMPHASIS")},
        {toggle(248, "LEVEL"), toggle(249, "PAN"), none()}},
     {46, 46, 46}},
    {"PATCH", Side::Dark, 3, {
        {toggle(250, "CLASSIC"), toggle(251, "REPATCH"), toggle(252, "CLEAR PINS")},
        {knob(182, "PINS CONTOURS"), knob(183, "PINS LFO + S+H"), knob(184, "PINS VCO 3 + NOISE")},
        {knob(185, "PINS TOUCH"), none(), none()}},
     {46, 66, 66}},
    {"CABLES", Side::Dark, 3, {
        {list(70, "C1 FROM"), list(71, "C1 TO"), knob(72, "C1 AMOUNT")},
        {knob(73, "C1 LAG"), list(74, "C2 FROM"), list(75, "C2 TO")},
        {knob(76, "C2 AMOUNT"), knob(77, "C2 LAG"), list(78, "C3 FROM")}},
     {66, 66, 66}},
    {"CABLES 2", Side::Dark, 3, {
        {list(79, "C3 TO"), knob(80, "C3 AMOUNT"), knob(81, "C3 LAG")},
        {list(82, "C4 FROM"), list(83, "C4 TO"), knob(84, "C4 AMOUNT")},
        {knob(85, "C4 LAG"), none(), none()}},
     {66, 66, 66}},
    {"MOD", Side::Dark, 3, {
        {knob(86, "LFO RATE"), list(87, "LFO SHAPE"), list(88, "LFO SYNC")},
        {knob(89, "LFO DELAY"), knob(90, "LFO > PITCH"), knob(91, "LFO > LOW")},
        {knob(92, "LFO > LEVEL"), knob(93, "WHEEL LFO"), choice(94, "S+H INPUT", "Noise", "VCO 3", "LFO")}},
     {66, 66, 66}},
    {"MOD 2", Side::Dark, 3, {
        {list(95, "CLOCK"), knob(96, "LAG"), knob(97, "> PAN")},
        {knob(98, "> PITCH"), knob(99, "> VCO 2"), knob(100, "> LOW")},
        {knob(101, "> WIDTH"), none(), none()}},
     {66, 66, 66}},
    {"SEQ", Side::Dark, 3, {
        {list(102, "SEQ RUN"), list(103, "SEQ STEP"), knob(104, "SEQ GATE")},
        {knob(105, "SEQ SWING"), list(106, "SEQ LENGTH"), list(107, "SEQ ORDER")},
        {knob(108, "SLIDE TIME"), list(109, "ARP OCTAVES"), list(110, "ROW B TO")}},
     {66, 66, 66}},
    {"SEQ 2", Side::Dark, 2, {
        {knob(111, "B AMOUNT"), knob(112, "B LAG"), list(113, "C TO")},
        {knob(114, "C AMOUNT"), knob(115, "C LAG"), none()}},
     {80, 80}},
    {"STEPS 1-4", Side::Dark, 3, {
        {knob(116, "S1 PITCH"), knob(117, "S1 ROW B"), knob(118, "S1 ROW C")},
        {list(119, "S1 GATE"), knob(120, "S2 PITCH"), knob(121, "S2 ROW B")},
        {knob(122, "S2 ROW C"), list(123, "S2 GATE"), knob(124, "S3 PITCH")}},
     {66, 66, 66}},
    {"STEPS 1-4B", Side::Dark, 3, {
        {knob(125, "S3 ROW B"), knob(126, "S3 ROW C"), list(127, "S3 GATE")},
        {knob(128, "S4 PITCH"), knob(129, "S4 ROW B"), knob(130, "S4 ROW C")},
        {list(131, "S4 GATE"), none(), none()}},
     {66, 66, 66}},
    {"STEPS 5-8", Side::Dark, 3, {
        {knob(132, "S5 PITCH"), knob(133, "S5 ROW B"), knob(134, "S5 ROW C")},
        {list(135, "S5 GATE"), knob(136, "S6 PITCH"), knob(137, "S6 ROW B")},
        {knob(138, "S6 ROW C"), list(139, "S6 GATE"), knob(140, "S7 PITCH")}},
     {66, 66, 66}},
    {"STEPS 5-8B", Side::Dark, 3, {
        {knob(141, "S7 ROW B"), knob(142, "S7 ROW C"), list(143, "S7 GATE")},
        {knob(144, "S8 PITCH"), knob(145, "S8 ROW B"), knob(146, "S8 ROW C")},
        {list(147, "S8 GATE"), none(), none()}},
     {66, 66, 66}},
    {"FX", Side::Dark, 2, {
        {knob(148, "SPRING DECAY"), knob(149, "SPRING TONE"), knob(150, "TENSION")},
        {knob(151, "ECHO"), list(152, "ECHO TIME"), knob(153, "ECHO REPEAT")}},
     {80, 80}},
    {"FX 2", Side::Dark, 2, {
        {knob(154, "ECHO TONE"), knob(155, "SHIFTER"), knob(156, "SHIFT")},
        {choice(157, "SHIFT WAY", "Up", "Down", "Stereo"), knob(158, "SHIFT REPEAT"), none()}},
     {80, 80}},
    {"BANK", Side::Dark, 3, {
        {knob(159, "BELOW 90"), knob(160, "125 HZ"), knob(161, "175 HZ")},
        {knob(162, "250 HZ"), knob(163, "350 HZ"), knob(164, "500 HZ")},
        {knob(165, "700 HZ"), knob(166, "1.0K"), knob(167, "1.4K")}},
     {66, 66, 66}},
    {"BANK 2", Side::Dark, 3, {
        {knob(168, "2.0K"), knob(169, "2.8K"), knob(170, "4.0K")},
        {knob(171, "5.6K"), knob(172, "ABOVE 7.5K"), knob(173, "MIX")},
        {knob(174, "SPREAD"), none(), none()}},
     {66, 66, 66}},
    {"PLAY", Side::Dark, 2, {
        {choice(175, "PRIORITY", "Last", "Low", "High"), choice(176, "GLIDE MODE", "Always", "Legato"), knob(177, "FINE TUNE")},
        {list(178, "OCTAVE"), knob(179, "STACK DETUNE"), knob(180, "STEREO SPREAD")}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 36, 253, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

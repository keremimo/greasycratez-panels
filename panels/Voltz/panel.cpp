// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Voltz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(35, 36, 40), rgb(14, 16, 19), rgb(255, 255, 255), rgb(186, 186, 188), rgb(235, 116, 53), rgb(16, 16, 18)},
    {rgb(35, 36, 40), rgb(14, 16, 19), rgb(255, 255, 255), rgb(186, 186, 188), rgb(235, 116, 53), rgb(16, 16, 18)},
    {rgb(52, 20, 25), rgb(26, 10, 13), rgb(14, 6, 7), rgb(210, 203, 204), rgb(186, 175, 177), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(235, 116, 53)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(1, "TIMBRE"), knob(113, "SPARK AMT"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"VOLTZ", Side::Dark, 2, {
        {toggle(112, "SPARK"), knob(2, "SYMMETRY"), list(3, "WAVE")},
        {list(4, "OCTAVE"), knob(5, "MOD FREQ"), knob(6, "MOD INDEX")}},
     {80, 80}},
    {"VOLTZ 2", Side::Dark, 2, {
        {list(7, "MOD TYPE"), list(8, "MOD WAVE"), knob(9, "LPG 1")},
        {knob(10, "LPG 2"), knob(11, "VACTROL"), none()}},
     {80, 80}},
    {"OSC", Side::Dark, 3, {
        {knob(12, "WAVE MORPH"), knob(13, "FINE TUNE"), knob(14, "SUB OSC")},
        {knob(15, "VCO DRIFT"), list(16, "FOLD STAGE"), knob(17, "WARP")},
        {knob(18, "OVERDRIVE"), knob(19, "TONE TILT"), list(20, "MOD RANGE")}},
     {66, 66, 66}},
    {"OSC 2", Side::Dark, 3, {
        {knob(21, "MOD FINE"), list(22, "HARD SYNC"), knob(23, "MOD SELF")},
        {knob(24, "C->M FM"), knob(25, "AM DEPTH"), knob(26, "TIMBRE FM")},
        {knob(27, "VEL TIMBRE"), none(), none()}},
     {66, 66, 66}},
    {"LPG", Side::Dark, 3, {
        {list(28, "LPG 1 MODE"), list(29, "LPG 1 IN"), list(30, "LPG 1 ENV")},
        {knob(31, "LPG 1 PAN"), list(32, "LPG 2 MODE"), list(33, "LPG 2 IN")},
        {list(34, "LPG 2 ENV"), knob(35, "LPG 2 PAN"), knob(36, "STRIKE RING")}},
     {66, 66, 66}},
    {"LPG 2", Side::Dark, 3, {
        {list(37, "OPTO CURVE"), knob(38, "PING FORCE"), knob(39, "VEL GATE")},
        {knob(40, "LPG 1 BIAS"), knob(41, "LPG 2 BIAS"), knob(42, "GATE CROSS")},
        {knob(43, "OUTPUT DRIVE"), none(), none()}},
     {66, 66, 66}},
    {"SEQ", Side::Dark, 3, {
        {toggle(117, "C.PI"), toggle(118, "TIMB"), toggle(119, "SYMM")},
        {toggle(120, "M.FR"), toggle(121, "M.IN"), toggle(122, "LPG")},
        {toggle(123, "LPG"), toggle(124, "TIME"), none()}},
     {46, 46, 46}},
    {"ENV", Side::Dark, 3, {
        {toggle(125, "C.PI"), toggle(126, "TIMB"), toggle(127, "SYMM")},
        {toggle(128, "M.FR"), toggle(129, "M.IN"), toggle(130, "LPG")},
        {toggle(131, "LPG"), toggle(132, "TIME"), none()}},
     {46, 46, 46}},
    {"PUL", Side::Dark, 3, {
        {toggle(133, "C.PI"), toggle(134, "TIMB"), toggle(135, "SYMM")},
        {toggle(136, "M.FR"), toggle(137, "M.IN"), toggle(138, "LPG")},
        {toggle(139, "LPG"), toggle(140, "TIME"), none()}},
     {46, 46, 46}},
    {"UNC", Side::Dark, 3, {
        {toggle(141, "C.PI"), toggle(142, "TIMB"), toggle(143, "SYMM")},
        {toggle(144, "M.FR"), toggle(145, "M.IN"), toggle(146, "LPG")},
        {toggle(147, "LPG"), toggle(148, "TIME"), none()}},
     {46, 46, 46}},
    {"MOD", Side::Dark, 3, {
        {toggle(149, "C.PI"), toggle(150, "TIMB"), toggle(151, "SYMM")},
        {toggle(152, "M.FR"), toggle(153, "M.IN"), toggle(154, "LPG")},
        {toggle(155, "LPG"), toggle(156, "TIME"), none()}},
     {46, 46, 46}},
    {"TOU", Side::Dark, 3, {
        {toggle(157, "C.PI"), toggle(158, "TIMB"), toggle(159, "SYMM")},
        {toggle(160, "M.FR"), toggle(161, "M.IN"), toggle(162, "LPG")},
        {toggle(163, "LPG"), toggle(164, "TIME"), none()}},
     {46, 46, 46}},
    {"INV", Side::Dark, 3, {
        {toggle(165, "C.PI"), toggle(166, "TIMB"), toggle(167, "SYMM")},
        {toggle(168, "M.FR"), toggle(169, "M.IN"), toggle(170, "LPG")},
        {toggle(171, "LPG"), toggle(172, "TIME"), none()}},
     {46, 46, 46}},
    {"ORB", Side::Dark, 3, {
        {toggle(173, "C.PI"), toggle(174, "TIMB"), toggle(175, "SYMM")},
        {toggle(176, "M.FR"), toggle(177, "M.IN"), toggle(178, "LPG")},
        {toggle(179, "LPG"), toggle(180, "TIME"), none()}},
     {46, 46, 46}},
    {"PATCH", Side::Dark, 3, {
        {toggle(116, "CLASSIC PATCH"), toggle(115, "REPATCH"), toggle(114, "CLEAR PINS")},
        {knob(44, "SEQ / ENV"), knob(45, "PULS / RND"), knob(46, "MOD / TCH")},
        {knob(47, "INV / ORB"), none(), none()}},
     {46, 66, 66}},
    {"CABLES", Side::Dark, 3, {
        {list(48, "C1 SOURCE"), list(49, "C1 TARGET"), knob(50, "C1 AMOUNT")},
        {knob(51, "C1 SLEW"), list(52, "C2 SOURCE"), list(53, "C2 TARGET")},
        {knob(54, "C2 AMOUNT"), knob(55, "C2 SLEW"), list(56, "C3 SOURCE")}},
     {66, 66, 66}},
    {"CABLES 2", Side::Dark, 3, {
        {list(57, "C3 TARGET"), knob(58, "C3 AMOUNT"), knob(59, "C3 SLEW")},
        {list(60, "C4 SOURCE"), list(61, "C4 TARGET"), knob(62, "C4 AMOUNT")},
        {knob(63, "C4 SLEW"), none(), none()}},
     {66, 66, 66}},
    {"SEQ 2", Side::Dark, 3, {
        {knob(64, "STEP 1"), knob(65, "STEP 2"), knob(66, "STEP 3")},
        {knob(67, "STEP 4"), knob(68, "STEP 5"), list(69, "STEPS")},
        {list(70, "QUANTIZE"), list(71, "SEQ DIR"), list(72, "SEQ TRIG")}},
     {66, 66, 66}},
    {"SEQ 3", Side::Dark, 3, {
        {list(73, "SEQ DIV"), knob(74, "SEQ GLIDE"), knob(75, "SEQ->PITCH")},
        {list(76, "TOUCH ARP"), list(77, "ARP RATE"), list(78, "PRESET V")},
        {list(79, "INVERTER"), none(), none()}},
     {66, 66, 66}},
    {"MOD 2", Side::Dark, 3, {
        {list(80, "PULSER"), knob(81, "PERIOD"), list(82, "PULS SYNC")},
        {knob(83, "PULS SHAPE"), list(84, "ENV MODE"), knob(85, "ATTACK")},
        {knob(86, "SUSTAIN"), knob(87, "DECAY"), knob(88, "RAND RATE")}},
     {66, 66, 66}},
    {"MOD 3", Side::Dark, 3, {
        {list(89, "RAND TYPE"), knob(90, "RAND SMOOTH"), list(91, "RAND TRIG")},
        {knob(92, "GRAVITY"), knob(93, "CHAOS"), knob(94, "ORBIT DAMP")},
        {list(95, "ORBIT KICK"), none(), none()}},
     {66, 66, 66}},
    {"FX", Side::Dark, 3, {
        {knob(96, "SPRING MIX"), knob(97, "SPRING DEC"), knob(98, "TANK BOING")},
        {knob(99, "SPRING TONE"), knob(100, "DELAY MIX"), list(101, "DELAY TIME")},
        {knob(102, "DELAY FB"), knob(103, "DELAY TONE"), knob(104, "LOW")}},
     {66, 66, 66}},
    {"FX 2", Side::Dark, 3, {
        {knob(105, "MID"), knob(106, "HIGH"), knob(107, "WIDTH")},
        {list(108, "VOICES"), knob(109, "PORTAMENTO"), list(110, "BEND RANGE")},
        {list(111, "HOLD DRONE"), none(), none()}},
     {66, 66, 66}},
    {"BENT", Side::Board, 3, {
        {knob(181, "VACTROL AGE"), knob(182, "RAIL SAG"), knob(183, "FOLD BLEED")},
        {knob(184, "PIN X-TALK"), knob(185, "SPRING KICK"), knob(186, "CLOCK DRIFT")},
        {list(187, "OPTO TYPE"), toggle(188, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 25, 189, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

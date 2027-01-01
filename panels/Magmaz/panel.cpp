// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Magmaz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(52, 46, 44), rgb(29, 23, 22), rgb(255, 255, 255), rgb(190, 189, 188), rgb(147, 111, 86), rgb(255, 255, 255)},
    {rgb(52, 46, 44), rgb(29, 23, 22), rgb(255, 255, 255), rgb(190, 189, 188), rgb(147, 111, 86), rgb(255, 255, 255)},
    {rgb(58, 22, 26), rgb(29, 11, 13), rgb(16, 6, 7), rgb(212, 204, 205), rgb(188, 176, 177), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 13, 14, 15, 16, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(9, "CUTOFF"), knob(10, "RESO"), knob(0, "LEVEL")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"LAVA", Side::Dark, 3, {
        {toggle(62, "V1 ON"), list(65, "V1 WAVE"), toggle(66, "V2 ON")},
        {list(69, "V2 WAVE"), toggle(70, "V3 ON"), list(73, "V3 WAVE")},
        {toggle(74, "V4 ON"), list(77, "V4 WAVE"), toggle(78, "V5 ON")}},
     {66, 66, 66}},
    {"LAVA 2", Side::Dark, 2, {
        {list(81, "V5 WAVE"), list(26, "VOICE MODE"), knob(1, "HAZE")},
        {knob(2, "MAGMA"), knob(3, "TREMOR"), knob(4, "EMBER")}},
     {80, 80}},
    {"LAVA 3", Side::Dark, 2, {
        {knob(5, "ASH"), knob(6, "SCREE"), knob(7, "DUSK")},
        {knob(8, "RUINS"), toggle(132, "MPE ON"), none()}},
     {80, 80}},
    {"MPE", Side::Dark, 2, {
        {toggle(131, "PARAMETER LOCK"), list(133, "ZONE"), list(134, "CHANNELS")},
        {knob(135, "BEND RANGE"), toggle(136, "PERF PARAM LOCK"), toggle(137, "PRESS ON")}},
     {80, 80}},
    {"MPE 2", Side::Dark, 2, {
        {list(138, "PRESS DEST"), knob(139, "PRESS DEPTH"), toggle(140, "SLIDE ON")},
        {list(141, "SLIDE DEST"), knob(142, "SLIDE DEPTH"), none()}},
     {80, 80}},
    {"VOICES", Side::Dark, 3, {
        {knob(63, "V1 LEVEL"), list(64, "V1 OCTAVE"), knob(67, "V2 LEVEL")},
        {list(68, "V2 OCTAVE"), knob(71, "V3 LEVEL"), list(72, "V3 OCTAVE")},
        {knob(75, "V4 LEVEL"), list(76, "V4 OCTAVE"), none()}},
     {66, 66, 66}},
    {"SOURCE", Side::Dark, 3, {
        {knob(79, "V5 LEVEL"), list(80, "V5 OCTAVE"), knob(53, "OSC LEVEL")},
        {knob(54, "SUB LEVEL"), choice(55, "SUB WAVE", "Sine", "Square"), choice(56, "SUB OCTAVE", "-1", "-2")},
        {knob(57, "NOISE"), knob(58, "NOISE COLOR"), knob(39, "PHASE")}},
     {66, 66, 66}},
    {"SOURCE 2", Side::Dark, 2, {
        {choice(61, "RUINS POS", "Post", "Pre"), choice(11, "FILTER", "Low", "Band"), knob(12, "KEY TRACK")},
        {knob(59, "TUNE"), knob(60, "KEY DRIFT"), none()}},
     {80, 80}},
    {"ENV", Side::Dark, 2, {
        {knob(13, "ATTACK"), knob(14, "DECAY"), knob(15, "SUSTAIN")},
        {knob(16, "RELEASE"), knob(28, "MOD ATTACK"), knob(29, "MOD DECAY")}},
     {66, 66}, -1, env0, 64},
    {"ENV 2", Side::Dark, 3, {
        {knob(30, "MOD SUSTAIN"), knob(31, "MOD REL"), knob(32, "AMP TRACK")},
        {toggle(33, "AMP LOOP"), toggle(36, "ENV CLOCK"), knob(34, "MOD TRACK")},
        {toggle(35, "MOD LOOP"), none(), none()}},
     {66, 66, 46}},
    {"MOD", Side::Dark, 3, {
        {knob(17, "LFO RATE"), list(19, "LFO SHAPE"), knob(20, "LFO TRACK")},
        {choice(18, "LFO RANGE", "Slow", "Fast"), knob(42, "ENV LFO"), toggle(37, "LFO CLOCK")},
        {toggle(38, "LFO RETRIG"), knob(41, "ENV CUTOFF"), knob(40, "ENV PHASE")}},
     {66, 66, 66}},
    {"MOD 2", Side::Dark, 2, {
        {knob(44, "ENV RUINS"), knob(43, "ENV DUSK"), knob(46, "LFO CUTOFF")},
        {knob(45, "LFO PHASE"), knob(48, "LFO RUINS"), knob(47, "LFO DUSK")}},
     {80, 80}},
    {"SEQ", Side::Dark, 3, {
        {knob(155, "S1 PITCH"), knob(156, "S1 STRENGTH"), knob(157, "S1 TIME")},
        {list(158, "S1 GATE"), knob(159, "S2 PITCH"), knob(160, "S2 STRENGTH")},
        {knob(161, "S2 TIME"), list(162, "S2 GATE"), knob(163, "S3 PITCH")}},
     {66, 66, 66}},
    {"SEQ 2", Side::Dark, 3, {
        {knob(164, "S3 STRENGTH"), knob(165, "S3 TIME"), list(166, "S3 GATE")},
        {knob(167, "S4 PITCH"), knob(168, "S4 STRENGTH"), knob(169, "S4 TIME")},
        {list(170, "S4 GATE"), knob(171, "S5 PITCH"), knob(172, "S5 STRENGTH")}},
     {66, 66, 66}},
    {"SEQ 3", Side::Dark, 3, {
        {knob(173, "S5 TIME"), list(174, "S5 GATE"), knob(175, "S6 PITCH")},
        {knob(176, "S6 STRENGTH"), knob(177, "S6 TIME"), list(178, "S6 GATE")},
        {knob(179, "S7 PITCH"), knob(180, "S7 STRENGTH"), knob(181, "S7 TIME")}},
     {66, 66, 66}},
    {"SEQ 4", Side::Dark, 3, {
        {list(182, "S7 GATE"), knob(183, "S8 PITCH"), knob(184, "S8 STRENGTH")},
        {knob(185, "S8 TIME"), list(186, "S8 GATE"), choice(143, "SEQ RUN", "Off", "Keys", "Latch")},
        {list(144, "SEQ RATE"), list(145, "SEQ STEPS"), list(146, "SEQ ORDER")}},
     {66, 66, 66}},
    {"SEQ 5", Side::Dark, 3, {
        {knob(151, "STR AMOUNT"), knob(152, "STR CUTOFF"), knob(153, "STR DECAY")},
        {knob(154, "TIME AMOUNT"), knob(147, "SEQ GATE"), knob(148, "SEQ SWING")},
        {toggle(149, "TIME FIT"), choice(150, "SEQ VOICES", "Rotate", "Restart"), none()}},
     {66, 66, 66}},
    {"FX", Side::Dark, 3, {
        {knob(23, "DRIVE"), knob(24, "DRIVE MIX"), knob(25, "FX COLOR")},
        {knob(21, "REV AMOUNT"), knob(22, "REV MIX"), knob(50, "LFO DRVMIX")},
        {knob(49, "LFO REVMIX"), knob(51, "LFO FX AMT"), knob(52, "LFO COLOR")}},
     {66, 66, 66}},
    {"PLAY", Side::Dark, 2, {
        {knob(27, "GLIDE"), knob(128, "BEND RANGE"), toggle(129, "RESET")},
        {toggle(130, "GRACE"), knob(122, "TOUCH CHARS"), knob(123, "TOUCH CUT")}},
     {80, 80}},
    {"PLAY 2", Side::Dark, 2, {
        {knob(124, "TOUCH LFO"), knob(125, "VEL LEVEL"), knob(126, "VEL CUTOFF")},
        {knob(127, "VIBRATO"), none(), none()}},
     {80, 80}},
    {"GRID 1-2", Side::Dark, 3, {
        {knob(82, "V1 HAZE"), knob(83, "V1 MAGMA"), knob(84, "V1 TREMOR")},
        {knob(85, "V1 EMBER"), knob(86, "V1 ASH"), knob(87, "V1 SCREE")},
        {knob(88, "V1 PAN"), knob(89, "V1 RUINS"), knob(90, "V2 HAZE")}},
     {66, 66, 66}},
    {"GRID 1-2B", Side::Dark, 3, {
        {knob(91, "MAGMA"), knob(92, "TREMOR"), knob(93, "EMBER")},
        {knob(94, "ASH"), knob(95, "SCREE"), knob(96, "PAN")},
        {knob(97, "RUINS"), none(), none()}},
     {66, 66, 66}},
    {"GRID 3-4", Side::Dark, 3, {
        {knob(98, "V3 HAZE"), knob(99, "V3 MAGMA"), knob(100, "V3 TREMOR")},
        {knob(101, "V3 EMBER"), knob(102, "V3 ASH"), knob(103, "V3 SCREE")},
        {knob(104, "V3 PAN"), knob(105, "V3 RUINS"), knob(106, "V4 HAZE")}},
     {66, 66, 66}},
    {"GRID 3-4B", Side::Dark, 3, {
        {knob(107, "MAGMA"), knob(108, "TREMOR"), knob(109, "EMBER")},
        {knob(110, "ASH"), knob(111, "SCREE"), knob(112, "PAN")},
        {knob(113, "RUINS"), none(), none()}},
     {66, 66, 66}},
    {"GRID 5", Side::Dark, 3, {
        {knob(114, "HAZE"), knob(115, "MAGMA"), knob(116, "TREMOR")},
        {knob(117, "EMBER"), knob(118, "ASH"), knob(119, "SCREE")},
        {knob(120, "PAN"), knob(121, "RUINS"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 26, 187, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Revolver, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(48, 76, 214), rgb(25, 48, 165), rgb(255, 255, 255), rgb(207, 213, 241), rgb(170, 183, 243), rgb(16, 16, 18)},
    {rgb(48, 76, 214), rgb(25, 48, 165), rgb(255, 255, 255), rgb(207, 213, 241), rgb(170, 183, 243), rgb(16, 16, 18)},
    {rgb(56, 33, 88), rgb(28, 17, 44), rgb(15, 9, 24), rgb(211, 206, 218), rgb(187, 180, 198), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 30, 31, 32, 33, at); }
void env1(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 38, 39, 40, 41, at); }
void env2(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 62, 63, 64, 65, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(28, "LP FREQUENCY"), knob(34, "LP RESONANCE"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"ANALOG", Side::Dark, 3, {
        {toggle(77, "SYNC 2>1"), knob(12, "OSC 1 FREQ"), knob(13, "OSC 1 FINE")},
        {knob(14, "OSC 1 SHAPE"), knob(15, "OSC 1 LEVEL"), knob(16, "OSC 2 FREQ")},
        {knob(17, "OSC 2 FINE"), knob(18, "OSC 2 SHAPE"), knob(19, "OSC 2 LEVEL")}},
     {66, 66, 66}},
    {"ANALOG 2", Side::Dark, 2, {
        {knob(76, "OSC 1 GLIDE"), knob(80, "OSC 2 GLIDE"), knob(72, "NOISE LEVEL")},
        {list(81, "OSC SLOP"), none(), none()}},
     {80, 80}},
    {"DIGITAL", Side::Dark, 3, {
        {knob(20, "OSC 3 FREQ"), knob(21, "OSC 3 FINE"), knob(22, "OSC 3 WAVE")},
        {knob(23, "OSC 3 LEVEL"), knob(86, "FM 4>3"), knob(88, "RING MOD 4>3")},
        {list(87, "OSC 3 SHAPE SEQ"), knob(85, "OSC 3 GLIDE"), knob(24, "OSC 4 FREQ")}},
     {66, 66, 66}},
    {"DIGITAL 2", Side::Dark, 3, {
        {knob(25, "OSC 4 FINE"), knob(26, "OSC 4 WAVE"), knob(27, "OSC 4 LEVEL")},
        {knob(90, "FM 3>4"), knob(92, "RING MOD 3>4"), list(91, "OSC 4 SHAPE SEQ")},
        {knob(89, "OSC 4 GLIDE"), none(), none()}},
     {66, 66, 66}},
    {"MORPH", Side::Dark, 3, {
        {toggle(233, "3 MORPH SCAN"), knob(231, "3 WAVE B"), knob(232, "3 MORPH")},
        {toggle(236, "4 MORPH SCAN"), knob(234, "4 WAVE B"), knob(235, "4 MORPH")},
        {knob(237, "MORPH"), none(), none()}},
     {66, 66, 66}},
    {"LOWPASS", Side::Dark, 1, {
        {toggle(93, "2/4 POLE"), knob(29, "ENV AMOUNT"), knob(94, "VELOCITY")}},
     {90}},
    {"LOWPASS 2", Side::Dark, 3, {
        {knob(30, "ATTACK"), knob(31, "DECAY"), knob(32, "SUSTAIN")},
        {knob(33, "RELEASE"), knob(35, "KEY AMOUNT"), knob(95, "AUDIO MOD")},
        {knob(96, "L/R SPLIT"), none(), none()}},
     {48, 48, 48}, -1, env0, 64},
    {"AMP", Side::Dark, 2, {
        {knob(36, "VCA LEVEL"), knob(37, "VCA ENV AMT"), knob(112, "VCA VELOCITY")},
        {list(42, "OUTPUT PAN"), none(), none()}},
     {80, 80}},
    {"AMP 2", Side::Dark, 2, {
        {knob(38, "VCA ATTACK"), knob(39, "VCA DECAY"), knob(40, "VCA SUSTAIN")},
        {knob(41, "VCA RELEASE"), knob(43, "PROGRAM VOLUME"), toggle(111, "ENV SHAPE")}},
     {66, 66}, -1, env1, 64},
    {"FB/DIST", Side::Dark, 2, {
        {knob(97, "HP FREQUENCY"), knob(44, "FDBK FREQ"), knob(45, "FDBK LEVEL")},
        {knob(117, "DISTORTION"), toggle(98, "HP PRE/POST"), toggle(46, "GRUNGE")}},
     {80, 80}},
    {"FB/DIST 2", Side::Dark, 2, {
        {toggle(118, "DIST PRE/POST"), list(51, "OUTPUT HACK"), knob(73, "EXT IN LEVEL")},
        {list(75, "INPUT HACK"), list(74, "INPUT MODE"), list(238, "OPEN LIST")}},
     {80, 80}},
    {"DELAY", Side::Dark, 3, {
        {knob(47, "1 TIME"), knob(113, "2 TIME"), knob(115, "3 TIME")},
        {knob(49, "FDBK 1"), knob(48, "1 AMOUNT"), knob(114, "2 AMOUNT")},
        {knob(116, "3 AMOUNT"), knob(50, "FDBK 2"), none()}},
     {66, 66, 66}},
    {"BENT", Side::Board, 3, {
        {knob(239, "DATA BUS"), knob(240, "DSP CLK"), knob(241, "TOUCH")},
        {knob(242, "X-TALK"), knob(243, "SEQ SLIP"), knob(244, "DLY RAM")},
        {list(245, "ROM"), toggle(246, "BEND"), none()}},
     {66, 66, 66}},
    {"ENV 3", Side::Dark, 2, {
        {list(61, "3 DEST"), knob(60, "3 AMOUNT"), knob(128, "3 VELOCITY")},
        {knob(127, "3 DELAY"), none(), none()}},
     {80, 80}},
    {"ENV 3B", Side::Dark, 2, {
        {knob(62, "3 ATTACK"), knob(63, "3 DECAY"), knob(64, "3 SUSTAIN")},
        {knob(65, "3 RELEASE"), none(), none()}},
     {66, 66}, -1, env2, 64},
    {"LFOS", Side::Dark, 3, {
        {knob(52, "1 FREQ"), knob(54, "1 AMOUNT"), list(53, "1 SHAPE")},
        {list(55, "1 DEST"), toggle(143, "1 KEY SYNC"), knob(56, "2 FREQ")},
        {knob(58, "2 AMOUNT"), list(57, "2 SHAPE"), list(59, "2 DEST")}},
     {66, 66, 66}},
    {"LFOS 2", Side::Dark, 2, {
        {toggle(144, "2 KEY SYNC"), knob(119, "3 FREQ"), knob(121, "3 AMOUNT")},
        {list(120, "3 SHAPE"), list(122, "3 DEST"), toggle(145, "3 KEY SYNC")}},
     {80, 80}},
    {"LFOS 3", Side::Dark, 2, {
        {knob(123, "4 FREQ"), knob(125, "4 AMOUNT"), list(124, "4 SHAPE")},
        {list(126, "4 DEST"), toggle(146, "4 KEY SYNC"), none()}},
     {80, 80}},
    {"MODS 1-4", Side::Dark, 3, {
        {list(99, "1 SOURCE"), list(101, "1 DEST"), knob(100, "1 AMOUNT")},
        {toggle(211, "1 ON"), list(102, "2 SOURCE"), list(104, "2 DEST")},
        {knob(103, "2 AMOUNT"), toggle(212, "2 ON"), list(105, "3 SOURCE")}},
     {66, 66, 66}},
    {"MODS 1-4B", Side::Dark, 3, {
        {list(107, "3 DEST"), knob(106, "3 AMOUNT"), toggle(213, "3 ON")},
        {list(108, "4 SOURCE"), list(110, "4 DEST"), knob(109, "4 AMOUNT")},
        {toggle(214, "4 ON"), none(), none()}},
     {66, 66, 46}},
    {"MODS 5-8", Side::Dark, 3, {
        {list(215, "5 SOURCE"), list(217, "5 DEST"), knob(216, "5 AMOUNT")},
        {toggle(218, "5 ON"), list(219, "6 SOURCE"), list(221, "6 DEST")},
        {knob(220, "6 AMOUNT"), toggle(222, "6 ON"), list(223, "7 SOURCE")}},
     {66, 66, 66}},
    {"MODS 5-8B", Side::Dark, 3, {
        {list(225, "7 DEST"), knob(224, "7 AMOUNT"), toggle(226, "7 ON")},
        {list(227, "8 SOURCE"), list(229, "8 DEST"), knob(228, "8 AMOUNT")},
        {toggle(230, "8 ON"), none(), none()}},
     {66, 66, 46}},
    {"CTRL", Side::Dark, 3, {
        {knob(133, "VEL AMOUNT"), knob(135, "MOD WHEEL AMT"), knob(137, "PRESSURE AMT")},
        {knob(139, "BREATH AMOUNT"), list(134, "VELOCITY DEST"), list(136, "MOD WHEEL DEST")},
        {list(138, "PRESSURE DEST"), list(140, "BREATH DEST"), knob(141, "FOOT CTRL AMT")}},
     {66, 66, 66}},
    {"CTRL 2", Side::Dark, 2, {
        {knob(129, "EXT PEAK AMT"), knob(131, "EXT ENVFOL AMT"), list(142, "FOOT CTRL DEST")},
        {list(130, "EXT PEAK DEST"), list(132, "EXT ENVFOL DEST"), none()}},
     {80, 80}},
    {"SEQ 1", Side::Dark, 1, {
        {list(68, "1 DEST"), toggle(5, "START/STOP"), toggle(6, "RESET")}},
     {90}},
    {"SEQ 1B", Side::Dark, 3, {
        {knob(147, "1 STEP 1"), knob(148, "1 STEP 2"), knob(149, "1 STEP 3")},
        {knob(150, "1 STEP 4"), knob(151, "1 STEP 5"), knob(152, "1 STEP 6")},
        {knob(153, "1 STEP 7"), knob(154, "1 STEP 8"), knob(155, "1 STEP 9")}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 147, 9},
    {"SEQ 1C", Side::Dark, 3, {
        {knob(156, "1 STEP 10"), knob(157, "1 STEP 11"), knob(158, "1 STEP 12")},
        {knob(159, "1 STEP 13"), knob(160, "1 STEP 14"), knob(161, "1 STEP 15")},
        {knob(162, "1 STEP 16"), none(), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 156, 7},
    {"SEQ 2", Side::Dark, 1, {
        {list(69, "SEQ 2 DEST"), none(), none()}},
     {90}},
    {"SEQ 2B", Side::Dark, 3, {
        {knob(163, "2 STEP 1"), knob(164, "2 STEP 2"), knob(165, "2 STEP 3")},
        {knob(166, "2 STEP 4"), knob(167, "2 STEP 5"), knob(168, "2 STEP 6")},
        {knob(169, "2 STEP 7"), knob(170, "2 STEP 8"), knob(171, "2 STEP 9")}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 163, 9},
    {"SEQ 2C", Side::Dark, 3, {
        {knob(172, "2 STEP 10"), knob(173, "2 STEP 11"), knob(174, "2 STEP 12")},
        {knob(175, "2 STEP 13"), knob(176, "2 STEP 14"), knob(177, "2 STEP 15")},
        {knob(178, "2 STEP 16"), none(), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 172, 7},
    {"SEQ 3", Side::Dark, 1, {
        {list(70, "SEQ 3 DEST"), none(), none()}},
     {90}},
    {"SEQ 3B", Side::Dark, 3, {
        {knob(179, "3 STEP 1"), knob(180, "3 STEP 2"), knob(181, "3 STEP 3")},
        {knob(182, "3 STEP 4"), knob(183, "3 STEP 5"), knob(184, "3 STEP 6")},
        {knob(185, "3 STEP 7"), knob(186, "3 STEP 8"), knob(187, "3 STEP 9")}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 179, 9},
    {"SEQ 3C", Side::Dark, 3, {
        {knob(188, "3 STEP 10"), knob(189, "3 STEP 11"), knob(190, "3 STEP 12")},
        {knob(191, "3 STEP 13"), knob(192, "3 STEP 14"), knob(193, "3 STEP 15")},
        {knob(194, "3 STEP 16"), none(), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 188, 7},
    {"SEQ 4", Side::Dark, 1, {
        {list(71, "SEQ 4 DEST"), none(), none()}},
     {90}},
    {"SEQ 4B", Side::Dark, 3, {
        {knob(195, "4 STEP 1"), knob(196, "4 STEP 2"), knob(197, "4 STEP 3")},
        {knob(198, "4 STEP 4"), knob(199, "4 STEP 5"), knob(200, "4 STEP 6")},
        {knob(201, "4 STEP 7"), knob(202, "4 STEP 8"), knob(203, "4 STEP 9")}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 195, 9},
    {"SEQ 4C", Side::Dark, 3, {
        {knob(204, "4 STEP 10"), knob(205, "4 STEP 11"), knob(206, "4 STEP 12")},
        {knob(207, "4 STEP 13"), knob(208, "4 STEP 14"), knob(209, "4 STEP 15")},
        {knob(210, "4 STEP 16"), none(), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 204, 7},
    {"SETUP", Side::Dark, 2, {
        {list(7, "SEQ CLOCK"), knob(78, "PROGRAM TEMPO"), list(79, "CLOCK DIVIDE")},
        {list(66, "TRIGGER SELECT"), none(), none()}},
     {80, 80}},
    {"PROGRAM", Side::Dark, 2, {
        {toggle(10, "BANK -"), toggle(11, "BANK +"), toggle(8, "PROG -")},
        {toggle(9, "PROG +"), list(4, "POLYPHONY"), knob(67, "KEY OFF/XPOSE")}},
     {60, 80}},
    {"PROGRAM 2", Side::Dark, 2, {
        {list(82, "PITCH BEND RANGE"), list(83, "KEY MODE"), list(84, "KEY PRIORITY")},
        {list(1, "BANK"), none(), none()}},
     {80, 80}},
    {"ROM", Side::Dark, 1, {
        {toggle(3, "IMPORT"), list(2, "FILE"), none()}},
     {90}}};
constexpr Spec panel {&theme, pages, 41, 247, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

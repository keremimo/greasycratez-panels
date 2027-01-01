// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Stationz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(191, 167, 231), rgb(155, 134, 189), rgb(16, 16, 18), rgb(38, 35, 45), rgb(92, 66, 150), rgb(255, 255, 255)},
    {rgb(191, 167, 231), rgb(155, 134, 189), rgb(16, 16, 18), rgb(38, 35, 45), rgb(92, 66, 150), rgb(255, 255, 255)},
    {rgb(104, 60, 92), rgb(52, 30, 47), rgb(29, 16, 26), rgb(222, 212, 219), rgb(204, 189, 200), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(2, "PRESET"), knob(3, "KNOB A"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"KNOBS", Side::Dark, 3, {
        {list(1, "ROM SLOT"), knob(4, "KNOB B"), knob(5, "KNOB C")},
        {knob(6, "KNOB D"), knob(7, "KNOB E"), knob(8, "KNOB F")},
        {knob(9, "KNOB G"), knob(10, "KNOB H"), knob(11, "KNOB I")}},
     {66, 66, 66}},
    {"KNOBS 2", Side::Dark, 3, {
        {knob(12, "J"), knob(13, "K"), knob(14, "L")},
        {knob(15, "M"), knob(16, "N"), knob(17, "O")},
        {knob(18, "P"), none(), none()}},
     {66, 66, 66}},
    {"PRESET", Side::Dark, 3, {
        {list(30, "TUNING"), knob(21, "TRANSPOSE"), list(22, "BEND RANGE")},
        {knob(23, "TEMPO"), knob(24, "VOICES"), toggle(19, "ARP")},
        {toggle(20, "ARP LATCH"), list(83, "FX A"), list(91, "FX B")}},
     {66, 66, 66}},
    {"ROMS", Side::Dark, 2, {
        {knob(26, "BANK FILE"), list(27, "LOAD TO SLOT"), toggle(28, "LOAD BANK")},
        {toggle(29, "RESCAN DRIVES"), none(), none()}},
     {80, 60}},
    {"SOUND", Side::Dark, 3, {
        {knob(100, "LAYER INSTRUMENT"), list(25, "EDIT LAYER"), list(99, "LAYER INST ROM")},
        {knob(101, "LAYER VOLUME"), knob(102, "LAYER PAN"), knob(116, "LAYER COARSE TUNE")},
        {knob(117, "LAYER FINE TUNE"), knob(120, "LAYER TRANSP"), list(121, "LAYER NON-TRANSP")}},
     {66, 66, 66}},
    {"SOUND 2", Side::Dark, 3, {
        {knob(118, "CHORUS"), knob(119, "CHORUS WIDTH"), list(103, "SUBMIX")},
        {list(125, "SAMPLE LOOP"), knob(126, "START DELAY"), knob(127, "START OFFSET")},
        {list(128, "SOLO MODE"), list(129, "ASSIGN GROUP"), none()}},
     {66, 66, 66}},
    {"RANGE", Side::Dark, 3, {
        {knob(104, "KEY LOW"), knob(105, "KEY LOW FADE"), knob(106, "KEY HIGH")},
        {knob(107, "KEY HIGH FADE"), knob(108, "VEL LOW"), knob(109, "VEL LOW FADE")},
        {knob(110, "VEL HIGH"), knob(111, "VEL HIGH FADE"), knob(112, "RT LOW")}},
     {66, 66, 66}},
    {"RANGE 2", Side::Dark, 2, {
        {knob(113, "RT LOW FADE"), knob(114, "RT HIGH"), knob(115, "RT HIGH FADE")},
        {list(122, "BEND RANGE"), knob(123, "GLIDE RATE"), list(124, "GLIDE CURVE")}},
     {80, 80}},
    {"LFO", Side::Dark, 2, {
        {list(173, "LFO1 SHAPE"), knob(172, "LFO1 RATE"), knob(174, "LFO1 DELAY")},
        {knob(175, "LFO1 VARIATION"), choice(176, "LFO1 SYNC", "Key Sync", "Free Run"), list(178, "LFO2 SHAPE")}},
     {80, 80}},
    {"LFO 2", Side::Dark, 2, {
        {knob(177, "LFO2 RATE"), knob(179, "LFO2 DELAY"), knob(180, "LFO2 VARIATION")},
        {choice(181, "LFO2 SYNC", "Key Sync", "Free Run"), none(), none()}},
     {80, 80}},
    {"FILTER", Side::Dark, 3, {
        {list(130, "FILTER"), knob(131, "FILTER FREQ"), knob(132, "FILTER Q")},
        {list(146, "FENV MODE"), knob(147, "FENV A1 RATE"), knob(148, "FENV A1 LEVEL")},
        {knob(149, "FENV A2 RATE"), knob(150, "FENV A2 LEVEL"), knob(151, "FENV D1 RATE")}},
     {66, 66, 66}},
    {"FILTER 2", Side::Dark, 3, {
        {knob(152, "FENV D1 LEVEL"), knob(153, "FENV D2 RATE"), knob(154, "FENV D2 LEVEL")},
        {knob(155, "FENV R1 RATE"), knob(156, "FENV R1 LEVEL"), knob(157, "FENV R2 RATE")},
        {knob(158, "FENV R2 LEVEL"), none(), none()}},
     {66, 66, 66}},
    {"AMP ENV", Side::Dark, 3, {
        {list(133, "VENV MODE"), knob(134, "VENV A1 RATE"), knob(135, "VENV A1 LEVEL")},
        {knob(136, "VENV A2 RATE"), knob(137, "VENV A2 LEVEL"), knob(138, "VENV D1 RATE")},
        {knob(139, "VENV D1 LEVEL"), knob(140, "VENV D2 RATE"), knob(141, "VENV D2 LEVEL")}},
     {66, 66, 66}},
    {"AMP ENV 2", Side::Dark, 2, {
        {knob(142, "VENV R1 RATE"), knob(143, "VENV R1 LEVEL"), knob(144, "VENV R2 RATE")},
        {knob(145, "VENV R2 LEVEL"), none(), none()}},
     {80, 80}},
    {"AUX ENV", Side::Dark, 3, {
        {list(159, "AENV MODE"), knob(160, "AENV A1 RATE"), knob(161, "AENV A1 LEVEL")},
        {knob(162, "AENV A2 RATE"), knob(163, "AENV A2 LEVEL"), knob(164, "AENV D1 RATE")},
        {knob(165, "AENV D1 LEVEL"), knob(166, "AENV D2 RATE"), knob(167, "AENV D2 LEVEL")}},
     {66, 66, 66}},
    {"AUX ENV 2", Side::Dark, 2, {
        {knob(168, "AENV R1 RATE"), knob(169, "AENV R1 LEVEL"), knob(170, "AENV R2 RATE")},
        {knob(171, "AENV R2 LEVEL"), none(), none()}},
     {80, 80}},
    {"CORDS 1", Side::Dark, 2, {
        {list(182, "CORD 1 SRC"), list(183, "CORD 1 DST"), knob(184, "CORD 1 AMT")},
        {list(185, "CORD 2 SRC"), list(186, "CORD 2 DST"), knob(187, "CORD 2 AMT")}},
     {80, 80}},
    {"CORDS 1B", Side::Dark, 2, {
        {list(188, "CORD 3 SRC"), list(189, "CORD 3 DST"), knob(190, "CORD 3 AMT")},
        {list(191, "CORD 4 SRC"), list(192, "CORD 4 DST"), knob(193, "CORD 4 AMT")}},
     {80, 80}},
    {"CORDS 2", Side::Dark, 2, {
        {list(194, "CORD 5 SRC"), list(195, "CORD 5 DST"), knob(196, "CORD 5 AMT")},
        {list(197, "CORD 6 SRC"), list(198, "CORD 6 DST"), knob(199, "CORD 6 AMT")}},
     {80, 80}},
    {"CORDS 2B", Side::Dark, 2, {
        {list(200, "CORD 7 SRC"), list(201, "CORD 7 DST"), knob(202, "CORD 7 AMT")},
        {list(203, "CORD 8 SRC"), list(204, "CORD 8 DST"), knob(205, "CORD 8 AMT")}},
     {80, 80}},
    {"CORDS 3", Side::Dark, 2, {
        {list(206, "CORD 9 SRC"), list(207, "CORD 9 DST"), knob(208, "CORD 9 AMT")},
        {list(209, "CORD 10 SRC"), list(210, "CORD 10 DST"), knob(211, "CORD 10 AMT")}},
     {80, 80}},
    {"CORDS 3B", Side::Dark, 2, {
        {list(212, "CORD 11 SRC"), list(213, "CORD 11 DST"), knob(214, "CORD 11 AMT")},
        {list(215, "CORD 12 SRC"), list(216, "CORD 12 DST"), knob(217, "CORD 12 AMT")}},
     {80, 80}},
    {"CORDS 4", Side::Dark, 2, {
        {list(218, "CORD 13 SRC"), list(219, "CORD 13 DST"), knob(220, "CORD 13 AMT")},
        {list(221, "CORD 14 SRC"), list(222, "CORD 14 DST"), knob(223, "CORD 14 AMT")}},
     {80, 80}},
    {"CORDS 4B", Side::Dark, 2, {
        {list(224, "CORD 15 SRC"), list(225, "CORD 15 DST"), knob(226, "CORD 15 AMT")},
        {list(227, "CORD 16 SRC"), list(228, "CORD 16 DST"), knob(229, "CORD 16 AMT")}},
     {80, 80}},
    {"CORDS 5", Side::Dark, 2, {
        {list(230, "CORD 17 SRC"), list(231, "CORD 17 DST"), knob(232, "CORD 17 AMT")},
        {list(233, "CORD 18 SRC"), list(234, "CORD 18 DST"), knob(235, "CORD 18 AMT")}},
     {80, 80}},
    {"CORDS 5B", Side::Dark, 2, {
        {list(236, "CORD 19 SRC"), list(237, "CORD 19 DST"), knob(238, "CORD 19 AMT")},
        {list(239, "CORD 20 SRC"), list(240, "CORD 20 DST"), knob(241, "CORD 20 AMT")}},
     {80, 80}},
    {"CORDS 6", Side::Dark, 2, {
        {list(242, "CORD 21 SRC"), list(243, "CORD 21 DST"), knob(244, "CORD 21 AMT")},
        {list(245, "CORD 22 SRC"), list(246, "CORD 22 DST"), knob(247, "CORD 22 AMT")}},
     {80, 80}},
    {"CORDS 6B", Side::Dark, 2, {
        {list(248, "CORD 23 SRC"), list(249, "CORD 23 DST"), knob(250, "CORD 23 AMT")},
        {list(251, "CORD 24 SRC"), list(252, "CORD 24 DST"), knob(253, "CORD 24 AMT")}},
     {80, 80}},
    {"ARP", Side::Dark, 3, {
        {list(67, "MODE"), knob(68, "PATTERN"), list(69, "NOTE")},
        {list(82, "SPEED"), knob(70, "VELOCITY"), knob(71, "GATE")},
        {list(72, "EXT COUNT"), list(73, "EXT INTVL"), list(74, "SYNC")}},
     {66, 66, 66}},
    {"ARP 2", Side::Dark, 3, {
        {list(75, "PRE-DELAY"), list(76, "DURATION"), list(77, "POST-DELAY")},
        {toggle(78, "RECYCLE"), toggle(79, "KBD THRU"), knob(80, "KEY LOW")},
        {knob(81, "KEY HIGH"), none(), none()}},
     {66, 66, 66}},
    {"FX", Side::Dark, 3, {
        {knob(84, "A DECAY"), knob(85, "A HF DAMP"), knob(86, "B > A")},
        {knob(87, "A SEND 1"), knob(88, "A SEND 2"), knob(89, "A SEND 3")},
        {knob(90, "A SEND 4"), knob(92, "B FEEDBACK"), knob(93, "B LFO RATE")}},
     {66, 66, 66}},
    {"FX 2", Side::Dark, 2, {
        {knob(94, "B DELAY"), knob(95, "B SEND 1"), knob(96, "B SEND 2")},
        {knob(97, "B SEND 3"), knob(98, "B SEND 4"), none()}},
     {80, 80}},
    {"PCORD 1", Side::Dark, 2, {
        {list(31, "1 SRC"), list(32, "1 DST"), knob(33, "1 AMT")},
        {list(34, "2 SRC"), list(35, "2 DST"), knob(36, "2 AMT")}},
     {80, 80}},
    {"PCORD 1B", Side::Dark, 2, {
        {list(37, "3 SRC"), list(38, "3 DST"), knob(39, "3 AMT")},
        {list(40, "4 SRC"), list(41, "4 DST"), knob(42, "4 AMT")}},
     {80, 80}},
    {"PCORD 2", Side::Dark, 2, {
        {list(43, "5 SRC"), list(44, "5 DST"), knob(45, "5 AMT")},
        {list(46, "6 SRC"), list(47, "6 DST"), knob(48, "6 AMT")}},
     {80, 80}},
    {"PCORD 2B", Side::Dark, 2, {
        {list(49, "7 SRC"), list(50, "7 DST"), knob(51, "7 AMT")},
        {list(52, "8 SRC"), list(53, "8 DST"), knob(54, "8 AMT")}},
     {80, 80}},
    {"PCORD 3", Side::Dark, 2, {
        {list(55, "9 SRC"), list(56, "9 DST"), knob(57, "9 AMT")},
        {list(58, "10 SRC"), list(59, "10 DST"), knob(60, "10 AMT")}},
     {80, 80}},
    {"PCORD 3B", Side::Dark, 2, {
        {list(61, "11 SRC"), list(62, "11 DST"), knob(63, "11 AMT")},
        {list(64, "12 SRC"), list(65, "12 DST"), knob(66, "12 AMT")}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 39, 254, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

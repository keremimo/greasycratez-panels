// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Villainz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(194, 195, 195), rgb(147, 149, 148), rgb(16, 16, 18), rgb(38, 38, 40), rgb(14, 25, 64), rgb(255, 255, 255)},
    {rgb(194, 195, 195), rgb(147, 149, 148), rgb(16, 16, 18), rgb(38, 38, 40), rgb(14, 25, 64), rgb(255, 255, 255)},
    {rgb(110, 76, 80), rgb(55, 39, 41), rgb(30, 21, 23), rgb(223, 216, 216), rgb(206, 194, 196), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(61, "F1 CUTOFF"), knob(62, "F1 RESONANCE"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PLAY", Side::Dark, 3, {
        {knob(261, "DISPLAY A"), knob(262, "DISPLAY B"), list(244, "MOD ROW")},
        {choice(242, "OSC SELECT", "1", "2", "3"), choice(243, "FILTER SEL", "1", "2"), list(246, "SCREEN")},
        {list(247, "SELECT"), knob(249, "MATRIX 1 A"), knob(253, "MATRIX 2 A")}},
     {66, 66, 66}},
    {"PLAY 2", Side::Dark, 3, {
        {knob(257, "MATRIX 3 A"), knob(214, "FX1 MIX"), knob(250, "MATRIX 1 B")},
        {knob(254, "MATRIX 2 B"), knob(258, "MATRIX 3 B"), knob(223, "FX2 MIX")},
        {knob(251, "MATRIX 1 C"), knob(255, "MATRIX 2 C"), knob(259, "MATRIX 3 C")}},
     {66, 66, 66}},
    {"PLAY 3", Side::Dark, 2, {
        {list(231, "ARP MODE"), knob(252, "MATRIX 1 D"), knob(256, "MATRIX 2 D")},
        {knob(260, "MATRIX 3 D"), list(232, "ARP CLOCK"), list(245, "MATRIX SLOT")}},
     {80, 80}},
    {"OSC 1", Side::Dark, 3, {
        {list(1, "SHAPE"), list(2, "OCTAVE"), knob(3, "SEMI")},
        {knob(4, "DETUNE"), knob(5, "LEVEL"), knob(6, "BALANCE")},
        {knob(7, "PULSEWIDTH"), list(8, "PWM SRC"), knob(9, "PWM AMT")}},
     {66, 66, 66}},
    {"OSC 1B", Side::Dark, 3, {
        {list(10, "OSC1 FM SRC"), knob(11, "OSC1 FM AMT"), knob(14, "OSC1 BRILLIANCE")},
        {knob(12, "OSC1 KEYTRACK"), knob(13, "OSC1 BEND"), choice(15, "OSC1 WT STEPS", "Smooth", "Stepped")},
        {choice(52, "ALLOCATION", "Poly", "Mono"), none(), none()}},
     {66, 66, 66}},
    {"OSC 2", Side::Dark, 3, {
        {list(16, "SHAPE"), list(17, "OCTAVE"), knob(18, "SEMI")},
        {knob(19, "DETUNE"), knob(20, "LEVEL"), knob(21, "BALANCE")},
        {knob(22, "PULSEWIDTH"), list(23, "PWM SRC"), knob(24, "PWM AMT")}},
     {66, 66, 66}},
    {"OSC 2B", Side::Dark, 3, {
        {list(25, "FM SRC"), knob(26, "FM AMT"), knob(29, "BRILLIANCE")},
        {knob(27, "KEYTRACK"), knob(28, "BEND"), choice(30, "WT STEPS", "Smooth", "Stepped")},
        {toggle(46, "SYNC"), none(), none()}},
     {66, 66, 46}},
    {"OSC 3", Side::Dark, 3, {
        {list(31, "SHAPE"), list(32, "OCTAVE"), knob(33, "SEMI")},
        {knob(34, "DETUNE"), knob(35, "LEVEL"), knob(36, "BALANCE")},
        {knob(37, "PULSEWIDTH"), list(38, "PWM SRC"), knob(39, "PWM AMT")}},
     {66, 66, 66}},
    {"OSC 3B", Side::Dark, 3, {
        {list(40, "OSC3 FM SRC"), knob(41, "OSC3 FM AMT"), knob(44, "OSC3 BRILLIANCE")},
        {knob(42, "OSC3 KEYTRACK"), knob(43, "OSC3 BEND"), list(53, "UNISONO")},
        {choice(45, "OSC3 WT STEPS", "Smooth", "Stepped"), none(), none()}},
     {66, 66, 66}},
    {"MIX", Side::Dark, 3, {
        {knob(47, "RING LEVEL"), knob(48, "RING BALANCE"), knob(49, "NOISE LEVEL")},
        {knob(50, "NOISE BAL"), knob(51, "NOISE COLOUR"), knob(54, "UNI DETUNE")},
        {toggle(55, "GLIDE"), list(56, "GLIDE MODE"), knob(57, "GLIDE RATE")}},
     {66, 66, 66}},
    {"MIX 2", Side::Dark, 2, {
        {list(58, "PITCH SRC"), knob(59, "PITCH AMT"), knob(91, "AMP VOLUME")},
        {knob(92, "AMP VELOCITY"), none(), none()}},
     {80, 80}},
    {"FILTER 1", Side::Dark, 3, {
        {list(60, "TYPE"), knob(63, "ENV AMT"), knob(64, "KEYTRACK")},
        {knob(65, "ENV VELO"), list(66, "MOD SRC"), knob(67, "MOD AMT")},
        {list(68, "FM SRC"), knob(69, "FM AMT"), knob(70, "DRIVE")}},
     {66, 66, 66}},
    {"FILTER 1B", Side::Dark, 2, {
        {list(71, "F1 CURVE"), knob(72, "F1 PAN"), list(73, "F1 PAN SRC")},
        {knob(74, "F1 PAN AMT"), choice(90, "ROUTING", "parallel", "serial"), none()}},
     {80, 80}},
    {"FILTER 2", Side::Dark, 3, {
        {list(75, "TYPE"), knob(76, "CUTOFF"), knob(77, "RESONANCE")},
        {knob(78, "ENV AMT"), knob(79, "KEYTRACK"), knob(80, "ENV VELO")},
        {list(81, "MOD SRC"), knob(82, "MOD AMT"), list(83, "FM SRC")}},
     {66, 66, 66}},
    {"FILTER 2B", Side::Dark, 2, {
        {knob(84, "FM AMT"), knob(85, "DRIVE"), list(86, "CURVE")},
        {knob(87, "PAN"), list(88, "PAN SRC"), knob(89, "PAN AMT")}},
     {80, 80}},
    {"FILT AMP ENV", Side::Dark, 3, {
        {list(93, "FILTENV MODE"), knob(94, "FILTENV ATK"), knob(95, "FILTENV A LEVEL")},
        {knob(96, "FILTENV DECAY"), knob(97, "FILTENV SUS"), knob(98, "FILTENV DECAY 2")},
        {knob(99, "FILTENV SUS 2"), knob(100, "FILTENV REL"), list(101, "AMPENV MODE")}},
     {66, 66, 66}},
    {"FILT AMP ENV 2", Side::Dark, 3, {
        {knob(102, "ATTACK"), knob(103, "A LEVEL"), knob(104, "DECAY")},
        {knob(105, "SUSTAIN"), knob(106, "DECAY 2"), knob(107, "SUSTAIN 2")},
        {knob(108, "RELEASE"), none(), none()}},
     {66, 66, 66}},
    {"ENV 3 4", Side::Dark, 3, {
        {list(109, "ENV3 MODE"), knob(110, "ENV3 ATTACK"), knob(111, "ENV3 A LEVEL")},
        {knob(112, "ENV3 DECAY"), knob(113, "ENV3 SUSTAIN"), knob(114, "ENV3 DECAY 2")},
        {knob(115, "ENV3 SUS 2"), knob(116, "ENV3 RELEASE"), list(117, "ENV4 MODE")}},
     {66, 66, 66}},
    {"ENV 3 4B", Side::Dark, 3, {
        {knob(118, "ATTACK"), knob(119, "A LEVEL"), knob(120, "DECAY")},
        {knob(121, "SUSTAIN"), knob(122, "DECAY 2"), knob(123, "SUSTAIN 2")},
        {knob(124, "RELEASE"), none(), none()}},
     {66, 66, 66}},
    {"LFO 1 2", Side::Dark, 3, {
        {list(125, "LFO1 SHAPE"), knob(126, "LFO1 SPEED"), toggle(127, "LFO1 SYNC")},
        {toggle(128, "LFO1 CLOCKED"), knob(129, "LFO1 PHASE"), knob(130, "LFO1 KEYTRACK")},
        {knob(131, "LFO1 DELAY"), knob(132, "LFO1 FADE"), list(133, "LFO2 SHAPE")}},
     {66, 66, 66}},
    {"LFO 1 2B", Side::Dark, 3, {
        {knob(134, "SPEED"), toggle(135, "SYNC"), toggle(136, "CLOCKED")},
        {knob(137, "PHASE"), knob(138, "KEYTRACK"), knob(139, "DELAY")},
        {knob(140, "FADE"), none(), none()}},
     {66, 66, 66}},
    {"LFO 3", Side::Dark, 3, {
        {list(141, "SHAPE"), knob(142, "SPEED"), toggle(143, "SYNC")},
        {toggle(144, "CLOCKED"), knob(145, "PHASE"), knob(146, "KEYTRACK")},
        {knob(147, "DELAY"), knob(148, "FADE"), none()}},
     {66, 66, 66}},
    {"MTX 1-4", Side::Dark, 2, {
        {list(149, "MTX1 SOURCE"), knob(150, "MTX1 AMOUNT"), list(151, "MTX1 DEST")},
        {list(152, "MTX2 SOURCE"), knob(153, "MTX2 AMOUNT"), list(154, "MTX2 DEST")}},
     {80, 80}},
    {"MTX 1-4B", Side::Dark, 2, {
        {list(155, "MTX3 SOURCE"), knob(156, "MTX3 AMOUNT"), list(157, "MTX3 DEST")},
        {list(158, "MTX4 SOURCE"), knob(159, "MTX4 AMOUNT"), list(160, "MTX4 DEST")}},
     {80, 80}},
    {"MTX 5-8", Side::Dark, 2, {
        {list(161, "MTX5 SOURCE"), knob(162, "MTX5 AMOUNT"), list(163, "MTX5 DEST")},
        {list(164, "MTX6 SOURCE"), knob(165, "MTX6 AMOUNT"), list(166, "MTX6 DEST")}},
     {80, 80}},
    {"MTX 5-8B", Side::Dark, 2, {
        {list(167, "MTX7 SOURCE"), knob(168, "MTX7 AMOUNT"), list(169, "MTX7 DEST")},
        {list(170, "MTX8 SOURCE"), knob(171, "MTX8 AMOUNT"), list(172, "MTX8 DEST")}},
     {80, 80}},
    {"MTX 9-12", Side::Dark, 2, {
        {list(173, "MTX9 SOURCE"), knob(174, "MTX9 AMOUNT"), list(175, "MTX9 DEST")},
        {list(176, "MTX10 SOURCE"), knob(177, "MTX10 AMOUNT"), list(178, "MTX10 DEST")}},
     {80, 80}},
    {"MTX 9-12B", Side::Dark, 2, {
        {list(179, "MTX11 SOURCE"), knob(180, "MTX11 AMOUNT"), list(181, "MTX11 DEST")},
        {list(182, "MTX12 SOURCE"), knob(183, "MTX12 AMOUNT"), list(184, "MTX12 DEST")}},
     {80, 80}},
    {"MTX 13-16", Side::Dark, 2, {
        {list(185, "MTX13 SOURCE"), knob(186, "MTX13 AMOUNT"), list(187, "MTX13 DEST")},
        {list(188, "MTX14 SOURCE"), knob(189, "MTX14 AMOUNT"), list(190, "MTX14 DEST")}},
     {80, 80}},
    {"MTX 13-16B", Side::Dark, 2, {
        {list(191, "MTX15 SOURCE"), knob(192, "MTX15 AMOUNT"), list(193, "MTX15 DEST")},
        {list(194, "MTX16 SOURCE"), knob(195, "MTX16 AMOUNT"), list(196, "MTX16 DEST")}},
     {80, 80}},
    {"MODIFIERS", Side::Dark, 3, {
        {list(197, "MODIF1 A"), list(198, "MODIF1 B"), list(199, "MODIF1 OP")},
        {knob(200, "MODIF1 CONST"), list(201, "MODIF2 A"), list(202, "MODIF2 B")},
        {list(203, "MODIF2 OP"), knob(204, "MODIF2 CONST"), list(205, "MODIF3 A")}},
     {66, 66, 66}},
    {"MODIFIERS 2", Side::Dark, 3, {
        {list(206, "MODIF3 B"), list(207, "MODIF3 OP"), knob(208, "MODIF3 CONST")},
        {list(209, "MODIF4 A"), list(210, "MODIF4 B"), list(211, "MODIF4 OP")},
        {knob(212, "MODIF4 CONST"), none(), none()}},
     {66, 66, 66}},
    {"EFFECT 1", Side::Dark, 3, {
        {list(213, "TYPE"), knob(215, "P1"), knob(216, "P2")},
        {knob(217, "P3"), knob(218, "P4"), knob(219, "P5")},
        {knob(220, "P6"), knob(221, "P7"), none()}},
     {66, 66, 66}},
    {"EFFECT 2", Side::Dark, 3, {
        {list(222, "TYPE"), knob(224, "P1"), knob(225, "P2")},
        {knob(226, "P3"), knob(227, "P4"), knob(228, "P5")},
        {knob(229, "P6"), knob(230, "P7"), none()}},
     {66, 66, 66}},
    {"ARP", Side::Dark, 3, {
        {knob(233, "TEMPO"), list(234, "PATTERN"), list(235, "DIRECTION")},
        {list(236, "OCTAVES"), list(237, "LENGTH"), knob(238, "TIMING")},
        {list(239, "VELOCITY"), list(240, "PATLEN"), toggle(241, "PATRESET")}},
     {66, 66, 66}},
    {"ARP STEPS", Side::Dark, 2, {
        {list(248, "STEP POSITION"), list(263, "EDIT TYPE"), list(264, "EDIT ACCENT")},
        {toggle(265, "EDIT GLIDE"), list(266, "EDIT TIMING"), list(267, "EDIT LENGTH")}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 37, 268, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

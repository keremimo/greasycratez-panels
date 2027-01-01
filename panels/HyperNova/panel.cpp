// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// HyperNova, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(54, 85, 147), rgb(30, 56, 108), rgb(255, 255, 255), rgb(208, 214, 227), rgb(129, 151, 188), rgb(16, 16, 18)},
    {rgb(54, 85, 147), rgb(30, 56, 108), rgb(255, 255, 255), rgb(208, 214, 227), rgb(129, 151, 188), rgb(16, 16, 18)},
    {rgb(58, 37, 64), rgb(30, 19, 32), rgb(16, 10, 18), rgb(212, 207, 213), rgb(188, 181, 190), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 185, 186, 187, 188, at); }
void env1(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 192, 193, 194, 195, at); }
void env2(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 198, 199, 200, 201, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(227, "FREQUENCY"), knob(313, "REVERB LEVEL"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PROGRAM", Side::Dark, 3, {
        {toggle(325, "BANK -"), toggle(326, "BANK +"), toggle(323, "PROG -")},
        {toggle(324, "PROG +"), knob(250, "PROG LEVEL"), list(4, "POLYPHONY")},
        {list(257, "UNI VOICES"), knob(251, "PORTAMENTO"), knob(258, "UNI DETUNE")}},
     {46, 66, 66}},
    {"PROGRAM 2", Side::Dark, 2, {
        {knob(259, "VCO DRIFT"), knob(262, "START PHASE"), choice(255, "VOICE MODE", "Mono", "Poly")},
        {toggle(256, "UNISON"), toggle(8, "DRUM 1-SHOT"), list(252, "GLIDE TYPE")}},
     {80, 80}},
    {"PROGRAM 3", Side::Dark, 2, {
        {list(327, "OPEN LIST"), choice(253, "PORTA TYPE", "Porta", "Gliss"), choice(254, "PORTA MODE", "Linear", "Exp")},
        {choice(260, "POLY MODE", "Mode 1", "Mode 2"), list(261, "OSC MODE"), list(1, "BANK")}},
     {80, 80}},
    {"ARP", Side::Dark, 3, {
        {toggle(263, "ON"), toggle(5, "LATCH"), toggle(269, "KEYSYNC")},
        {list(270, "ORDER"), list(272, "OCTAVES"), list(266, "SYNC")},
        {knob(267, "GATE"), knob(6, "TEMPO"), choice(265, "BANK", "Mono", "Poly", "User")}},
     {46, 66, 66}},
    {"ARP 2", Side::Dark, 2, {
        {list(268, "VELOCITY"), list(271, "QUANTIZE"), choice(273, "LATCHTYP", "Constant", "Pattern")},
        {knob(264, "PATTERN"), none(), none()}},
     {80, 80}},
    {"ROM", Side::Dark, 1, {
        {toggle(3, "IMPORT ROM"), list(2, "ROM FILE"), none()}},
     {90}},
    {"OSC 1", Side::Dark, 3, {
        {list(10, "WAVE"), list(11, "OCTAVE"), list(12, "SEMI")},
        {knob(13, "CENTS"), knob(15, "PITCHTRK"), knob(112, "MIX")},
        {knob(29, "WIDTH"), knob(23, "HARDNESS"), knob(35, "SYNC")}},
     {66, 66, 66}},
    {"OSC 1B", Side::Dark, 2, {
        {knob(41, "SYNCKEY"), knob(42, "SKEW"), knob(43, "FORMANT")},
        {list(14, "BEND"), knob(21, "WH>LFO1"), knob(22, "AT>LFO1")}},
     {80, 80}},
    {"OSC 2", Side::Dark, 3, {
        {list(44, "WAVE"), list(45, "OCTAVE"), list(46, "SEMI")},
        {knob(47, "CENTS"), knob(49, "PITCHTRK"), knob(118, "MIX")},
        {knob(63, "WIDTH"), knob(57, "HARDNESS"), knob(69, "SYNC")}},
     {66, 66, 66}},
    {"OSC 2B", Side::Dark, 2, {
        {knob(75, "SYNCKEY"), knob(76, "SKEW"), knob(77, "FORMANT")},
        {list(48, "BEND"), knob(55, "WH>LFO1"), knob(56, "AT>LFO1")}},
     {80, 80}},
    {"OSC 3", Side::Dark, 3, {
        {list(78, "WAVE"), list(79, "OCTAVE"), list(80, "SEMI")},
        {knob(81, "CENTS"), knob(83, "PITCHTRK"), knob(124, "MIX")},
        {knob(97, "WIDTH"), knob(91, "HARDNESS"), knob(103, "SYNC")}},
     {66, 66, 66}},
    {"OSC 3B", Side::Dark, 2, {
        {knob(109, "SYNCKEY"), knob(110, "SKEW"), knob(111, "FORMANT")},
        {list(82, "BEND"), knob(89, "WH>LFO1"), knob(90, "AT>LFO1")}},
     {80, 80}},
    {"MIXER", Side::Dark, 3, {
        {knob(142, "NOISE MIX"), knob(130, "RING1*3 MIX"), knob(136, "RING2*3 MIX")},
        {knob(148, "NOISE HARD"), toggle(156, "FM NOISE"), toggle(154, "FM 1*3")},
        {toggle(155, "FM 2*3"), toggle(9, "OSC FLT BYP"), none()}},
     {66, 66, 46}},
    {"MOD 1", Side::Dark, 3, {
        {knob(19, "PITCH L1"), knob(20, "PITCH L2"), knob(17, "PITCH E2")},
        {knob(18, "PITCH E3"), knob(16, "PITCH WH"), knob(33, "WIDTH L1")},
        {knob(34, "WIDTH L2"), knob(31, "WIDTH E2"), knob(32, "WIDTH E3")}},
     {66, 66, 66}},
    {"MOD 1B", Side::Dark, 3, {
        {knob(30, "WIDTH WH"), knob(39, "SYNC L1"), knob(40, "SYNC L2")},
        {knob(37, "SYNC E2"), knob(38, "SYNC E3"), knob(36, "SYNC WH")},
        {knob(27, "HARD L1"), knob(28, "HARD L2"), knob(25, "HARD E2")}},
     {66, 66, 66}},
    {"MOD 1C", Side::Dark, 3, {
        {knob(26, "HARD E3"), knob(24, "HARD WH"), knob(116, "MIX L1")},
        {knob(117, "MIX L2"), knob(114, "MIX E2"), knob(115, "MIX E3")},
        {knob(113, "MIX WH"), none(), none()}},
     {66, 66, 66}},
    {"MOD 2", Side::Dark, 3, {
        {knob(53, "PITCH L1"), knob(54, "PITCH L2"), knob(51, "PITCH E2")},
        {knob(52, "PITCH E3"), knob(50, "PITCH WH"), knob(67, "WIDTH L1")},
        {knob(68, "WIDTH L2"), knob(65, "WIDTH E2"), knob(66, "WIDTH E3")}},
     {66, 66, 66}},
    {"MOD 2B", Side::Dark, 3, {
        {knob(64, "WIDTH WH"), knob(73, "SYNC L1"), knob(74, "SYNC L2")},
        {knob(71, "SYNC E2"), knob(72, "SYNC E3"), knob(70, "SYNC WH")},
        {knob(61, "HARD L1"), knob(62, "HARD L2"), knob(59, "HARD E2")}},
     {66, 66, 66}},
    {"MOD 2C", Side::Dark, 3, {
        {knob(60, "HARD E3"), knob(58, "HARD WH"), knob(122, "MIX L1")},
        {knob(123, "MIX L2"), knob(120, "MIX E2"), knob(121, "MIX E3")},
        {knob(119, "MIX WH"), none(), none()}},
     {66, 66, 66}},
    {"MOD 3", Side::Dark, 3, {
        {knob(87, "PITCH L1"), knob(88, "PITCH L2"), knob(85, "PITCH E2")},
        {knob(86, "PITCH E3"), knob(84, "PITCH WH"), knob(101, "WIDTH L1")},
        {knob(102, "WIDTH L2"), knob(99, "WIDTH E2"), knob(100, "WIDTH E3")}},
     {66, 66, 66}},
    {"MOD 3B", Side::Dark, 3, {
        {knob(98, "WIDTH WH"), knob(107, "SYNC L1"), knob(108, "SYNC L2")},
        {knob(105, "SYNC E2"), knob(106, "SYNC E3"), knob(104, "SYNC WH")},
        {knob(95, "HARD L1"), knob(96, "HARD L2"), knob(93, "HARD E2")}},
     {66, 66, 66}},
    {"MOD 3C", Side::Dark, 3, {
        {knob(94, "HARD E3"), knob(92, "HARD WH"), knob(128, "MIX L1")},
        {knob(129, "MIX L2"), knob(126, "MIX E2"), knob(127, "MIX E3")},
        {knob(125, "MIX WH"), none(), none()}},
     {66, 66, 66}},
    {"MIX MOD", Side::Dark, 3, {
        {knob(146, "NOISE MIX L1"), knob(147, "NOISE MIX L2"), knob(144, "NOISE MIX E2")},
        {knob(145, "NOISE MIX E3"), knob(143, "NOISE MIX WH"), knob(134, "RING1*3 MIX L1")},
        {knob(135, "RING1*3 MIX L2"), knob(132, "RING1*3 MIX E2"), knob(133, "RING1*3 MIX E3")}},
     {66, 66, 66}},
    {"MIX MOD 2", Side::Dark, 2, {
        {knob(131, "RING1*3 MIX WH"), knob(140, "RING2*3 MIX L1"), knob(141, "RING2*3 MIX L2")},
        {knob(138, "RING2*3 MIX E2"), knob(139, "RING2*3 MIX E3"), knob(137, "RING2*3 MIX WH")}},
     {80, 80}},
    {"MIX MOD 3", Side::Dark, 2, {
        {knob(152, "HARD L1"), knob(153, "HARD L2"), knob(150, "HARD E2")},
        {knob(151, "HARD E3"), knob(149, "HARD WH"), none()}},
     {80, 80}},
    {"FILTER", Side::Dark, 3, {
        {list(226, "FILTER SLOPE"), list(225, "FILTER TYPE"), knob(228, "RESONANCE")},
        {knob(229, "OVERDRIVE"), knob(230, "Q NORMALISE"), knob(231, "FLT TRACKING")},
        {knob(232, "FLT WIDTH"), knob(233, "OD CURVE"), knob(238, "FREQ LFO1")}},
     {66, 66, 66}},
    {"FILTER 2", Side::Dark, 3, {
        {knob(239, "FREQ LFO2"), knob(236, "FREQ ENV2"), knob(237, "FREQ ENV3")},
        {knob(246, "RES LFO1"), knob(247, "RES LFO2"), knob(244, "RES ENV2")},
        {knob(245, "RES ENV3"), none(), none()}},
     {66, 66, 66}},
    {"FLT MOD", Side::Dark, 3, {
        {knob(234, "FREQ WHEEL"), knob(235, "FREQ AT"), knob(240, "FREQ WH>L2")},
        {knob(241, "FREQ AT>L2"), knob(242, "RES WHEEL"), knob(243, "RES AT")},
        {knob(248, "RES WH>L2"), knob(249, "RES AT>L2"), none()}},
     {66, 66, 66}},
    {"LFOS", Side::Dark, 3, {
        {list(158, "WAVE"), list(167, "RANGE"), choice(165, "TRIGGER", "Freewheel", "Keysync")},
        {choice(166, "DLYTRIG", "Multi", "Single"), list(164, "SYNC"), list(169, "DLYSYNC")},
        {knob(160, "SPEED"), knob(157, "DELAY"), knob(159, "OFFSET")}},
     {66, 66, 66}},
    {"LFOS 2", Side::Dark, 2, {
        {knob(168, "LFO1 SLEW"), knob(161, "LFO1 SPD E3"), knob(162, "LFO1 SPD WH")},
        {knob(163, "LFO1 SPD AT"), list(170, "LFO1 DLYMODE"), list(172, "LFO2 WAVE")}},
     {80, 80}},
    {"LFOS 3", Side::Dark, 3, {
        {list(181, "RANGE"), choice(179, "TRIGGER", "Freewheel", "Keysync"), choice(180, "DLYTRIG", "Multi", "Single")},
        {list(178, "SYNC"), list(183, "DLYSYNC"), knob(174, "SPEED")},
        {knob(171, "DELAY"), knob(173, "OFFSET"), knob(182, "SLEW")}},
     {66, 66, 66}},
    {"LFOS 4", Side::Dark, 2, {
        {knob(175, "SPD E3"), knob(176, "SPD WH"), knob(177, "SPD AT")},
        {list(184, "DLYMODE"), none(), none()}},
     {80, 80}},
    {"ENV 1", Side::Dark, 2, {
        {knob(185, "ATTACK"), knob(186, "DECAY"), knob(187, "SUSTAIN")},
        {knob(188, "RELEASE"), none(), none()}},
     {66, 66}, -1, env0, 64},
    {"ENV 1B", Side::Dark, 2, {
        {toggle(204, "MULTI"), knob(189, "VELOCITY"), knob(205, "KEYTRK")},
        {knob(190, "WHEEL"), knob(191, "AT"), knob(209, "SUSRATE")}},
     {80, 80}},
    {"ENV 1C", Side::Dark, 2, {
        {knob(207, "SUSTIME"), knob(206, "AD REP"), knob(208, "LVLTRK")},
        {knob(210, "LVLNOTE"), none(), none()}},
     {80, 80}},
    {"ENV 2", Side::Dark, 2, {
        {knob(192, "ATTACK"), knob(193, "DECAY"), knob(194, "SUSTAIN")},
        {knob(195, "RELEASE"), none(), none()}},
     {66, 66}, -1, env1, 64},
    {"ENV 2B", Side::Dark, 3, {
        {toggle(211, "MULTI"), knob(197, "DELAY"), knob(196, "VELOCITY")},
        {knob(212, "KEYTRK"), knob(213, "AD REP"), knob(216, "SUSRATE")},
        {knob(214, "SUSTIME"), knob(215, "LVLTRK"), knob(217, "LVLNOTE")}},
     {66, 66, 66}},
    {"ENV 3", Side::Dark, 2, {
        {knob(198, "ATTACK"), knob(199, "DECAY"), knob(200, "SUSTAIN")},
        {knob(201, "RELEASE"), none(), none()}},
     {66, 66}, -1, env2, 64},
    {"ENV 3B", Side::Dark, 3, {
        {toggle(218, "MULTI"), knob(203, "DELAY"), knob(202, "VELOCITY")},
        {knob(219, "KEYTRK"), knob(220, "AD REP"), knob(223, "SUSRATE")},
        {knob(221, "SUSTIME"), knob(222, "LVLTRK"), knob(224, "LVLNOTE")}},
     {66, 66, 66}},
    {"DIST/EQ", Side::Dark, 3, {
        {toggle(7, "FX BYPASS"), list(274, "FX CONFIG"), list(291, "COMB SYNC")},
        {knob(277, "DISTORTION"), knob(278, "DIST WHEEL"), knob(279, "DIST CURVE")},
        {knob(280, "GAIN COMP"), knob(282, "EQ BASS"), knob(283, "EQ TREBLE")}},
     {66, 66, 66}},
    {"DIST/EQ 2", Side::Dark, 2, {
        {knob(319, "PAN"), knob(276, "DRY LEVEL"), knob(284, "COMB FREQ")},
        {knob(285, "COMB BOOST"), knob(286, "COMB SPEED"), knob(287, "COMB DEPTH")}},
     {80, 80}},
    {"DIST/EQ 3", Side::Dark, 2, {
        {knob(288, "COMB SPREAD"), knob(289, "COMB BOOST WH"), knob(290, "COMB FREQ WH")},
        {knob(281, "DIST OUTPUT"), none(), none()}},
     {80, 80}},
    {"CHORUS", Side::Dark, 3, {
        {list(297, "TYPE"), knob(292, "LEVEL"), knob(294, "SPEED")},
        {knob(295, "DEPTH"), knob(296, "FDBK"), knob(299, "DELAY")},
        {knob(300, "WAVE"), knob(303, "WIDTH"), knob(293, "WHEEL")}},
     {66, 66, 66}},
    {"CHORUS 2", Side::Dark, 3, {
        {knob(301, "SPEED 2"), knob(302, "INERTIA"), knob(321, "PAN SPEED")},
        {knob(322, "PAN DEPTH"), list(320, "PAN TYPE"), list(298, "CHORUS SYNC")},
        {list(304, "WHEEL MODE"), none(), none()}},
     {66, 66, 66}},
    {"DLY/REV", Side::Dark, 3, {
        {knob(305, "DELAY LEVEL"), knob(307, "DELAY TIME"), knob(308, "DELAY FDBK")},
        {knob(309, "DELAY DAMP"), knob(310, "DELAY WIDTH"), knob(306, "DELAY WHEEL")},
        {knob(315, "REVERB DECAY"), knob(316, "REVERB DAMP"), knob(314, "REVERB WHEEL")}},
     {66, 66, 66}},
    {"DLY/REV 2", Side::Dark, 2, {
        {list(311, "DELAY SYNC"), list(312, "DELAY RATIO"), list(317, "REVERB TYPE")},
        {list(318, "EARLY REFL"), none(), none()}},
     {80, 80}},
    {"STEREO", Side::Dark, 2, {
        {knob(275, "FX MORPH"), knob(330, "BALANCE"), knob(331, "OUTPUT WIDTH")},
        {list(328, "PAN SYNC"), toggle(329, "PAN EFFECTS"), none()}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 48, 332, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

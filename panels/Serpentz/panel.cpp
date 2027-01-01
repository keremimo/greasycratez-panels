// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Serpentz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(44, 44, 44), rgb(22, 22, 22), rgb(255, 255, 255), rgb(188, 188, 188), rgb(157, 94, 77), rgb(255, 255, 255)},
    {rgb(44, 44, 44), rgb(22, 22, 22), rgb(255, 255, 255), rgb(188, 188, 188), rgb(157, 94, 77), rgb(255, 255, 255)},
    {rgb(55, 22, 26), rgb(28, 11, 13), rgb(15, 6, 7), rgb(211, 204, 205), rgb(187, 176, 177), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 194, 196, 197, 198, at); }
constexpr Steps steps1 {380, 8};

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(122, "F1 CUTOFF"), knob(123, "F1 RESONANCE"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"MAIN", Side::Dark, 3, {
        {list(1, "SOUND"), knob(3, "OSC 1 WAVE"), knob(18, "OSC 2 WAVE")},
        {knob(32, "OSC 3 WAVE"), list(258, "LFO 1 WAVE"), list(37, "TWIST 1 MODE")},
        {list(53, "TWIST 2 MODE"), list(121, "F1 TYPE"), list(131, "F2 TYPE")}},
     {66, 66, 66}},
    {"MAIN 2", Side::Dark, 2, {
        {knob(105, "OSC 1 VOL"), knob(44, "TWIST 1 DRY/WET"), knob(60, "TWIST 2 DRY/WET")},
        {knob(108, "OSC 2 VOL"), knob(76, "TWIST 3 DRY/WET"), knob(92, "TWIST 4 DRY/WET")}},
     {80, 80}},
    {"MAIN 3", Side::Dark, 3, {
        {knob(111, "OSC 3 VOL"), knob(114, "RING VOL"), knob(117, "NOISE VOL")},
        {knob(133, "F2 CUTOFF"), knob(141, "AMP LEVEL"), list(402, "VOICES")},
        {list(353, "POLYPHONY"), knob(125, "F1 ENV 1 AMT"), knob(129, "F1 DRIVE")}},
     {66, 66, 66}},
    {"MAIN 4", Side::Dark, 2, {
        {knob(7, "OSC 1 SCAN"), knob(41, "TWIST 1 DEPTH"), knob(57, "TWIST 2 DEPTH")},
        {knob(73, "TWIST 3 DEPTH"), none(), none()}},
     {80, 80}},
    {"MAIN 5", Side::Dark, 2, {
        {knob(194, "2 ATTACK"), knob(196, "2 DECAY"), knob(197, "2 SUSTAIN")},
        {knob(198, "2 RELEASE"), none(), none()}},
     {66, 66}, -1, env0, 64},
    {"FILTERS", Side::Dark, 3, {
        {knob(126, "F1 LFO 1 AMT"), knob(127, "F1 VEL ENV"), knob(128, "F1 KEYTRACK")},
        {knob(134, "F2 RESONANCE"), knob(132, "F2 MORPH"), knob(135, "F2 ENV 1 AMT")},
        {knob(136, "F2 LFO 1 AMT"), knob(137, "F2 VEL ENV"), knob(138, "F2 KEYTRACK")}},
     {66, 66, 66}},
    {"AMP", Side::Dark, 3, {
        {knob(140, "AMP VELOCITY"), knob(139, "AMP LFO 2 AMT"), choice(130, "F1 DRIVE PLACE", "Pre", "Post")},
        {knob(124, "F1 VOWEL"), list(388, "F1 VOWEL ORDER"), knob(360, "PITCH BEND")},
        {list(371, "SUSTAIN MODE"), none(), none()}},
     {66, 66, 66}},
    {"VOICE", Side::Dark, 3, {
        {list(354, "DENSITY"), knob(355, "DETUNE"), knob(356, "DRIFT")},
        {toggle(357, "RANDOM PHASE"), list(358, "STEREO MODE"), knob(359, "STEREO WIDTH")},
        {list(365, "GLIDE"), knob(366, "GLIDE TIME"), knob(367, "GLIDE CURVE")}},
     {66, 66, 66}},
    {"VOICE 2", Side::Dark, 2, {
        {toggle(368, "GLIDE LEGATO"), knob(364, "VIBRATO AMT"), knob(361, "VIBRATO RATE")},
        {toggle(363, "VIBRATO BPM SYNC"), list(362, "VIBRATO RATE SYNC"), none()}},
     {80, 80}},
    {"OSC 1", Side::Dark, 2, {
        {choice(2, "1 MODE", "Single", "Scan"), list(16, "1 BITS"), knob(4, "1 SEMI")},
        {knob(5, "1 CENT"), knob(6, "1 KEYTRACK"), none()}},
     {80, 80}},
    {"OSC 1B", Side::Dark, 3, {
        {knob(8, "1 SLOT 1"), knob(9, "1 SLOT 2"), knob(10, "1 SLOT 3")},
        {knob(11, "1 SLOT 4"), knob(12, "1 SLOT 5"), knob(13, "1 SLOT 6")},
        {knob(14, "1 SLOT 7"), knob(15, "1 SLOT 8"), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 8, 8},
    {"OSC 2", Side::Dark, 2, {
        {choice(17, "2 MODE", "Single", "Scan"), knob(22, "2 SCAN"), list(31, "2 BITS")},
        {knob(19, "2 SEMI"), knob(20, "2 CENT"), knob(21, "2 KEYTRACK")}},
     {80, 80}},
    {"OSC 2B", Side::Dark, 3, {
        {knob(23, "2 SLOT 1"), knob(24, "2 SLOT 2"), knob(25, "2 SLOT 3")},
        {knob(26, "2 SLOT 4"), knob(27, "2 SLOT 5"), knob(28, "2 SLOT 6")},
        {knob(29, "2 SLOT 7"), knob(30, "2 SLOT 8"), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 23, 8},
    {"OSC 3", Side::Dark, 3, {
        {knob(33, "OSC 3 SEMI"), knob(34, "OSC 3 CENT"), knob(35, "OSC 3 KEYTRACK")},
        {list(36, "OSC 3 BITS"), list(104, "NOISE TYPE"), list(101, "RING SOURCE 1")},
        {list(102, "RING SOURCE 2"), knob(103, "RING DEPTH"), none()}},
     {66, 66, 66}},
    {"MIX", Side::Dark, 2, {
        {knob(106, "OSC 1 PAN"), knob(109, "OSC 2 PAN"), knob(112, "OSC 3 PAN")},
        {knob(115, "RING PAN"), knob(107, "OSC 1 F1/F2"), knob(110, "OSC 2 F1/F2")}},
     {80, 80}},
    {"MIX 2", Side::Dark, 2, {
        {knob(113, "OSC 3 F1/F2"), knob(116, "RING F1/F2"), knob(118, "NOISE PAN")},
        {knob(119, "NOISE F1/F2"), choice(120, "FLT ROUTING", "Series", "Parallel"), none()}},
     {80, 80}},
    {"TWIST 1", Side::Dark, 2, {
        {list(38, "1 FM SOURCE"), list(39, "1 SYNC SOURCE"), knob(40, "1 RATIO")},
        {knob(42, "1 WINDOW"), knob(43, "1 FEEDBACK"), none()}},
     {80, 80}},
    {"TWIST 1B", Side::Dark, 3, {
        {knob(45, "1 WARP 1"), knob(46, "1 WARP 2"), knob(47, "1 WARP 3")},
        {knob(48, "1 WARP 4"), knob(49, "1 WARP 5"), knob(50, "1 WARP 6")},
        {knob(51, "1 WARP 7"), knob(52, "1 WARP 8"), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 45, 8},
    {"TWIST 2", Side::Dark, 2, {
        {list(54, "2 FM SOURCE"), list(55, "2 SYNC SOURCE"), knob(56, "2 RATIO")},
        {knob(58, "2 WINDOW"), knob(59, "2 FEEDBACK"), none()}},
     {80, 80}},
    {"TWIST 2B", Side::Dark, 3, {
        {knob(61, "2 WARP 1"), knob(62, "2 WARP 2"), knob(63, "2 WARP 3")},
        {knob(64, "2 WARP 4"), knob(65, "2 WARP 5"), knob(66, "2 WARP 6")},
        {knob(67, "2 WARP 7"), knob(68, "2 WARP 8"), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 61, 8},
    {"TWIST 3", Side::Dark, 2, {
        {list(69, "3 MODE"), list(70, "3 FM SOURCE"), list(71, "3 SYNC SOURCE")},
        {knob(72, "3 RATIO"), knob(74, "3 WINDOW"), knob(75, "3 FEEDBACK")}},
     {80, 80}},
    {"TWIST 3B", Side::Dark, 3, {
        {knob(77, "3 WARP 1"), knob(78, "3 WARP 2"), knob(79, "3 WARP 3")},
        {knob(80, "3 WARP 4"), knob(81, "3 WARP 5"), knob(82, "3 WARP 6")},
        {knob(83, "3 WARP 7"), knob(84, "3 WARP 8"), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 77, 8},
    {"TWIST 4", Side::Dark, 3, {
        {list(85, "4 MODE"), list(86, "4 FM SOURCE"), list(87, "4 SYNC SOURCE")},
        {knob(88, "4 RATIO"), knob(89, "4 DEPTH"), knob(90, "4 WINDOW")},
        {knob(91, "4 FEEDBACK"), none(), none()}},
     {66, 66, 66}},
    {"TWIST 4B", Side::Dark, 3, {
        {knob(93, "4 WARP 1"), knob(94, "4 WARP 2"), knob(95, "4 WARP 3")},
        {knob(96, "4 WARP 4"), knob(97, "4 WARP 5"), knob(98, "4 WARP 6")},
        {knob(99, "4 WARP 7"), knob(100, "4 WARP 8"), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 93, 8},
    {"ENV 1", Side::Dark, 3, {
        {knob(173, "1 DELAY"), knob(174, "1 ATTACK"), knob(175, "1 HOLD")},
        {knob(176, "1 DECAY"), knob(177, "1 SUSTAIN"), knob(178, "1 RELEASE")},
        {knob(188, "1 LOOP"), toggle(187, "1 BPM SYNC"), knob(184, "1 ATK CURVE")}},
     {66, 66, 66}},
    {"ENV 1B", Side::Dark, 2, {
        {knob(185, "1 DECAY CURVE"), knob(186, "1 REL CURVE"), list(192, "1 QUANTIZE")},
        {toggle(189, "1 LEGATO"), toggle(190, "1 RESET"), toggle(191, "1 FREERUN")}},
     {80, 60}},
    {"ENV 2", Side::Dark, 2, {
        {knob(193, "2 DELAY"), knob(195, "2 HOLD"), knob(208, "2 LOOP")},
        {toggle(207, "2 BPM SYNC"), knob(204, "2 ATK CURVE"), knob(205, "2 DECAY CURVE")}},
     {80, 80}},
    {"ENV 2B", Side::Dark, 2, {
        {knob(206, "2 REL CURVE"), list(212, "2 QUANTIZE"), toggle(209, "2 LEGATO")},
        {toggle(210, "2 RESET"), toggle(211, "2 FREERUN"), none()}},
     {80, 60}},
    {"ENV SYNC", Side::Dark, 2, {
        {list(179, "1 DELAY SYNC"), list(180, "1 ATTACK SYNC"), list(181, "1 HOLD SYNC")},
        {list(182, "1 DECAY SYNC"), list(183, "1 REL SYNC"), list(199, "2 DELAY SYNC")}},
     {80, 80}},
    {"ENV SYNC 2", Side::Dark, 2, {
        {list(200, "2 ATTACK SYNC"), list(201, "2 HOLD SYNC"), list(202, "2 DECAY SYNC")},
        {list(203, "2 REL SYNC"), none(), none()}},
     {80, 80}},
    {"HW ENV 3", Side::Dark, 3, {
        {knob(213, "3 DELAY"), knob(214, "3 ATTACK"), knob(215, "3 HOLD")},
        {knob(216, "3 DECAY"), knob(217, "3 SUSTAIN"), knob(218, "3 RELEASE")},
        {knob(223, "3 LOOP"), toggle(222, "3 BPM SYNC"), knob(219, "3 ATK CURVE")}},
     {66, 66, 66}},
    {"HW ENV 3B", Side::Dark, 2, {
        {knob(220, "3 DECAY CURVE"), knob(221, "3 REL CURVE"), list(227, "3 QUANTIZE")},
        {toggle(224, "3 LEGATO"), toggle(225, "3 RESET"), toggle(226, "3 FREERUN")}},
     {80, 60}},
    {"HW ENV 4", Side::Dark, 3, {
        {knob(228, "4 DELAY"), knob(229, "4 ATTACK"), knob(230, "4 HOLD")},
        {knob(231, "4 DECAY"), knob(232, "4 SUSTAIN"), knob(233, "4 RELEASE")},
        {knob(238, "4 LOOP"), toggle(237, "4 BPM SYNC"), knob(234, "4 ATK CURVE")}},
     {66, 66, 66}},
    {"HW ENV 4B", Side::Dark, 2, {
        {knob(235, "4 DECAY CURVE"), knob(236, "4 REL CURVE"), list(242, "4 QUANTIZE")},
        {toggle(239, "4 LEGATO"), toggle(240, "4 RESET"), toggle(241, "4 FREERUN")}},
     {80, 60}},
    {"HW ENV 5", Side::Dark, 3, {
        {knob(243, "5 DELAY"), knob(244, "5 ATTACK"), knob(245, "5 HOLD")},
        {knob(246, "5 DECAY"), knob(247, "5 SUSTAIN"), knob(248, "5 RELEASE")},
        {knob(253, "5 LOOP"), toggle(252, "5 BPM SYNC"), knob(249, "5 ATK CURVE")}},
     {66, 66, 66}},
    {"HW ENV 5B", Side::Dark, 2, {
        {knob(250, "5 DECAY CURVE"), knob(251, "5 REL CURVE"), list(257, "5 QUANTIZE")},
        {toggle(254, "5 LEGATO"), toggle(255, "5 RESET"), toggle(256, "5 FREERUN")}},
     {80, 60}},
    {"LFO 1", Side::Dark, 3, {
        {knob(270, "1 RATE"), knob(269, "1 LEVEL"), knob(268, "1 PHASE")},
        {toggle(259, "1 BPM SYNC"), list(271, "1 RATE SYNC"), list(265, "1 DELAY SYNC")},
        {list(266, "1 FADE SYNC"), knob(263, "1 DELAY"), knob(264, "1 FADE")}},
     {66, 66, 66}},
    {"LFO 1B", Side::Dark, 2, {
        {choice(260, "1 TRIG SYNC", "Poly", "Single", "Off"), choice(267, "1 ONE SHOT", "Off", "On", "Step"), toggle(261, "1 SMOOTH")},
        {list(272, "1 QUANTIZE"), knob(262, "1 STEPS"), none()}},
     {80, 80}},
    {"LFO 2", Side::Dark, 3, {
        {list(273, "2 WAVE"), knob(285, "2 RATE"), knob(284, "2 LEVEL")},
        {knob(283, "2 PHASE"), toggle(274, "2 BPM SYNC"), list(286, "2 RATE SYNC")},
        {list(280, "2 DELAY SYNC"), list(281, "2 FADE SYNC"), knob(278, "2 DELAY")}},
     {66, 66, 66}},
    {"LFO 2B", Side::Dark, 2, {
        {knob(279, "2 FADE"), choice(275, "2 TRIG SYNC", "Poly", "Single", "Off"), choice(282, "2 ONE SHOT", "Off", "On", "Step")},
        {toggle(276, "2 SMOOTH"), list(287, "2 QUANTIZE"), knob(277, "2 STEPS")}},
     {80, 80}},
    {"STEPS", Side::Dark, 2, {
        {list(423, "STEP LFO"), knob(424, "STEP"), knob(425, "STEP VALUE")},
        {list(426, "TRIG ENV"), list(427, "TRIG SLOT"), list(428, "TRIG SOURCE")}},
     {80, 80}},
    {"HW LFO 3", Side::Dark, 3, {
        {list(288, "3 WAVE"), knob(300, "3 RATE"), knob(299, "3 LEVEL")},
        {knob(298, "3 PHASE"), toggle(289, "3 BPM SYNC"), list(301, "3 RATE SYNC")},
        {list(295, "3 DELAY SYNC"), list(296, "3 FADE SYNC"), knob(293, "3 DELAY")}},
     {66, 66, 66}},
    {"HW LFO 3B", Side::Dark, 2, {
        {knob(294, "3 FADE"), choice(290, "3 TRIG SYNC", "Poly", "Single", "Off"), choice(297, "3 ONE SHOT", "Off", "On", "Step")},
        {toggle(291, "3 SMOOTH"), list(302, "3 QUANTIZE"), knob(292, "3 STEPS")}},
     {80, 80}},
    {"HW LFO 4", Side::Dark, 3, {
        {list(303, "4 WAVE"), knob(315, "4 RATE"), knob(314, "4 LEVEL")},
        {knob(313, "4 PHASE"), toggle(304, "4 BPM SYNC"), list(316, "4 RATE SYNC")},
        {list(310, "4 DELAY SYNC"), list(311, "4 FADE SYNC"), knob(308, "4 DELAY")}},
     {66, 66, 66}},
    {"HW LFO 4B", Side::Dark, 2, {
        {knob(309, "4 FADE"), choice(305, "4 TRIG SYNC", "Poly", "Single", "Off"), choice(312, "4 ONE SHOT", "Off", "On", "Step")},
        {toggle(306, "4 SMOOTH"), list(317, "4 QUANTIZE"), knob(307, "4 STEPS")}},
     {80, 80}},
    {"HW LFO 5", Side::Dark, 3, {
        {list(318, "5 WAVE"), knob(330, "5 RATE"), knob(329, "5 LEVEL")},
        {knob(328, "5 PHASE"), toggle(319, "5 BPM SYNC"), list(331, "5 RATE SYNC")},
        {list(325, "5 DELAY SYNC"), list(326, "5 FADE SYNC"), knob(323, "5 DELAY")}},
     {66, 66, 66}},
    {"HW LFO 5B", Side::Dark, 2, {
        {knob(324, "5 FADE"), choice(320, "5 TRIG SYNC", "Poly", "Single", "Off"), choice(327, "5 ONE SHOT", "Off", "On", "Step")},
        {toggle(321, "5 SMOOTH"), list(332, "5 QUANTIZE"), knob(322, "5 STEPS")}},
     {80, 80}},
    {"LINK", Side::Dark, 3, {
        {list(403, "MIDI CHANNEL"), list(404, "OUTPUT"), list(405, "CLOCK OUT")},
        {choice(406, "RECALL", "Off", "Edits", "Whole"), toggle(407, "KNOB SYNC"), choice(408, "PACE", "Normal", "Slow")},
        {toggle(409, "H128 IS FREE"), toggle(413, "PANIC"), list(400, "SYNTH BANK")}},
     {66, 66, 66}},
    {"LINK 2", Side::Dark, 3, {
        {knob(401, "SYNTH PATCH"), toggle(410, "PULL"), toggle(411, "PUSH")},
        {toggle(412, "SEND EDITS"), knob(429, "STATUS"), knob(432, "LAST MESSAGE")},
        {knob(433, "LOAD"), none(), none()}},
     {66, 66, 66}},
    {"LINK 2", Side::Dark, 1, {
        {knob(399, "SYNTH VOLUME"), knob(430, "PORT"), knob(431, "FIRMWARE")}},
     {90}},
    {"HW MACRO", Side::Dark, 3, {
        {knob(345, "1"), knob(346, "2"), knob(347, "3")},
        {knob(348, "4"), knob(349, "5"), knob(350, "6")},
        {knob(351, "7"), knob(352, "8"), none()}},
     {66, 66, 66}},
    {"HW MACRO 2", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps1},
    {"HW ROUTE", Side::Dark, 3, {
        {knob(414, "ROUTE"), knob(415, "SOURCE"), knob(416, "DESTINATION")},
        {knob(417, "ROUTE DEPTH"), list(418, "MACRO"), list(419, "MACRO ROW")},
        {knob(420, "MACRO DEST"), knob(421, "MACRO DEPTH"), knob(422, "MACRO BTN")}},
     {66, 66, 66}},
    {"HW ARP", Side::Dark, 3, {
        {toggle(333, "ON"), list(334, "DIVISION"), list(339, "MODE")},
        {list(338, "OCTAVE"), list(337, "OCT MODE"), knob(336, "GATE")},
        {knob(335, "SWING"), knob(340, "LENGTH"), knob(342, "PHRASE")}},
     {66, 66, 66}},
    {"HW ARP 2", Side::Dark, 3, {
        {knob(343, "RATCHET"), knob(344, "CHANCE"), knob(394, "STEP OFFSET")},
        {knob(391, "TEMPO"), toggle(393, "LATCH"), toggle(341, "TAP TRIG")},
        {toggle(392, "CLOCK LOCK"), none(), none()}},
     {66, 66, 46}},
    {"HW FX", Side::Dark, 3, {
        {list(142, "PRE-FX TYPE"), knob(144, "PRE-FX PARAM 1"), knob(145, "PRE-FX PARAM 2")},
        {knob(146, "PRE-FX PARAM 3"), knob(147, "PRE-FX PARAM 4"), knob(148, "PRE-FX PARAM 5")},
        {list(143, "PRE-FX SIDECHAIN"), knob(149, "PRE-FX DRY/WET"), list(150, "POST-FX TYPE")}},
     {66, 66, 66}},
    {"HW FX 2", Side::Dark, 3, {
        {knob(152, "PARAM 1"), knob(153, "PARAM 2"), knob(154, "PARAM 3")},
        {knob(155, "PARAM 4"), knob(156, "PARAM 5"), list(151, "SIDECHAIN")},
        {knob(157, "DRY/WET"), none(), none()}},
     {66, 66, 66}},
    {"HW DELAY", Side::Dark, 3, {
        {list(158, "DELAY TYPE"), toggle(159, "DELAY BPM SYNC"), knob(160, "DELAY TIME")},
        {list(161, "DELAY TIME SYNC"), knob(162, "DELAY FDBK"), knob(163, "DELAY FEED TONE")},
        {knob(164, "DELAY WET TONE"), knob(165, "DELAY DRY/WET"), list(166, "REVERB TYPE")}},
     {66, 66, 66}},
    {"HW DELAY 2", Side::Dark, 2, {
        {knob(167, "TIME"), knob(171, "PRE-DELAY"), knob(172, "DRY/WET")},
        {knob(168, "TONE"), knob(169, "HI DAMP"), knob(170, "LO DAMP")}},
     {80, 80}},
    {"HW VOICE", Side::Dark, 2, {
        {toggle(369, "WARM MODE"), toggle(370, "SNAP"), knob(389, "SCALE")},
        {list(390, "SCALE KEY"), none(), none()}},
     {80, 80}},
    {"HW VOICE 2", Side::Dark, 3, {
        {knob(372, "MOD 1"), knob(373, "MOD 2"), knob(374, "MOD 3")},
        {knob(375, "MOD 4"), knob(376, "MOD 5"), knob(377, "MOD 6")},
        {knob(378, "MOD 7"), knob(379, "MOD 8"), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 372, 8},
    {"HW VOICE 3", Side::Dark, 2, {
        {list(395, "MODE"), list(396, "KEY SPAN"), list(397, "OCTAVE")},
        {knob(398, "GLIDE"), none(), none()}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 63, 434, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

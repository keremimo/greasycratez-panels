// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Patchz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(47, 47, 48), rgb(24, 24, 25), rgb(255, 255, 255), rgb(189, 189, 189), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(47, 47, 48), rgb(24, 24, 25), rgb(255, 255, 255), rgb(189, 189, 189), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(56, 22, 27), rgb(28, 11, 14), rgb(15, 6, 8), rgb(211, 204, 205), rgb(187, 176, 177), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 46, 47, 48, 49, at); }
constexpr Steps steps1 {84, 8};

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(26, "CUTOFF"), knob(27, "PEAK"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PATCHZ", Side::Dark, 2, {
        {knob(2, "OSC 1 TUNE"), knob(6, "OSC 2 TUNE"), knob(10, "OSC 3 TUNE")},
        {knob(25, "MIX DRIVE"), knob(50, "ENV 2 ATTACK"), knob(51, "ENV 2 DECAY")}},
     {80, 80}},
    {"PATCHZ 2", Side::Dark, 2, {
        {knob(46, "1 ATTACK"), knob(47, "1 DECAY"), knob(48, "1 SUSTAIN")},
        {knob(49, "1 RELEASE"), none(), none()}},
     {66, 66}, -1, env0, 64},
    {"PATCHZ 3", Side::Dark, 3, {
        {knob(18, "LFO RATE"), knob(17, "GLIDE"), knob(96, "DELAY MIX")},
        {list(61, "BEND RANGE"), knob(62, "SPREAD"), knob(16, "DRIFT")},
        {list(1, "OSC 1 RANGE"), list(5, "OSC 2 RANGE"), list(9, "OSC 3 RANGE")}},
     {66, 66, 66}},
    {"PATCHZ 4", Side::Dark, 3, {
        {choice(15, "NOISE COLOUR", "White", "Pink"), knob(22, "MIX A"), knob(23, "MIX B")},
        {knob(24, "MIX C"), knob(44, "BANK LEVEL"), knob(45, "BANK DRY")},
        {knob(54, "AMP 1 LEVEL"), choice(55, "AMP 1 CURVE", "Linear", "Expo"), knob(56, "AMP 2 LEVEL")}},
     {66, 66, 66}},
    {"PATCHZ 5", Side::Dark, 2, {
        {choice(57, "AMP 2 CURVE", "Linear", "Expo"), knob(52, "ENV 2 SUSTAIN"), knob(53, "ENV 2 RELEASE")},
        {knob(98, "PATCH LEVEL"), none(), none()}},
     {80, 80}},
    {"PATCH BAY", Side::Dark, 3, {
        {list(103, "A1"), list(104, "B1"), list(105, "C1")},
        {list(106, "D1"), list(107, "E1"), list(108, "F1")},
        {list(109, "G1"), list(110, "H1"), list(111, "I1")}},
     {66, 66, 66}},
    {"PATCH BAY 2", Side::Dark, 3, {
        {list(112, "J1"), list(113, "K1"), list(114, "L1")},
        {list(115, "M1"), list(116, "N1"), list(117, "O1")},
        {list(118, "P1"), list(119, "A2"), list(120, "B2")}},
     {66, 66, 66}},
    {"PATCH BAY 3", Side::Dark, 3, {
        {list(121, "C2"), list(122, "D2"), list(123, "E2")},
        {list(124, "F2"), list(125, "G2"), list(126, "H2")},
        {list(127, "I2"), list(128, "J2"), list(129, "K2")}},
     {66, 66, 66}},
    {"PATCH BAY 4", Side::Dark, 3, {
        {list(130, "L2"), list(131, "M2"), list(132, "N2")},
        {list(133, "O2"), list(134, "P2"), list(135, "A3")},
        {list(136, "B3"), list(137, "C3"), list(138, "D3")}},
     {66, 66, 66}},
    {"PATCH BAY 5", Side::Dark, 3, {
        {list(139, "E3"), list(140, "F3"), list(141, "G3")},
        {list(142, "H3"), list(143, "I3"), list(144, "J3")},
        {list(145, "K3"), list(146, "L3"), list(147, "M3")}},
     {66, 66, 66}},
    {"PATCH BAY 6", Side::Dark, 3, {
        {list(148, "N3"), list(149, "O3"), list(150, "P3")},
        {list(151, "A4"), list(152, "B4"), list(153, "C4")},
        {list(154, "D4"), list(155, "E4"), list(156, "F4")}},
     {66, 66, 66}},
    {"PATCH BAY 7", Side::Dark, 3, {
        {list(157, "G4"), list(158, "H4"), list(159, "I4")},
        {list(160, "J4"), list(161, "K4"), list(162, "L4")},
        {list(163, "M4"), list(164, "N4"), list(165, "O4")}},
     {66, 66, 66}},
    {"PATCH BAY 8", Side::Dark, 3, {
        {list(166, "P4"), list(167, "A5"), list(168, "B5")},
        {list(169, "C5"), list(170, "D5"), list(171, "E5")},
        {list(172, "F5"), list(173, "G5"), list(174, "H5")}},
     {66, 66, 66}},
    {"PATCH BAY 9", Side::Dark, 3, {
        {list(175, "I5"), list(176, "J5"), list(177, "K5")},
        {list(178, "L5"), list(179, "M5"), list(180, "N5")},
        {list(181, "O5"), list(182, "P5"), list(183, "A6")}},
     {66, 66, 66}},
    {"PATCH BAY 10", Side::Dark, 3, {
        {list(184, "B6"), list(185, "C6"), list(186, "D6")},
        {list(187, "E6"), list(188, "F6"), list(189, "G6")},
        {list(190, "H6"), list(191, "I6"), list(192, "J6")}},
     {66, 66, 66}},
    {"PATCH BAY 11", Side::Dark, 3, {
        {list(193, "K6"), list(194, "L6"), list(195, "M6")},
        {list(196, "N6"), list(197, "O6"), list(198, "P6")},
        {list(199, "A7"), list(200, "B7"), list(201, "C7")}},
     {66, 66, 66}},
    {"PATCH BAY 12", Side::Dark, 3, {
        {list(202, "D7"), list(203, "E7"), list(204, "F7")},
        {list(205, "G7"), list(206, "H7"), list(207, "I7")},
        {list(208, "J7"), list(209, "K7"), list(210, "L7")}},
     {66, 66, 66}},
    {"PATCH BAY 13", Side::Dark, 3, {
        {list(211, "M7"), list(212, "N7"), list(213, "O7")},
        {list(214, "P7"), list(215, "A8"), list(216, "B8")},
        {list(217, "C8"), list(218, "D8"), list(219, "E8")}},
     {66, 66, 66}},
    {"PATCH BAY 14", Side::Dark, 3, {
        {list(220, "F8"), list(221, "G8"), list(222, "H8")},
        {list(223, "I8"), list(224, "J8"), list(225, "K8")},
        {list(226, "L8"), list(227, "M8"), list(228, "N8")}},
     {66, 66, 66}},
    {"PATCH BAY 15", Side::Dark, 3, {
        {list(229, "O8"), list(230, "P8"), list(231, "A9")},
        {list(232, "B9"), list(233, "C9"), list(234, "D9")},
        {list(235, "E9"), list(236, "F9"), list(237, "G9")}},
     {66, 66, 66}},
    {"PATCH BAY 16", Side::Dark, 3, {
        {list(238, "H9"), list(239, "I9"), list(240, "J9")},
        {list(241, "K9"), list(242, "L9"), list(243, "M9")},
        {list(244, "N9"), list(245, "O9"), list(246, "P9")}},
     {66, 66, 66}},
    {"PATCH BAY 17", Side::Dark, 3, {
        {list(247, "A10"), list(248, "B10"), list(249, "C10")},
        {list(250, "D10"), list(251, "E10"), list(252, "F10")},
        {list(253, "G10"), list(254, "H10"), list(255, "I10")}},
     {66, 66, 66}},
    {"PATCH BAY 18", Side::Dark, 3, {
        {list(256, "J10"), list(257, "K10"), list(258, "L10")},
        {list(259, "M10"), list(260, "N10"), list(261, "O10")},
        {list(262, "P10"), list(263, "A11"), list(264, "B11")}},
     {66, 66, 66}},
    {"PATCH BAY 19", Side::Dark, 3, {
        {list(265, "C11"), list(266, "D11"), list(267, "E11")},
        {list(268, "F11"), list(269, "G11"), list(270, "H11")},
        {list(271, "I11"), list(272, "J11"), list(273, "K11")}},
     {66, 66, 66}},
    {"PATCH BAY 20", Side::Dark, 3, {
        {list(274, "L11"), list(275, "M11"), list(276, "N11")},
        {list(277, "O11"), list(278, "P11"), list(279, "A12")},
        {list(280, "B12"), list(281, "C12"), list(282, "D12")}},
     {66, 66, 66}},
    {"PATCH BAY 21", Side::Dark, 3, {
        {list(283, "E12"), list(284, "F12"), list(285, "G12")},
        {list(286, "H12"), list(287, "I12"), list(288, "J12")},
        {list(289, "K12"), list(290, "L12"), list(291, "M12")}},
     {66, 66, 66}},
    {"PATCH BAY 22", Side::Dark, 3, {
        {list(292, "N12"), list(293, "O12"), list(294, "P12")},
        {list(295, "A13"), list(296, "B13"), list(297, "C13")},
        {list(298, "D13"), list(299, "E13"), list(300, "F13")}},
     {66, 66, 66}},
    {"PATCH BAY 23", Side::Dark, 3, {
        {list(301, "G13"), list(302, "H13"), list(303, "I13")},
        {list(304, "J13"), list(305, "K13"), list(306, "L13")},
        {list(307, "M13"), list(308, "N13"), list(309, "O13")}},
     {66, 66, 66}},
    {"PATCH BAY 24", Side::Dark, 3, {
        {list(310, "P13"), list(311, "A14"), list(312, "B14")},
        {list(313, "C14"), list(314, "D14"), list(315, "E14")},
        {list(316, "F14"), list(317, "G14"), list(318, "H14")}},
     {66, 66, 66}},
    {"PATCH BAY 25", Side::Dark, 3, {
        {list(319, "I14"), list(320, "J14"), list(321, "K14")},
        {list(322, "L14"), list(323, "M14"), list(324, "N14")},
        {list(325, "O14"), list(326, "P14"), list(327, "A15")}},
     {66, 66, 66}},
    {"PATCH BAY 26", Side::Dark, 3, {
        {list(328, "B15"), list(329, "C15"), list(330, "D15")},
        {list(331, "E15"), list(332, "F15"), list(333, "G15")},
        {list(334, "H15"), list(335, "I15"), list(336, "J15")}},
     {66, 66, 66}},
    {"PATCH BAY 27", Side::Dark, 3, {
        {list(337, "K15"), list(338, "L15"), list(339, "M15")},
        {list(340, "N15"), list(341, "O15"), list(342, "P15")},
        {list(343, "A16"), list(344, "B16"), list(345, "C16")}},
     {66, 66, 66}},
    {"PATCH BAY 28", Side::Dark, 3, {
        {list(346, "D16"), list(347, "E16"), list(348, "F16")},
        {list(349, "G16"), list(350, "H16"), list(351, "I16")},
        {list(352, "J16"), list(353, "K16"), list(354, "L16")}},
     {66, 66, 66}},
    {"PATCH BAY 29", Side::Dark, 3, {
        {list(355, "CORD M16"), list(356, "CORD N16"), list(357, "CORD O16")},
        {list(358, "CORD P16"), list(99, "CORD FROM"), list(100, "CORD TO")},
        {knob(94, "DELAY REPEATS"), none(), none()}},
     {66, 66, 66}},
    {"BAY 1", Side::Dark, 1, {
        {list(101, "CORD AMOUNT"), none(), none()}},
     {90}},
    {"BAY 2", Side::Dark, 1, {
        {knob(29, "LOW CUT"), none(), none()}},
     {90}},
    {"SOURCES", Side::Dark, 3, {
        {toggle(13, "1 KEYS"), toggle(14, "3 SYNC"), list(3, "1 WAVE")},
        {knob(4, "1 WIDTH"), list(7, "2 WAVE"), knob(8, "2 WIDTH")},
        {list(11, "3 WAVE"), knob(12, "3 WIDTH"), none()}},
     {66, 66, 66}},
    {"MIX", Side::Dark, 1, {
        {list(19, "WAVE"), list(20, "SYNC"), choice(21, "DEPTH", "Always", "By Wheel")}},
     {90}},
    {"SHAPE", Side::Dark, 1, {
        {knob(28, "FILTER KEYS"), none(), none()}},
     {90}},
    {"BANK", Side::Dark, 3, {
        {knob(30, "LOW"), knob(31, "125"), knob(32, "175")},
        {knob(33, "250"), knob(34, "350"), knob(35, "500")},
        {knob(36, "700"), knob(37, "1K"), knob(38, "1.4K")}},
     {66, 66, 66}},
    {"BANK 2", Side::Dark, 2, {
        {knob(39, "2K"), knob(40, "2.8K"), knob(41, "4K")},
        {knob(42, "5.6K"), knob(43, "HIGH"), none()}},
     {80, 80}},
    {"STEPS", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps1},
    {"STEPS 2", Side::Dark, 2, {
        {list(63, "RUN"), list(64, "RATE"), list(65, "LENGTH")},
        {knob(66, "GATE"), none(), none()}},
     {80, 80}},
    {"STEPS 3", Side::Dark, 3, {
        {knob(68, "1 PITCH"), knob(69, "2 PITCH"), knob(70, "3 PITCH")},
        {knob(71, "4 PITCH"), knob(72, "5 PITCH"), knob(73, "6 PITCH")},
        {knob(74, "7 PITCH"), knob(75, "8 PITCH"), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 68, 8},
    {"STEPS 4", Side::Dark, 1, {
        {list(67, "ARP OCTAVES"), none(), none()}},
     {90}},
    {"ROW B", Side::Dark, 3, {
        {knob(76, "1 B"), knob(77, "2 B"), knob(78, "3 B")},
        {knob(79, "4 B"), knob(80, "5 B"), knob(81, "6 B")},
        {knob(82, "7 B"), knob(83, "8 B"), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 76, 8},
    {"PLAY", Side::Dark, 3, {
        {choice(59, "VOICES", "Mono", "Duo", "Quad"), choice(60, "RETRIGGER", "Single", "Multi"), list(92, "DELAY SYNC")},
        {knob(93, "DELAY TIME"), knob(95, "DELAY TONE"), knob(97, "DELAY WIDTH")},
        {knob(58, "RIBBON"), toggle(102, "CLEAR CORDS"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 48, 359, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

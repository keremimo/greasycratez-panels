// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Pinz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(38, 41, 50), rgb(17, 20, 27), rgb(255, 255, 255), rgb(187, 188, 190), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(38, 41, 50), rgb(17, 20, 27), rgb(255, 255, 255), rgb(187, 188, 190), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(52, 21, 28), rgb(27, 11, 14), rgb(15, 6, 8), rgb(210, 204, 205), rgb(186, 175, 178), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
constexpr Steps steps0 {74, 12};

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(19, "FILTER FREQ"), knob(1, "OSC 1 FREQ"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PINZ", Side::Dark, 3, {
        {list(95, "A1"), list(96, "B1"), list(97, "C1")},
        {list(98, "D1"), list(99, "E1"), list(100, "F1")},
        {list(101, "G1"), list(102, "H1"), list(103, "I1")}},
     {66, 66, 66}},
    {"PINZ 2", Side::Dark, 3, {
        {list(104, "J1"), list(105, "K1"), list(106, "L1")},
        {list(107, "M1"), list(108, "N1"), list(109, "O1")},
        {list(110, "P1"), list(111, "A2"), list(112, "B2")}},
     {66, 66, 66}},
    {"PINZ 3", Side::Dark, 3, {
        {list(113, "C2"), list(114, "D2"), list(115, "E2")},
        {list(116, "F2"), list(117, "G2"), list(118, "H2")},
        {list(119, "I2"), list(120, "J2"), list(121, "K2")}},
     {66, 66, 66}},
    {"PINZ 4", Side::Dark, 3, {
        {list(122, "L2"), list(123, "M2"), list(124, "N2")},
        {list(125, "O2"), list(126, "P2"), list(127, "A3")},
        {list(128, "B3"), list(129, "C3"), list(130, "D3")}},
     {66, 66, 66}},
    {"PINZ 5", Side::Dark, 3, {
        {list(131, "E3"), list(132, "F3"), list(133, "G3")},
        {list(134, "H3"), list(135, "I3"), list(136, "J3")},
        {list(137, "K3"), list(138, "L3"), list(139, "M3")}},
     {66, 66, 66}},
    {"PINZ 6", Side::Dark, 3, {
        {list(140, "N3"), list(141, "O3"), list(142, "P3")},
        {list(143, "A4"), list(144, "B4"), list(145, "C4")},
        {list(146, "D4"), list(147, "E4"), list(148, "F4")}},
     {66, 66, 66}},
    {"PINZ 7", Side::Dark, 3, {
        {list(149, "G4"), list(150, "H4"), list(151, "I4")},
        {list(152, "J4"), list(153, "K4"), list(154, "L4")},
        {list(155, "M4"), list(156, "N4"), list(157, "O4")}},
     {66, 66, 66}},
    {"PINZ 8", Side::Dark, 3, {
        {list(158, "P4"), list(159, "A5"), list(160, "B5")},
        {list(161, "C5"), list(162, "D5"), list(163, "E5")},
        {list(164, "F5"), list(165, "G5"), list(166, "H5")}},
     {66, 66, 66}},
    {"PINZ 9", Side::Dark, 3, {
        {list(167, "I5"), list(168, "J5"), list(169, "K5")},
        {list(170, "L5"), list(171, "M5"), list(172, "N5")},
        {list(173, "O5"), list(174, "P5"), list(175, "A6")}},
     {66, 66, 66}},
    {"PINZ 10", Side::Dark, 3, {
        {list(176, "B6"), list(177, "C6"), list(178, "D6")},
        {list(179, "E6"), list(180, "F6"), list(181, "G6")},
        {list(182, "H6"), list(183, "I6"), list(184, "J6")}},
     {66, 66, 66}},
    {"PINZ 11", Side::Dark, 3, {
        {list(185, "K6"), list(186, "L6"), list(187, "M6")},
        {list(188, "N6"), list(189, "O6"), list(190, "P6")},
        {list(191, "A7"), list(192, "B7"), list(193, "C7")}},
     {66, 66, 66}},
    {"PINZ 12", Side::Dark, 3, {
        {list(194, "D7"), list(195, "E7"), list(196, "F7")},
        {list(197, "G7"), list(198, "H7"), list(199, "I7")},
        {list(200, "J7"), list(201, "K7"), list(202, "L7")}},
     {66, 66, 66}},
    {"PINZ 13", Side::Dark, 3, {
        {list(203, "M7"), list(204, "N7"), list(205, "O7")},
        {list(206, "P7"), list(207, "A8"), list(208, "B8")},
        {list(209, "C8"), list(210, "D8"), list(211, "E8")}},
     {66, 66, 66}},
    {"PINZ 14", Side::Dark, 3, {
        {list(212, "F8"), list(213, "G8"), list(214, "H8")},
        {list(215, "I8"), list(216, "J8"), list(217, "K8")},
        {list(218, "L8"), list(219, "M8"), list(220, "N8")}},
     {66, 66, 66}},
    {"PINZ 15", Side::Dark, 3, {
        {list(221, "O8"), list(222, "P8"), list(223, "A9")},
        {list(224, "B9"), list(225, "C9"), list(226, "D9")},
        {list(227, "E9"), list(228, "F9"), list(229, "G9")}},
     {66, 66, 66}},
    {"PINZ 16", Side::Dark, 3, {
        {list(230, "H9"), list(231, "I9"), list(232, "J9")},
        {list(233, "K9"), list(234, "L9"), list(235, "M9")},
        {list(236, "N9"), list(237, "O9"), list(238, "P9")}},
     {66, 66, 66}},
    {"PINZ 17", Side::Dark, 3, {
        {list(239, "A10"), list(240, "B10"), list(241, "C10")},
        {list(242, "D10"), list(243, "E10"), list(244, "F10")},
        {list(245, "G10"), list(246, "H10"), list(247, "I10")}},
     {66, 66, 66}},
    {"PINZ 18", Side::Dark, 3, {
        {list(248, "J10"), list(249, "K10"), list(250, "L10")},
        {list(251, "M10"), list(252, "N10"), list(253, "O10")},
        {list(254, "P10"), list(255, "A11"), list(256, "B11")}},
     {66, 66, 66}},
    {"PINZ 19", Side::Dark, 3, {
        {list(257, "C11"), list(258, "D11"), list(259, "E11")},
        {list(260, "F11"), list(261, "G11"), list(262, "H11")},
        {list(263, "I11"), list(264, "J11"), list(265, "K11")}},
     {66, 66, 66}},
    {"PINZ 20", Side::Dark, 3, {
        {list(266, "L11"), list(267, "M11"), list(268, "N11")},
        {list(269, "O11"), list(270, "P11"), list(271, "A12")},
        {list(272, "B12"), list(273, "C12"), list(274, "D12")}},
     {66, 66, 66}},
    {"PINZ 21", Side::Dark, 3, {
        {list(275, "E12"), list(276, "F12"), list(277, "G12")},
        {list(278, "H12"), list(279, "I12"), list(280, "J12")},
        {list(281, "K12"), list(282, "L12"), list(283, "M12")}},
     {66, 66, 66}},
    {"PINZ 22", Side::Dark, 3, {
        {list(284, "N12"), list(285, "O12"), list(286, "P12")},
        {list(287, "A13"), list(288, "B13"), list(289, "C13")},
        {list(290, "D13"), list(291, "E13"), list(292, "F13")}},
     {66, 66, 66}},
    {"PINZ 23", Side::Dark, 3, {
        {list(293, "G13"), list(294, "H13"), list(295, "I13")},
        {list(296, "J13"), list(297, "K13"), list(298, "L13")},
        {list(299, "M13"), list(300, "N13"), list(301, "O13")}},
     {66, 66, 66}},
    {"PINZ 24", Side::Dark, 3, {
        {list(302, "P13"), list(303, "A14"), list(304, "B14")},
        {list(305, "C14"), list(306, "D14"), list(307, "E14")},
        {list(308, "F14"), list(309, "G14"), list(310, "H14")}},
     {66, 66, 66}},
    {"PINZ 25", Side::Dark, 3, {
        {list(311, "I14"), list(312, "J14"), list(313, "K14")},
        {list(314, "L14"), list(315, "M14"), list(316, "N14")},
        {list(317, "O14"), list(318, "P14"), list(319, "A15")}},
     {66, 66, 66}},
    {"PINZ 26", Side::Dark, 3, {
        {list(320, "B15"), list(321, "C15"), list(322, "D15")},
        {list(323, "E15"), list(324, "F15"), list(325, "G15")},
        {list(326, "H15"), list(327, "I15"), list(328, "J15")}},
     {66, 66, 66}},
    {"PINZ 27", Side::Dark, 3, {
        {list(329, "K15"), list(330, "L15"), list(331, "M15")},
        {list(332, "N15"), list(333, "O15"), list(334, "P15")},
        {list(335, "A16"), list(336, "B16"), list(337, "C16")}},
     {66, 66, 66}},
    {"PINZ 28", Side::Dark, 3, {
        {list(338, "D16"), list(339, "E16"), list(340, "F16")},
        {list(341, "G16"), list(342, "H16"), list(343, "I16")},
        {list(344, "J16"), list(345, "K16"), list(346, "L16")}},
     {66, 66, 66}},
    {"PINZ 29", Side::Dark, 3, {
        {list(347, "PIN M16"), list(348, "PIN N16"), list(349, "PIN O16")},
        {list(350, "PIN P16"), list(90, "PIN ROW"), list(91, "PIN COLUMN")},
        {choice(93, "TAP PIN", "White", "Red", "Green"), knob(6, "OSC 2 FREQ"), knob(11, "OSC 3 FREQ")}},
     {66, 66, 66}},
    {"PINZ 30", Side::Dark, 3, {
        {knob(17, "NOISE LEVEL"), knob(20, "RESPONSE"), knob(23, "ATTACK")},
        {knob(25, "DECAY"), knob(18, "RING LEVEL"), knob(31, "SPRING MIX")},
        {choice(49, "KEYS", "Normal", "Matrix"), none(), none()}},
     {66, 66, 66}},
    {"MTX 1", Side::Dark, 1, {
        {list(92, "PUT PIN"), none(), none()}},
     {90}},
    {"MTX 3", Side::Dark, 1, {
        {knob(26, "OFF TIME"), none(), none()}},
     {90}},
    {"MTX 4", Side::Dark, 1, {
        {knob(41, "STICK X"), knob(42, "STICK Y"), none()}},
     {90}},
    {"SOURCES", Side::Dark, 2, {
        {knob(3, "1 SHAPE"), knob(4, "1 SINE"), knob(5, "1 RAMP")},
        {knob(8, "2 SHAPE"), knob(9, "2 SQUARE"), knob(10, "2 TRI")}},
     {80, 80}},
    {"SOURCES 2", Side::Dark, 2, {
        {knob(12, "OSC 3 SHAPE"), knob(13, "OSC 3 SQUARE"), knob(14, "OSC 3 TRI")},
        {knob(16, "NOISE COLOUR"), knob(52, "DRIFT"), none()}},
     {80, 80}},
    {"KEYBOARD", Side::Dark, 3, {
        {toggle(15, "OSC 3 KEYS"), knob(2, "OSC 1 FINE"), knob(7, "OSC 2 FINE")},
        {list(45, "INPUT 1 FROM"), knob(46, "INPUT 1 LEVEL"), list(47, "INPUT 2 FROM")},
        {knob(48, "INPUT 2 LEVEL"), knob(50, "GLIDE"), list(51, "BEND RANGE")}},
     {66, 66, 66}},
    {"SHAPE", Side::Dark, 3, {
        {knob(21, "FILTER LEVEL"), knob(22, "FILTER KEYS"), knob(24, "ON TIME")},
        {knob(27, "TRAPEZOID LVL"), knob(28, "SIGNAL LEVEL"), choice(30, "RETRIGGER", "Single", "Multi")},
        {knob(32, "SPRING LEVEL"), knob(33, "SPRING DECAY"), choice(53, "METER READS", "Signal", "Control")}},
     {66, 66, 66}},
    {"OUT", Side::Dark, 3, {
        {knob(34, "OUT 1 LEVEL"), knob(35, "OUT 1 TONE"), knob(36, "OUT 1 PAN")},
        {knob(37, "OUT 2 LEVEL"), knob(38, "OUT 2 TONE"), knob(39, "OUT 2 PAN")},
        {knob(40, "PATCH LEVEL"), knob(43, "X RANGE"), knob(44, "Y RANGE")}},
     {66, 66, 66}},
    {"SEQUENCE", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps0},
    {"SEQUENCE 2", Side::Dark, 2, {
        {list(54, "MODE"), list(55, "RATE"), list(56, "LENGTH")},
        {knob(57, "GATE"), none(), none()}},
     {80, 80}},
    {"SEQUENCE 3", Side::Dark, 2, {
        {knob(58, "1 PITCH"), knob(59, "2 PITCH"), knob(60, "3 PITCH")},
        {knob(61, "4 PITCH"), knob(62, "5 PITCH"), knob(63, "6 PITCH")}},
     {66, 66}, -1, nullptr, 44, nullptr, false, 58, 6},
    {"SEQUENCE 4", Side::Dark, 2, {
        {knob(64, "7 PITCH"), knob(65, "8 PITCH"), knob(66, "9 PITCH")},
        {knob(67, "10 PITCH"), knob(68, "11 PITCH"), knob(69, "12 PITCH")}},
     {66, 66}, -1, nullptr, 44, nullptr, false, 64, 6},
    {"STEPS 13", Side::Dark, 3, {
        {toggle(86, "13 ON"), toggle(87, "14 ON"), toggle(88, "15 ON")},
        {toggle(89, "16 ON"), knob(70, "13 PITCH"), knob(71, "14 PITCH")},
        {knob(72, "15 PITCH"), knob(73, "16 PITCH"), none()}},
     {46, 66, 66}},
    {"PLAY", Side::Dark, 1, {
        {toggle(29, "ATTACK BUTTON"), toggle(94, "CLEAR PINS"), none()}},
     {90}}};
constexpr Spec panel {&theme, pages, 45, 351, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

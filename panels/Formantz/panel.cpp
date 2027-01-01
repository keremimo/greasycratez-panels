// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Formantz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(159, 193, 84), rgb(119, 147, 55), rgb(16, 16, 18), rgb(25, 27, 22), rgb(63, 78, 35), rgb(255, 255, 255)},
    {rgb(159, 193, 84), rgb(119, 147, 55), rgb(16, 16, 18), rgb(25, 27, 22), rgb(63, 78, 35), rgb(255, 255, 255)},
    {rgb(97, 76, 40), rgb(49, 38, 21), rgb(27, 21, 12), rgb(220, 216, 208), rgb(201, 194, 182), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
constexpr Files files {312, 301, 8, 320, 309, 310, 311, -1, -1};

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(120, "PT CUTOFF"), knob(121, "PT RESO"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"FILES", Side::Files, 1, {
        {knob(299, "SYX FILE"), toggle(321, "LOAD"), none()}},
     {62}, -1, nullptr, 138, nullptr, false, -1, 0, &files},
    {"PLAY", Side::Dark, 3, {
        {knob(3, "ATTACK"), knob(4, "RELEASE"), knob(5, "FORMANT")},
        {knob(6, "FM"), list(1, "EDIT PART"), toggle(113, "FILTER SW")},
        {toggle(112, "INS SWITCH"), list(2, "EDIT OP"), knob(149, "ALGORITHM")}},
     {66, 66, 66}},
    {"PLAY 2", Side::Dark, 3, {
        {toggle(104, "PART ON"), knob(105, "PART VOL"), knob(106, "PART PAN")},
        {knob(109, "REV SEND"), knob(110, "VAR SEND"), knob(111, "DRY LEVEL")},
        {knob(7, "POLYPHONY"), knob(8, "MASTER SHIFT"), knob(9, "MASTER TUNE")}},
     {66, 66, 66}},
    {"PART", Side::Dark, 3, {
        {knob(107, "PART SHIFT"), knob(108, "PART DETUNE"), choice(132, "MONO/POLY", "Mono", "Poly")},
        {list(133, "MONO PRIO"), toggle(134, "PORTA SW"), list(135, "PORTA MODE")},
        {knob(136, "PORTA TIME"), toggle(139, "SUSTAIN RX"), knob(137, "BEND UP")}},
     {66, 66, 66}},
    {"PART 2", Side::Dark, 3, {
        {knob(138, "BEND DOWN"), knob(144, "VEL DEPTH"), knob(145, "VEL OFFSET")},
        {knob(140, "NOTE LOW"), knob(141, "NOTE HIGH"), knob(142, "VEL LOW")},
        {knob(143, "VEL HIGH"), none(), none()}},
     {66, 66, 66}},
    {"TONE", Side::Dark, 3, {
        {knob(114, "PT FORMANT"), knob(115, "PT FM"), knob(116, "V/U BALANCE")},
        {knob(117, "EG ATTACK"), knob(118, "EG DECAY"), knob(119, "EG RELEASE")},
        {knob(146, "EXPR LOW"), knob(122, "PT FEG DEP"), knob(147, "PAN SCALE")}},
     {66, 66, 66}},
    {"TONE 2", Side::Dark, 2, {
        {knob(123, "PT LFO1 RT"), knob(124, "PT LFO1 PM"), knob(125, "PT LFO1 DL")},
        {knob(148, "PAN LFO"), none(), none()}},
     {80, 80}},
    {"MOD", Side::Dark, 2, {
        {knob(126, "LFO2 RT"), knob(127, "LFO2 DP"), knob(128, "PEG INIT")},
        {knob(129, "PEG ATK"), knob(130, "PEG RELL"), knob(131, "PEG RELT")}},
     {80, 80}},
    {"FSEQ", Side::Dark, 3, {
        {list(10, "FSEQ PART"), list(11, "FSEQ"), choice(12, "FSEQ MODE", "Scratch", "Fseq")},
        {list(13, "FSEQ SYNC"), knob(14, "FSEQ SPEED"), knob(15, "FSEQ START")},
        {knob(16, "FSEQ LOOPST"), knob(17, "FSEQ LOOPEND"), choice(18, "FSEQ LOOP", "One Way", "Round")}},
     {66, 66, 66}},
    {"FSEQ 2", Side::Dark, 2, {
        {choice(19, "PITCH", "Fseq", "Fixed"), choice(20, "TRIG", "All", "First"), knob(21, "DELAY")},
        {list(22, "SPDVEL"), list(23, "LVLVEL"), knob(24, "SCRATCH")}},
     {80, 80}},
    {"SYX", Side::Dark, 1, {
        {knob(300, "SYX PATCH"), none(), none()}},
     {90}},
    {"COMMON", Side::Dark, 1, {
        {list(150, "FEEDBACK"), knob(151, "NOTE SHIFT"), none()}},
     {90}},
    {"LFO", Side::Dark, 3, {
        {list(152, "LFO1 WAVE"), knob(153, "LFO1 SPEED"), knob(154, "LFO1 DELAY")},
        {toggle(155, "LFO1 SYNC"), knob(156, "LFO1 PITCH"), knob(157, "LFO1 AMP")},
        {knob(158, "LFO1 FREQ"), list(159, "LFO2 WAVE"), knob(160, "LFO2 SPEED")}},
     {66, 66, 66}},
    {"LFO 2", Side::Dark, 2, {
        {list(161, "LFO2 PHASE"), toggle(162, "LFO2 SYNC"), knob(181, "FLT LFO1")},
        {knob(182, "FLT LFO2"), none(), none()}},
     {80, 80}},
    {"PITCH EG", Side::Dark, 2, {
        {knob(163, "L0"), knob(164, "L1"), knob(165, "L2")},
        {knob(166, "L3"), knob(167, "L4"), knob(168, "T1")}},
     {80, 80}},
    {"PITCH EG 2", Side::Dark, 2, {
        {knob(169, "T2"), knob(170, "T3"), knob(171, "T4")},
        {list(172, "VEL"), list(173, "TSCALE"), list(174, "RANGE")}},
     {80, 80}},
    {"FMT CTL", Side::Dark, 2, {
        {list(196, "FMT1 DEST"), list(197, "FMT1 OP"), knob(198, "FMT1 DEPTH")},
        {list(199, "FMT2 DEST"), list(200, "FMT2 OP"), knob(201, "FMT2 DEPTH")}},
     {80, 80}},
    {"FMT CTL 2", Side::Dark, 2, {
        {list(202, "FMT3 DEST"), list(203, "FMT3 OP"), knob(204, "FMT3 DEPTH")},
        {list(205, "FMT4 DEST"), list(206, "FMT4 OP"), knob(207, "FMT4 DEPTH")}},
     {80, 80}},
    {"FM CTL", Side::Dark, 2, {
        {list(211, "FM1 DEST"), list(212, "FM1 OP"), knob(213, "FM1 DEPTH")},
        {list(214, "FM2 DEST"), list(215, "FM2 OP"), knob(216, "FM2 DEPTH")}},
     {80, 80}},
    {"FM CTL 2", Side::Dark, 2, {
        {list(217, "FM3 DEST"), list(218, "FM3 OP"), knob(219, "FM3 DEPTH")},
        {list(220, "FM4 DEST"), list(221, "FM4 OP"), knob(222, "FM4 DEPTH")}},
     {80, 80}},
    {"CTL 5", Side::Dark, 2, {
        {list(208, "FMT5 DEST"), list(209, "FMT5 OP"), knob(210, "FMT5 DEPTH")},
        {list(223, "FM5 DEST"), list(224, "FM5 OP"), knob(225, "FM5 DEPTH")}},
     {80, 80}},
    {"OP OSC", Side::Dark, 3, {
        {knob(227, "LEVEL"), list(229, "FORM"), choice(230, "MODE", "Ratio", "Fixed")},
        {knob(231, "COARSE"), knob(232, "FINE"), knob(233, "DETUNE")},
        {knob(234, "TRANSP"), list(236, "SKIRT"), knob(237, "BW/RESO")}},
     {66, 66, 66}},
    {"OP OSC 2", Side::Dark, 2, {
        {knob(238, "FRQSCALE"), toggle(235, "KEYSYNC"), toggle(226, "FSEQ")},
        {list(239, "FS TRACK"), list(228, "ATTEN"), none()}},
     {80, 80}},
    {"OP EG", Side::Dark, 3, {
        {knob(240, "EG T1"), knob(241, "EG T2"), knob(242, "EG T3")},
        {knob(243, "EG T4"), knob(244, "EG L1"), knob(245, "EG L2")},
        {knob(246, "EG L3"), knob(247, "EG L4"), knob(248, "EG HOLD")}},
     {66, 66, 66}},
    {"OP EG 2", Side::Dark, 2, {
        {list(249, "EG TSCL"), knob(250, "FEG INIT"), knob(251, "FEG ATK")},
        {knob(252, "FEG ATM"), knob(253, "FEG DTM"), none()}},
     {80, 80}},
    {"OP SCALE", Side::Dark, 3, {
        {knob(254, "LS BREAK"), knob(255, "LS LDEP"), knob(256, "LS RDEP")},
        {list(257, "LS LCRV"), list(258, "LS RCRV"), list(259, "AMPVEL")},
        {list(260, "AMPMOD"), list(261, "EG BIAS"), list(262, "PITCHMOD")}},
     {66, 66, 66}},
    {"OP SCALE 2", Side::Dark, 2, {
        {list(263, "FREQMOD"), list(264, "FREQVEL"), list(265, "FREQBIAS")},
        {list(266, "BW BIAS"), none(), none()}},
     {80, 80}},
    {"U OSC", Side::Dark, 2, {
        {knob(268, "LEVEL"), list(269, "MODE"), toggle(267, "FSEQ")},
        {list(270, "COARSE"), knob(271, "FINE"), knob(272, "TRANSP")}},
     {80, 80}},
    {"U OSC 2", Side::Dark, 2, {
        {knob(276, "FRQSCALE"), knob(273, "BANDWID"), list(274, "RESO")},
        {list(275, "SKIRT"), list(277, "LEVEL KS"), none()}},
     {80, 80}},
    {"U EG", Side::Dark, 3, {
        {knob(278, "EG T1"), knob(279, "EG T2"), knob(280, "EG T3")},
        {knob(281, "EG T4"), knob(282, "EG L1"), knob(283, "EG L2")},
        {knob(284, "EG L3"), knob(285, "EG L4"), knob(286, "EG HOLD")}},
     {66, 66, 66}},
    {"U EG 2", Side::Dark, 2, {
        {list(287, "EG TSCL"), knob(288, "FEG INIT"), knob(289, "FEG ATK")},
        {knob(290, "FEG ATM"), knob(291, "FEG DTM"), none()}},
     {80, 80}},
    {"U SENS", Side::Dark, 3, {
        {list(292, "AMPVEL"), list(293, "AMPMOD"), list(294, "EG BIAS")},
        {list(295, "FREQMOD"), list(296, "FREQVEL"), list(297, "FREQBIAS")},
        {list(298, "BW BIAS"), none(), none()}},
     {66, 66, 66}},
    {"FILTER", Side::Dark, 3, {
        {list(175, "TYPE"), knob(176, "CUTOFF"), knob(177, "RESO")},
        {knob(179, "EG DEP"), list(180, "EG VEL"), list(178, "RESOVEL")},
        {knob(185, "GAIN"), knob(183, "KEYSCL"), knob(184, "KS PNT")}},
     {66, 66, 66}},
    {"FLT EG", Side::Dark, 2, {
        {knob(186, "L1"), knob(187, "L2"), knob(188, "L3")},
        {knob(189, "L4"), knob(190, "T1"), knob(191, "T2")}},
     {80, 80}},
    {"FLT EG 2", Side::Dark, 2, {
        {knob(192, "T3"), knob(193, "T4"), list(194, "ATKVEL")},
        {list(195, "TSCALE"), none(), none()}},
     {80, 80}},
    {"REVERB", Side::Dark, 1, {
        {list(25, "TYPE"), knob(35, "RETURN"), knob(34, "PAN")}},
     {90}},
    {"REVERB 2", Side::Dark, 3, {
        {knob(26, "1"), knob(27, "2"), knob(28, "3")},
        {knob(29, "4"), knob(30, "5"), knob(31, "6")},
        {knob(32, "7"), knob(33, "8"), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 26, 8},
    {"VARI", Side::Dark, 2, {
        {list(36, "TYPE"), knob(46, "RETURN"), knob(45, "PAN")},
        {knob(47, "> REV"), none(), none()}},
     {80, 80}},
    {"VARI 2", Side::Dark, 3, {
        {knob(37, "1"), knob(38, "2"), knob(39, "3")},
        {knob(40, "4"), knob(41, "5"), knob(42, "6")},
        {knob(43, "7"), knob(44, "8"), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 37, 8},
    {"INSERT", Side::Dark, 2, {
        {list(48, "TYPE"), knob(58, "LEVEL"), knob(57, "PAN")},
        {knob(59, "> REV"), none(), none()}},
     {80, 80}},
    {"INSERT 2", Side::Dark, 3, {
        {knob(49, "1"), knob(50, "2"), knob(51, "3")},
        {knob(52, "4"), knob(53, "5"), knob(54, "6")},
        {knob(55, "7"), knob(56, "8"), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 49, 8},
    {"INSERT 3", Side::Dark, 1, {
        {knob(60, "INS > VAR"), none(), none()}},
     {90}},
    {"EQ", Side::Dark, 2, {
        {knob(61, "LO GAIN"), knob(62, "LO FREQ"), knob(63, "LO Q")},
        {choice(64, "LO SHAPE", "Shelving", "Peaking"), knob(65, "MID GAIN"), knob(66, "MID FREQ")}},
     {80, 80}},
    {"EQ 2", Side::Dark, 2, {
        {knob(67, "MID Q"), knob(68, "HI GAIN"), knob(69, "HI FREQ")},
        {knob(70, "HI Q"), choice(71, "HI SHAPE", "Shelving", "Peaking"), none()}},
     {80, 80}},
    {"CTRL A", Side::Dark, 3, {
        {list(72, "CS1 SOURCE"), list(73, "CS1 DEST"), knob(74, "CS1 DEPTH")},
        {list(75, "CS1 PART"), list(76, "CS2 SOURCE"), list(77, "CS2 DEST")},
        {knob(78, "CS2 DEPTH"), list(79, "CS2 PART"), list(80, "CS3 SOURCE")}},
     {66, 66, 66}},
    {"CTRL A 2", Side::Dark, 3, {
        {list(81, "CS3 DEST"), knob(82, "CS3 DEPTH"), list(83, "CS3 PART")},
        {list(84, "CS4 SOURCE"), list(85, "CS4 DEST"), knob(86, "CS4 DEPTH")},
        {list(87, "CS4 PART"), none(), none()}},
     {66, 66, 66}},
    {"CTRL B", Side::Dark, 3, {
        {list(88, "CS5 SOURCE"), list(89, "CS5 DEST"), knob(90, "CS5 DEPTH")},
        {list(91, "CS5 PART"), list(92, "CS6 SOURCE"), list(93, "CS6 DEST")},
        {knob(94, "CS6 DEPTH"), list(95, "CS6 PART"), list(96, "CS7 SOURCE")}},
     {66, 66, 66}},
    {"CTRL B 2", Side::Dark, 3, {
        {list(97, "CS7 DEST"), knob(98, "CS7 DEPTH"), list(99, "CS7 PART")},
        {list(100, "CS8 SOURCE"), list(101, "CS8 DEST"), knob(102, "CS8 DEPTH")},
        {list(103, "CS8 PART"), none(), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 49, 322, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

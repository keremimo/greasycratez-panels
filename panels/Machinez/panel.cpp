// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Machinez, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(48, 44, 42), rgb(25, 22, 20), rgb(255, 255, 255), rgb(189, 188, 188), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(48, 44, 42), rgb(25, 22, 20), rgb(255, 255, 255), rgb(189, 188, 188), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(56, 22, 26), rgb(28, 11, 13), rgb(15, 6, 7), rgb(211, 204, 205), rgb(187, 176, 177), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
constexpr Steps steps0 {294, 16};

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(3, "CUTOFF"), knob(39, "REVERB"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"MACHINE", Side::Dark, 3, {
        {toggle(286, "KIT PREV"), toggle(287, "KIT NEXT"), toggle(288, "DRUM PREV")},
        {toggle(289, "DRUM NEXT"), toggle(290, "PATTERN PREV"), toggle(291, "PATTERN NEXT")},
        {toggle(292, "RUN KEY"), toggle(293, "STEPS KEY"), none()}},
     {46, 46, 46}},
    {"MACHINE 2", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps0},
    {"MACHINE 3", Side::Dark, 3, {
        {knob(66, "TUNE"), knob(67, "DECAY"), knob(68, "TONE")},
        {knob(69, "SNAP"), list(65, "MACHINE"), knob(70, "FILTER")},
        {knob(71, "RESO"), knob(73, "DIRT"), knob(74, "ECHO")}},
     {66, 66, 66}},
    {"MACHINE 4", Side::Dark, 2, {
        {knob(75, "DRUM REVERB"), knob(76, "DRUM PAN"), knob(77, "DRUM LEVEL")},
        {list(1, "KIT"), knob(4, "RESONANCE"), none()}},
     {80, 80}},
    {"GROOVE", Side::Dark, 2, {
        {list(54, "PATTERN"), list(53, "GROOVE RUN"), list(55, "STEPS")},
        {knob(56, "SHUFFLE"), knob(57, "ACCENT"), knob(58, "VELOCITY")}},
     {80, 80}},
    {"GROOVE 2", Side::Dark, 2, {
        {toggle(59, "HAT CHOKE"), list(60, "PADS SELECT"), choice(61, "STEP KEYS", "Play", "Steps")},
        {choice(63, "UPPER KEYS", "Kit", "Tuned"), list(62, "FACE"), none()}},
     {80, 80}},
    {"SOUNDS 2", Side::Dark, 3, {
        {list(78, "KICK MACHINE"), list(91, "RIM MACHINE"), list(104, "SNARE MACHINE")},
        {list(117, "CLAP MACHINE"), list(130, "SNARE 2 MACHINE"), list(143, "TOM LOW MACHINE")},
        {list(156, "CLOSED HAT MACHINE"), list(169, "TOM MID MACHINE"), list(182, "SHAKER MACHINE")}},
     {66, 66, 66}},
    {"SOUNDS 3", Side::Dark, 3, {
        {list(195, "TOM HIGH MACHINE"), list(208, "OPEN HAT MACHINE"), list(221, "COWBELL MACHINE")},
        {list(234, "CONGA MACHINE"), list(247, "CRASH MACHINE"), list(260, "PERC MACHINE")},
        {list(273, "RIDE MACHINE"), none(), none()}},
     {66, 66, 66}},
    {"TUNE", Side::Dark, 3, {
        {knob(79, "KICK TUNE"), knob(92, "RIM TUNE"), knob(105, "SNARE TUNE")},
        {knob(118, "CLAP TUNE"), knob(131, "SNARE 2 TUNE"), knob(144, "TOM LOW TUNE")},
        {knob(157, "CLOSED HAT TUNE"), knob(170, "TOM MID TUNE"), knob(183, "SHAKER TUNE")}},
     {66, 66, 66}},
    {"TUNE 2", Side::Dark, 3, {
        {knob(196, "TOM HIGH TUNE"), knob(209, "OPEN HAT TUNE"), knob(222, "COWBELL TUNE")},
        {knob(235, "CONGA TUNE"), knob(248, "CRASH TUNE"), knob(261, "PERC TUNE")},
        {knob(274, "RIDE TUNE"), none(), none()}},
     {66, 66, 66}},
    {"DECAY", Side::Dark, 3, {
        {knob(80, "KICK DECAY"), knob(93, "RIM DECAY"), knob(106, "SNARE DECAY")},
        {knob(119, "CLAP DECAY"), knob(132, "SNARE 2 DECAY"), knob(145, "TOM LOW DECAY")},
        {knob(158, "CLOSED HAT DECAY"), knob(171, "TOM MID DECAY"), knob(184, "SHAKER DECAY")}},
     {66, 66, 66}},
    {"DECAY 2", Side::Dark, 3, {
        {knob(197, "TOM HIGH DECAY"), knob(210, "OPEN HAT DECAY"), knob(223, "COWBELL DECAY")},
        {knob(236, "CONGA DECAY"), knob(249, "CRASH DECAY"), knob(262, "PERC DECAY")},
        {knob(275, "RIDE DECAY"), none(), none()}},
     {66, 66, 66}},
    {"TONE", Side::Dark, 3, {
        {knob(81, "KICK TONE"), knob(94, "RIM TONE"), knob(107, "SNARE TONE")},
        {knob(120, "CLAP TONE"), knob(133, "SNARE 2 TONE"), knob(146, "TOM LOW TONE")},
        {knob(159, "CLOSED HAT TONE"), knob(172, "TOM MID TONE"), knob(185, "SHAKER TONE")}},
     {66, 66, 66}},
    {"TONE 2", Side::Dark, 3, {
        {knob(198, "TOM HIGH TONE"), knob(211, "OPEN HAT TONE"), knob(224, "COWBELL TONE")},
        {knob(237, "CONGA TONE"), knob(250, "CRASH TONE"), knob(263, "PERC TONE")},
        {knob(276, "RIDE TONE"), none(), none()}},
     {66, 66, 66}},
    {"SNAP", Side::Dark, 3, {
        {knob(82, "KICK SNAP"), knob(95, "RIM SNAP"), knob(108, "SNARE SNAP")},
        {knob(121, "CLAP SNAP"), knob(134, "SNARE 2 SNAP"), knob(147, "TOM LOW SNAP")},
        {knob(160, "CLOSED HAT SNAP"), knob(173, "TOM MID SNAP"), knob(186, "SHAKER SNAP")}},
     {66, 66, 66}},
    {"SNAP 2", Side::Dark, 3, {
        {knob(199, "TOM HIGH SNAP"), knob(212, "OPEN HAT SNAP"), knob(225, "COWBELL SNAP")},
        {knob(238, "CONGA SNAP"), knob(251, "CRASH SNAP"), knob(264, "PERC SNAP")},
        {knob(277, "RIDE SNAP"), none(), none()}},
     {66, 66, 66}},
    {"LEVEL", Side::Dark, 3, {
        {knob(90, "KICK LEVEL"), knob(103, "RIM LEVEL"), knob(116, "SNARE LEVEL")},
        {knob(129, "CLAP LEVEL"), knob(142, "SNARE 2 LEVEL"), knob(155, "TOM LOW LEVEL")},
        {knob(168, "CLOSED HAT LEVEL"), knob(181, "TOM MID LEVEL"), knob(194, "SHAKER LEVEL")}},
     {66, 66, 66}},
    {"LEVEL 2", Side::Dark, 3, {
        {knob(207, "TOM HIGH LEVEL"), knob(220, "OPEN HAT LEVEL"), knob(233, "COWBELL LEVEL")},
        {knob(246, "CONGA LEVEL"), knob(259, "CRASH LEVEL"), knob(272, "PERC LEVEL")},
        {knob(285, "RIDE LEVEL"), none(), none()}},
     {66, 66, 66}},
    {"PAN", Side::Dark, 3, {
        {knob(89, "KICK PAN"), knob(102, "RIM PAN"), knob(115, "SNARE PAN")},
        {knob(128, "CLAP PAN"), knob(141, "SNARE 2 PAN"), knob(154, "TOM LOW PAN")},
        {knob(167, "CLOSED HAT PAN"), knob(180, "TOM MID PAN"), knob(193, "SHAKER PAN")}},
     {66, 66, 66}},
    {"PAN 2", Side::Dark, 3, {
        {knob(206, "TOM HIGH PAN"), knob(219, "OPEN HAT PAN"), knob(232, "COWBELL PAN")},
        {knob(245, "CONGA PAN"), knob(258, "CRASH PAN"), knob(271, "PERC PAN")},
        {knob(284, "RIDE PAN"), none(), none()}},
     {66, 66, 66}},
    {"ECHO", Side::Dark, 3, {
        {knob(87, "KICK ECHO"), knob(100, "RIM ECHO"), knob(113, "SNARE ECHO")},
        {knob(126, "CLAP ECHO"), knob(139, "SNARE 2 ECHO"), knob(152, "TOM LOW ECHO")},
        {knob(165, "CLOSED HAT ECHO"), knob(178, "TOM MID ECHO"), knob(191, "SHAKER ECHO")}},
     {66, 66, 66}},
    {"ECHO 2", Side::Dark, 3, {
        {knob(204, "TOM HIGH ECHO"), knob(217, "OPEN HAT ECHO"), knob(230, "COWBELL ECHO")},
        {knob(243, "CONGA ECHO"), knob(256, "CRASH ECHO"), knob(269, "PERC ECHO")},
        {knob(282, "RIDE ECHO"), none(), none()}},
     {66, 66, 66}},
    {"REVERB", Side::Dark, 3, {
        {knob(88, "KICK REVERB"), knob(101, "RIM REVERB"), knob(114, "SNARE REVERB")},
        {knob(127, "CLAP REVERB"), knob(140, "SNARE 2 REV"), knob(153, "TOM LOW REV")},
        {knob(166, "CLOSED HAT REV"), knob(179, "TOM MID REV"), knob(192, "SHAKER REVERB")}},
     {66, 66, 66}},
    {"REVERB 2", Side::Dark, 3, {
        {knob(205, "TOM HIGH REV"), knob(218, "OPEN HAT REV"), knob(231, "COWBELL REV")},
        {knob(244, "CONGA REVERB"), knob(257, "CRASH REVERB"), knob(270, "PERC REVERB")},
        {knob(283, "RIDE REVERB"), none(), none()}},
     {66, 66, 66}},
    {"DIRT", Side::Dark, 3, {
        {knob(86, "KICK DIRT"), knob(99, "RIM DIRT"), knob(112, "SNARE DIRT")},
        {knob(125, "CLAP DIRT"), knob(138, "SNARE 2 DIRT"), knob(151, "TOM LOW DIRT")},
        {knob(164, "CLOSED HAT DIRT"), knob(177, "TOM MID DIRT"), knob(190, "SHAKER DIRT")}},
     {66, 66, 66}},
    {"DIRT 2", Side::Dark, 3, {
        {knob(203, "TOM HIGH DIRT"), knob(216, "OPEN HAT DIRT"), knob(229, "COWBELL DIRT")},
        {knob(242, "CONGA DIRT"), knob(255, "CRASH DIRT"), knob(268, "PERC DIRT")},
        {knob(281, "RIDE DIRT"), none(), none()}},
     {66, 66, 66}},
    {"FILTER", Side::Dark, 3, {
        {list(2, "FILTER MODEL"), knob(5, "FILTER DRIVE"), list(9, "FLT TRIGGER")},
        {knob(6, "FILTER ENV"), knob(7, "FILTER ATTACK"), knob(8, "FILTER DECAY")},
        {list(10, "LFO SHAPE"), list(11, "LFO RATE"), knob(12, "LFO DEPTH")}},
     {66, 66, 66}},
    {"FILTER 2", Side::Dark, 2, {
        {knob(13, "LFO SPREAD"), list(14, "FILTER ROUTE"), knob(15, "FILTER MIX")},
        {knob(17, "BASS HOLD"), knob(16, "LOW CUT"), none()}},
     {80, 80}},
    {"CUT", Side::Dark, 3, {
        {knob(83, "KICK FILTER"), knob(96, "RIM FILTER"), knob(109, "SNARE FILTER")},
        {knob(122, "CLAP FILTER"), knob(135, "SNARE 2 FLT"), knob(148, "TOM LOW FLT")},
        {knob(161, "CLOSED HAT FLT"), knob(174, "TOM MID FLT"), knob(187, "SHAKER FILTER")}},
     {66, 66, 66}},
    {"CUT 2", Side::Dark, 3, {
        {knob(200, "TOM HIGH FLT"), knob(213, "OPEN HAT FLT"), knob(226, "COWBELL FLT")},
        {knob(239, "CONGA FILTER"), knob(252, "CRASH FILTER"), knob(265, "PERC FILTER")},
        {knob(278, "RIDE FILTER"), none(), none()}},
     {66, 66, 66}},
    {"RESO", Side::Dark, 3, {
        {knob(84, "KICK RESO"), knob(97, "RIM RESO"), knob(110, "SNARE RESO")},
        {knob(123, "CLAP RESO"), knob(136, "SNARE 2 RESO"), knob(149, "TOM LOW RESO")},
        {knob(162, "CLOSED HAT RESO"), knob(175, "TOM MID RESO"), knob(188, "SHAKER RESO")}},
     {66, 66, 66}},
    {"RESO 2", Side::Dark, 3, {
        {knob(201, "TOM HIGH RESO"), knob(214, "OPEN HAT RESO"), knob(227, "COWBELL RESO")},
        {knob(240, "CONGA RESO"), knob(253, "CRASH RESO"), knob(266, "PERC RESO")},
        {knob(279, "RIDE RESO"), none(), none()}},
     {66, 66, 66}},
    {"ENV", Side::Dark, 3, {
        {knob(85, "KICK ENV"), knob(98, "RIM ENV"), knob(111, "SNARE ENV")},
        {knob(124, "CLAP ENV"), knob(137, "SNARE 2 ENV"), knob(150, "TOM LOW ENV")},
        {knob(163, "CLOSED HAT ENV"), knob(176, "TOM MID ENV"), knob(189, "SHAKER ENV")}},
     {66, 66, 66}},
    {"ENV 2", Side::Dark, 3, {
        {knob(202, "TOM HIGH ENV"), knob(215, "OPEN HAT ENV"), knob(228, "COWBELL ENV")},
        {knob(241, "CONGA ENV"), knob(254, "CRASH ENV"), knob(267, "PERC ENV")},
        {knob(280, "RIDE ENV"), none(), none()}},
     {66, 66, 66}},
    {"CRUNCH", Side::Dark, 2, {
        {knob(18, "FUZZ"), knob(19, "FUZZ TONE"), knob(20, "FUZZ BASS")},
        {knob(21, "FUZZ MIX"), list(22, "SAMPLER"), knob(23, "SAMPLER RATE")}},
     {80, 80}},
    {"CRUNCH 2", Side::Dark, 2, {
        {knob(24, "SAMPLER GRIT"), knob(25, "SAMPLER MIX"), knob(26, "PHASER")},
        {knob(27, "PHASER RATE"), knob(28, "PHASER DEPTH"), knob(29, "PHASER EDGE")}},
     {80, 80}},
    {"SPACE", Side::Dark, 3, {
        {list(31, "ECHO TIME"), list(33, "ECHO HEADS"), knob(32, "ECHO REPEATS")},
        {knob(30, "ECHO"), knob(34, "ECHO TONE"), knob(35, "ECHO WOW")},
        {knob(36, "ECHO HEAT"), knob(37, "ECHO WIDTH"), list(38, "REVERB TYPE")}},
     {66, 66, 66}},
    {"SPACE 2", Side::Dark, 2, {
        {knob(40, "REVERB SIZE"), knob(41, "REVERB TONE"), knob(42, "ECHO ON ALL")},
        {knob(43, "REVERB ON ALL"), knob(44, "REV LOW CUT"), knob(45, "SPACE DUCK")}},
     {80, 80}},
    {"OUT", Side::Dark, 3, {
        {knob(46, "DESK DRIVE"), knob(47, "GLUE"), knob(48, "PUMP")},
        {knob(49, "PUMP TIME"), knob(50, "BASS"), knob(51, "TREBLE")},
        {knob(52, "WIDTH"), none(), none()}},
     {66, 66, 66}},
    {"PADS", Side::Dark, 1, {
        {list(310, "LEARN"), none(), none()}},
     {90}},
    {"DRUM", Side::Dark, 1, {
        {list(64, "SELECTED DRUM"), knob(72, "DRUM ENV"), none()}},
     {90}}};
constexpr Spec panel {&theme, pages, 42, 311, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

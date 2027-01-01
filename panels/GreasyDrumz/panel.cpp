// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// GreasyDrumz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(56, 59, 62), rgb(32, 34, 37), rgb(255, 255, 255), rgb(192, 192, 194), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(56, 59, 62), rgb(32, 34, 37), rgb(255, 255, 255), rgb(192, 192, 194), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(59, 27, 33), rgb(30, 14, 17), rgb(16, 8, 9), rgb(212, 205, 206), rgb(188, 177, 180), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
constexpr Steps steps0 {68, 16};
constexpr Steps steps1 {84, 16};
constexpr Steps steps2 {100, 16};
constexpr Steps steps3 {116, 16};
constexpr Steps steps4 {132, 16};
constexpr Steps steps5 {148, 16};
constexpr Steps steps6 {164, 16};
constexpr Steps steps7 {180, 16};

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(253, "KICK CUTOFF"), knob(15, "ROOM"), knob(0, "LEVEL")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"KICK", Side::Dark, 3, {
        {knob(1, "TUNE"), knob(2, "DECAY"), knob(3, "TONE")},
        {knob(258, "PAN TRIM"), knob(32, "SNAP"), knob(33, "DROP")},
        {knob(34, "CLICK"), list(35, "MODEL"), knob(206, "WAVE SHAPE")}},
     {66, 66, 66}},
    {"KICK 2", Side::Dark, 3, {
        {knob(205, "WAVE PITCH"), knob(207, "WAVE DECAY"), knob(204, "WAVE MIX")},
        {knob(209, "ALLOY"), knob(210, "GRAIN COLOUR"), knob(211, "GRAIN DECAY")},
        {knob(208, "TEXTURE MIX"), list(252, "FILTER"), knob(254, "RESONANCE")}},
     {66, 66, 66}},
    {"KICK 3", Side::Dark, 2, {
        {knob(255, "ATK GAIN"), knob(256, "SUS GAIN"), knob(257, "WINDOW")},
        {knob(4, "LEVEL"), none(), none()}},
     {80, 80}},
    {"SNARE", Side::Dark, 3, {
        {knob(5, "TUNE"), knob(6, "DECAY"), knob(7, "TONE")},
        {knob(265, "PAN TRIM"), knob(36, "SNAP"), knob(37, "BODY")},
        {knob(38, "NOISE"), list(39, "MODEL"), knob(214, "WAVE SHAPE")}},
     {66, 66, 66}},
    {"SNARE 2", Side::Dark, 3, {
        {knob(213, "WAVE PITCH"), knob(215, "WAVE DECAY"), knob(212, "WAVE MIX")},
        {knob(217, "ALLOY"), knob(218, "GRAIN COLOUR"), knob(219, "GRAIN DECAY")},
        {knob(216, "TEXTURE MIX"), list(259, "FILTER"), knob(260, "CUTOFF")}},
     {66, 66, 66}},
    {"SNARE 3", Side::Dark, 2, {
        {knob(261, "RESONANCE"), knob(262, "ATK GAIN"), knob(263, "SUS GAIN")},
        {knob(264, "WINDOW"), knob(8, "LEVEL"), none()}},
     {80, 80}},
    {"CLAP", Side::Dark, 3, {
        {knob(9, "TUNE"), knob(10, "DECAY"), knob(11, "TONE")},
        {knob(272, "PAN TRIM"), knob(40, "SPREAD"), knob(41, "BAND")},
        {knob(42, "TAIL"), list(43, "MODEL"), knob(222, "WAVE SHAPE")}},
     {66, 66, 66}},
    {"CLAP 2", Side::Dark, 3, {
        {knob(221, "WAVE PITCH"), knob(223, "WAVE DECAY"), knob(220, "WAVE MIX")},
        {knob(225, "ALLOY"), knob(226, "GRAIN COLOUR"), knob(227, "GRAIN DECAY")},
        {knob(224, "TEXTURE MIX"), list(266, "FILTER"), knob(267, "CUTOFF")}},
     {66, 66, 66}},
    {"CLAP 3", Side::Dark, 2, {
        {knob(268, "RESONANCE"), knob(269, "ATK GAIN"), knob(270, "SUS GAIN")},
        {knob(271, "WINDOW"), knob(12, "LEVEL"), none()}},
     {80, 80}},
    {"HAT", Side::Dark, 3, {
        {knob(16, "TUNE"), knob(17, "DECAY"), knob(18, "TONE")},
        {knob(279, "PAN TRIM"), knob(44, "METAL"), knob(45, "OPEN")},
        {knob(46, "CHICK"), list(47, "MODEL"), knob(230, "WAVE SHAPE")}},
     {66, 66, 66}},
    {"HAT 2", Side::Dark, 3, {
        {knob(229, "WAVE PITCH"), knob(231, "WAVE DECAY"), knob(228, "WAVE MIX")},
        {knob(233, "ALLOY"), knob(234, "GRAIN COLOUR"), knob(235, "GRAIN DECAY")},
        {knob(232, "TEXTURE MIX"), list(273, "FILTER"), knob(274, "CUTOFF")}},
     {66, 66, 66}},
    {"HAT 3", Side::Dark, 2, {
        {knob(275, "RESONANCE"), knob(276, "ATK GAIN"), knob(277, "SUS GAIN")},
        {knob(278, "WINDOW"), knob(19, "LEVEL"), none()}},
     {80, 80}},
    {"TOM", Side::Dark, 3, {
        {knob(20, "TUNE"), knob(21, "DECAY"), knob(22, "TONE")},
        {knob(286, "PAN TRIM"), knob(48, "BEND"), knob(49, "ATTACK")},
        {knob(50, "COLOUR"), list(51, "MODEL"), knob(238, "WAVE SHAPE")}},
     {66, 66, 66}},
    {"TOM 2", Side::Dark, 3, {
        {knob(237, "WAVE PITCH"), knob(239, "WAVE DECAY"), knob(236, "WAVE MIX")},
        {knob(241, "ALLOY"), knob(242, "GRAIN COLOUR"), knob(243, "GRAIN DECAY")},
        {knob(240, "TEXTURE MIX"), list(280, "FILTER"), knob(281, "CUTOFF")}},
     {66, 66, 66}},
    {"TOM 3", Side::Dark, 2, {
        {knob(282, "RESONANCE"), knob(283, "ATK GAIN"), knob(284, "SUS GAIN")},
        {knob(285, "WINDOW"), knob(23, "LEVEL"), none()}},
     {80, 80}},
    {"RIDE", Side::Dark, 3, {
        {knob(24, "TUNE"), knob(25, "DECAY"), knob(26, "TONE")},
        {knob(293, "PAN TRIM"), knob(52, "WASH"), knob(53, "BELL")},
        {knob(54, "SIZE"), list(55, "MODEL"), knob(246, "WAVE SHAPE")}},
     {66, 66, 66}},
    {"RIDE 2", Side::Dark, 3, {
        {knob(245, "WAVE PITCH"), knob(247, "WAVE DECAY"), knob(244, "WAVE MIX")},
        {knob(249, "ALLOY"), knob(250, "GRAIN COLOUR"), knob(251, "GRAIN DECAY")},
        {knob(248, "TEXTURE MIX"), list(287, "FILTER"), knob(288, "CUTOFF")}},
     {66, 66, 66}},
    {"RIDE 3", Side::Dark, 2, {
        {knob(289, "RESONANCE"), knob(290, "ATK GAIN"), knob(291, "SUS GAIN")},
        {knob(292, "WINDOW"), knob(27, "LEVEL"), none()}},
     {80, 80}},
    {"KIT", Side::Dark, 1, {
        {knob(13, "DRIVE"), knob(14, "COMP"), none()}},
     {90}},
    {"MIX", Side::Dark, 2, {
        {knob(28, "PUNCH"), knob(29, "GLUE"), knob(30, "WIDTH")},
        {knob(31, "TILT"), knob(56, "HUMAN"), knob(57, "FLAM")}},
     {80, 80}},
    {"MIX 2", Side::Dark, 2, {
        {knob(58, "DRIFT"), toggle(59, "CHOKE"), knob(60, "KEY")},
        {knob(61, "VEL"), knob(62, "PUMP"), knob(63, "LIM")}},
     {80, 80}},
    {"GRID", Side::Dark, 2, {
        {knob(64, "SWING"), list(65, "LENGTH"), knob(66, "ACCENT")},
        {toggle(67, "RUN"), none(), none()}},
     {80, 60}},
    {"GRID 2", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps0},
    {"GRID 3", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps1},
    {"GRID 4", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps2},
    {"GRID 5", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps3},
    {"GRID 6", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps4},
    {"GRID 7", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps5},
    {"GRID 8", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps6},
    {"GRID 9", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps7},
    {"BENT", Side::Board, 3, {
        {knob(196, "WOBBLE"), knob(197, "CRUSH"), knob(198, "RING")},
        {knob(199, "SLIP"), knob(200, "DIRT"), knob(201, "ECHO")},
        {list(202, "ROUTE"), toggle(203, "BEND"), none()}},
     {66, 66, 66}},
    {"PADS", Side::Dark, 1, {
        {list(294, "LEARN"), none(), none()}},
     {90}}};
constexpr Spec panel {&theme, pages, 33, 295, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

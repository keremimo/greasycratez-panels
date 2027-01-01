// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Steelz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(35, 35, 35), rgb(14, 14, 14), rgb(255, 255, 255), rgb(186, 186, 186), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(35, 35, 35), rgb(14, 14, 14), rgb(255, 255, 255), rgb(186, 186, 186), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(52, 19, 22), rgb(26, 10, 11), rgb(14, 6, 6), rgb(210, 203, 204), rgb(186, 175, 176), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
constexpr Steps steps0 {13, 8};
constexpr short steps1_at[] {157, 158, 159, 160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 141, 142, 143, 144, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156};
constexpr Steps steps1 {0, 32, steps1_at};
constexpr short steps2_at[] {125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124};
constexpr Steps steps2 {0, 32, steps2_at};
constexpr short steps3_at[] {93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92};
constexpr Steps steps3 {0, 32, steps3_at};
constexpr Steps steps4 {173, 32};
constexpr Steps steps5 {205, 32};
constexpr Steps steps6 {237, 16};
constexpr Steps steps7 {253, 16};
constexpr Steps steps8 {61, 16};

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(310, "TONE"), knob(324, "REVERB"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PLAY", Side::Dark, 4, {
        {toggle(5, "PAD 1"), list(277, "1"), list(278, "1 TYPE")},
        {toggle(6, "PAD 2"), list(279, "2"), list(280, "2 TYPE")},
        {toggle(7, "PAD 3"), list(281, "3"), list(282, "3 TYPE")},
        {toggle(8, "PAD 4"), list(283, "4"), list(284, "4 TYPE")}},
     {50, 50, 50, 50}},
    {"PLAY 2", Side::Dark, 4, {
        {toggle(9, "PAD 5"), list(285, "5"), list(286, "5 TYPE")},
        {toggle(10, "PAD 6"), list(287, "6"), list(288, "6 TYPE")},
        {toggle(11, "PAD 7"), list(289, "7"), list(290, "7 TYPE")},
        {toggle(12, "PAD 8"), list(291, "8"), list(292, "8 TYPE")}},
     {50, 50, 50, 50}},
    {"PLAY 3", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps0},
    {"PLAY 4", Side::Dark, 3, {
        {toggle(21, "LEFT KNEE LEFT"), toggle(22, "LEFT KNEE UP"), toggle(23, "LEFT KNEE RIGHT")},
        {toggle(24, "RIGHT KNEE LEFT"), toggle(25, "RIGHT KNEE RIGHT"), knob(370, "BAR MIDDLE")},
        {list(368, "KEYBOARD"), list(369, "KEY CHORD"), none()}},
     {46, 66, 66}},
    {"KNOBS", Side::Dark, 3, {
        {list(1, "PLAY"), list(2, "STRUMMING"), list(3, "PICKING")},
        {list(4, "SONG"), knob(364, "SLIDE TIME"), knob(366, "VIBRATO")},
        {knob(365, "SCOOP"), knob(303, "BLOCKING"), list(26, "GUITAR")}},
     {66, 66, 66}},
    {"KNOBS 2", Side::Dark, 2, {
        {list(27, "TUNING"), list(36, "MOVEMENT"), knob(316, "SWELL")},
        {knob(341, "GAIN"), knob(328, "ECHO"), none()}},
     {80, 80}},
    {"GUITAR", Side::Dark, 1, {
        {list(28, "PICKUP"), list(29, "BAR"), none()}},
     {90}},
    {"PEDALS", Side::Dark, 1, {
        {choice(30, "PEDAL ORDER", "A B C", "C B A"), knob(31, "PEDAL TIME"), knob(32, "BAR OR PEDALS")}},
     {90}},
    {"PICK", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps1},
    {"PICK 2", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps2},
    {"PICK 3", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps3},
    {"PICK 4", Side::Dark, 1, {
        {list(33, "PICK RATE"), list(34, "PICK STEPS"), knob(35, "THUMB")}},
     {90}},
    {"MOVES", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps4},
    {"MOVES 2", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps5},
    {"MOVES 3", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps6},
    {"MOVES 4", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps7},
    {"MOVES 5", Side::Dark, 1, {
        {list(37, "MOVE RATE"), list(38, "MOVE STEPS"), none()}},
     {90}},
    {"STRUM", Side::Dark, 3, {
        {list(45, "1"), list(46, "2"), list(47, "3")},
        {list(48, "4"), list(49, "5"), list(50, "6")},
        {list(51, "7"), list(52, "8"), list(53, "9")}},
     {66, 66, 66}},
    {"STRUM 2", Side::Dark, 3, {
        {list(54, "10"), list(55, "11"), list(56, "12")},
        {list(57, "13"), list(58, "14"), list(59, "15")},
        {list(60, "16"), none(), none()}},
     {66, 66, 66}},
    {"STRUM 3", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps8},
    {"STRUM 4", Side::Dark, 1, {
        {list(39, "STRUM RATE"), list(40, "STRUM STEPS"), knob(41, "SWING")}},
     {90}},
    {"SONG", Side::Dark, 2, {
        {list(269, "STEP 1"), list(270, "STEP 2"), list(271, "STEP 3")},
        {list(272, "STEP 4"), list(273, "STEP 5"), list(274, "STEP 6")}},
     {80, 80}},
    {"SONG 2", Side::Dark, 2, {
        {list(275, "SONG STEP 7"), list(276, "SONG STEP 8"), list(42, "CHANGES")},
        {list(43, "CHORD LENGTH"), list(44, "SONG STEPS"), none()}},
     {80, 80}},
    {"STRINGS", Side::Dark, 3, {
        {list(293, "STRINGS"), knob(294, "SUSTAIN"), knob(295, "STRING AGE")},
        {knob(296, "SYMPATHY"), knob(297, "PICK EDGE"), knob(298, "PICK PLACE")},
        {knob(299, "PICK NOISE"), knob(300, "VELOCITY"), knob(301, "BAR WEIGHT")}},
     {66, 66, 66}},
    {"STRINGS 2", Side::Dark, 2, {
        {knob(302, "BAR NOISE"), knob(304, "BAR SLANT"), knob(305, "CHIMES")},
        {knob(306, "ENDLESS BOW"), knob(307, "BUZZ"), knob(308, "METAL")}},
     {80, 80}},
    {"TONE", Side::Dark, 3, {
        {knob(309, "PICKUP PLACE"), knob(311, "PICKUP LEVEL"), list(312, "BODY")},
        {knob(313, "BODY BLEND"), knob(314, "BODY SIZE"), knob(315, "MICROPHONE")},
        {knob(317, "SWELL TIME"), knob(318, "VOLUME PEDAL"), toggle(319, "AMP POWER")}},
     {66, 66, 66}},
    {"TONE 2", Side::Dark, 2, {
        {knob(320, "FINE TUNE"), knob(321, "SWEET THIRDS"), knob(322, "DRIFT")},
        {list(323, "OCTAVE"), none(), none()}},
     {80, 80}},
    {"SPACE", Side::Dark, 3, {
        {knob(325, "ROOM SIZE"), knob(326, "DARK"), knob(327, "DISTANCE")},
        {list(329, "ECHO TIME"), knob(330, "REPEATS"), knob(331, "ECHO TONE")},
        {knob(332, "TREMOLO"), knob(333, "TREMOLO RATE"), knob(334, "CHORUS")}},
     {66, 66, 66}},
    {"SPACE 2", Side::Dark, 2, {
        {knob(335, "WIDTH"), knob(336, "WARMTH"), knob(337, "LOW END")},
        {knob(338, "HIGH END"), knob(339, "PRESSURE"), none()}},
     {80, 80}},
    {"AMP", Side::Dark, 2, {
        {list(340, "AMP"), list(348, "CABINET"), knob(342, "MASTER")},
        {knob(343, "SAG"), knob(344, "BASS"), knob(345, "MIDDLE")}},
     {80, 80}},
    {"AMP 2", Side::Dark, 2, {
        {knob(346, "TREBLE"), knob(347, "PRESENCE"), knob(349, "MIC PLACE")},
        {knob(350, "AIR"), knob(351, "WILD"), none()}},
     {80, 80}},
    {"HAND", Side::Dark, 3, {
        {choice(352, "KEYS", "Pads", "Scale", "Held"), list(353, "KEY"), list(354, "SCALE")},
        {toggle(355, "HOLD"), list(356, "GRIP"), list(357, "LOWEST FRET")},
        {choice(358, "CHORDS", "True Steel", "Full"), knob(359, "SWEEP SPEED"), knob(360, "HUMAN")}},
     {66, 66, 66}},
    {"HAND 2", Side::Dark, 2, {
        {knob(361, "BACK STROKES"), knob(362, "RELEASE"), knob(363, "FRET SNAP")},
        {knob(367, "VIBRATO RATE"), none(), none()}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 34, 371, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

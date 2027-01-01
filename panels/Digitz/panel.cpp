// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Digitz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(169, 209, 183), rgb(126, 161, 139), rgb(16, 16, 18), rgb(34, 40, 38), rgb(16, 16, 18), rgb(255, 255, 255)},
    {rgb(169, 209, 183), rgb(126, 161, 139), rgb(16, 16, 18), rgb(34, 40, 38), rgb(16, 16, 18), rgb(255, 255, 255)},
    {rgb(100, 82, 76), rgb(51, 41, 39), rgb(28, 23, 21), rgb(221, 217, 216), rgb(202, 196, 194), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(76, "F1 CUTOFF"), knob(5, "BRIGHT"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"DIGITZ", Side::Dark, 3, {
        {list(12, "S1 WAVE"), knob(13, "S1 LEVEL"), list(28, "S2 WAVE")},
        {knob(29, "S2 LEVEL"), list(44, "S3 WAVE"), knob(45, "S3 LEVEL")},
        {list(60, "S4 WAVE"), knob(61, "S4 LEVEL"), list(1, "MACHINE")}},
     {66, 66, 66}},
    {"DIGITZ 2", Side::Dark, 3, {
        {knob(2, "GRAIN"), knob(3, "RING 1 X 2"), knob(4, "RING 3 X 4")},
        {knob(6, "FILTER PUSH"), knob(7, "ALL ATTACK"), knob(8, "ALL RELEASE")},
        {knob(9, "EFFECTS"), knob(10, "DETUNE"), knob(11, "SPREAD")}},
     {66, 66, 66}},
    {"MIX", Side::Dark, 3, {
        {knob(17, "S1 PAN"), knob(16, "S1 DELAY"), knob(33, "S2 PAN")},
        {knob(32, "S2 DELAY"), knob(49, "S3 PAN"), knob(48, "S3 DELAY")},
        {knob(65, "S4 PAN"), knob(64, "S4 DELAY"), none()}},
     {66, 66, 66}},
    {"SOURCE 1", Side::Dark, 2, {
        {knob(14, "COARSE"), knob(15, "FINE"), list(18, "VELOCITY")},
        {list(19, "KEYS"), knob(20, "ATTACK"), knob(21, "DECAY")}},
     {80, 80}},
    {"SOURCE 1B", Side::Dark, 2, {
        {knob(22, "BREAK"), knob(23, "SLOPE"), knob(24, "SUSTAIN")},
        {knob(25, "RELEASE"), knob(26, "VIBRATO"), knob(27, "AUTO BEND")}},
     {80, 80}},
    {"SOURCE 2", Side::Dark, 2, {
        {knob(30, "COARSE"), knob(31, "FINE"), list(34, "VELOCITY")},
        {list(35, "KEYS"), knob(36, "ATTACK"), knob(37, "DECAY")}},
     {80, 80}},
    {"SOURCE 2B", Side::Dark, 2, {
        {knob(38, "BREAK"), knob(39, "SLOPE"), knob(40, "SUSTAIN")},
        {knob(41, "RELEASE"), knob(42, "VIBRATO"), knob(43, "AUTO BEND")}},
     {80, 80}},
    {"SOURCE 3", Side::Dark, 2, {
        {knob(46, "COARSE"), knob(47, "FINE"), list(50, "VELOCITY")},
        {list(51, "KEYS"), knob(52, "ATTACK"), knob(53, "DECAY")}},
     {80, 80}},
    {"SOURCE 3B", Side::Dark, 2, {
        {knob(54, "BREAK"), knob(55, "SLOPE"), knob(56, "SUSTAIN")},
        {knob(57, "RELEASE"), knob(58, "VIBRATO"), knob(59, "AUTO BEND")}},
     {80, 80}},
    {"SOURCE 4", Side::Dark, 2, {
        {knob(62, "COARSE"), knob(63, "FINE"), list(66, "VELOCITY")},
        {list(67, "KEYS"), knob(68, "ATTACK"), knob(69, "DECAY")}},
     {80, 80}},
    {"SOURCE 4B", Side::Dark, 2, {
        {knob(70, "BREAK"), knob(71, "SLOPE"), knob(72, "SUSTAIN")},
        {knob(73, "RELEASE"), knob(74, "VIBRATO"), knob(75, "AUTO BEND")}},
     {80, 80}},
    {"FILTER", Side::Dark, 2, {
        {knob(77, "F1 RESONANCE"), knob(78, "F1 ENVELOPE"), knob(79, "F1 KEYS")},
        {knob(80, "F2 CUTOFF"), knob(81, "F2 RESONANCE"), knob(82, "F2 ENVELOPE")}},
     {80, 80}},
    {"FILTER 2", Side::Dark, 2, {
        {knob(83, "F2 KEYS"), list(84, "ROUTE"), knob(85, "FILTER DRIVE")},
        {knob(86, "PRESS > FLT"), knob(87, "WHEEL > FLT"), none()}},
     {80, 80}},
    {"FILTER ENV", Side::Dark, 3, {
        {knob(88, "F1 ATTACK"), knob(89, "F1 DECAY"), knob(90, "F1 BREAK")},
        {knob(91, "F1 SLOPE"), knob(92, "F1 SUSTAIN"), knob(93, "F1 RELEASE")},
        {knob(94, "F1 VELOCITY"), knob(95, "F1 KEY TIME"), knob(96, "F2 ATTACK")}},
     {66, 66, 66}},
    {"FILTER ENV 2", Side::Dark, 3, {
        {knob(97, "DECAY"), knob(98, "BREAK"), knob(99, "SLOPE")},
        {knob(100, "SUSTAIN"), knob(101, "RELEASE"), knob(102, "VELOCITY")},
        {knob(103, "KEY TIME"), none(), none()}},
     {66, 66, 66}},
    {"MOD", Side::Dark, 3, {
        {knob(104, "VIBRATO RATE"), list(105, "VIBRATO SHAPE"), knob(106, "VIBRATO DELAY")},
        {knob(107, "VIBRATO DEPTH"), knob(108, "LFO RATE"), list(109, "LFO SHAPE")},
        {list(110, "LFO SYNC"), knob(111, "LFO FADE"), knob(112, "LFO > FLT 1")}},
     {66, 66, 66}},
    {"MOD 2", Side::Dark, 3, {
        {knob(113, "LFO > FLT 2"), knob(114, "LFO > LEVEL"), knob(115, "LFO > PAN")},
        {knob(116, "BEND START"), knob(117, "BEND TIME"), knob(118, "BEND RELEASE")},
        {knob(119, "BEND VELOCITY"), none(), none()}},
     {66, 66, 66}},
    {"DRAW", Side::Dark, 3, {
        {knob(120, "1"), knob(121, "2"), knob(122, "3")},
        {knob(123, "4"), knob(124, "5"), knob(125, "6")},
        {knob(126, "7"), knob(127, "8"), knob(128, "9")}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 120, 9},
    {"DRAW 2", Side::Dark, 3, {
        {knob(129, "10"), knob(130, "11"), knob(131, "12")},
        {knob(132, "13"), knob(133, "14"), knob(134, "15")},
        {knob(135, "16"), none(), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 129, 7},
    {"LINK", Side::Dark, 3, {
        {toggle(163, "SYNC 1 > 2"), knob(164, "SWEEP 2"), toggle(165, "SYNC 3 > 4")},
        {knob(166, "SWEEP 4"), knob(167, "WIDTH 1 + 2"), knob(168, "WIDTH 3 + 4")},
        {knob(169, "LFO > WIDTH"), knob(170, "ENV > WIDTH"), knob(171, "BALANCE PAIRS")}},
     {66, 66, 66}},
    {"LINK 2", Side::Dark, 3, {
        {knob(172, "BALANCE INSIDE"), knob(173, "LFO > BALANCE"), knob(174, "WHEEL > BALANCE")},
        {list(175, "CHASE"), list(176, "CHASE TIME"), knob(177, "CHASE LEVEL")},
        {list(178, "CHASE REPEATS"), none(), none()}},
     {66, 66, 66}},
    {"FX", Side::Dark, 3, {
        {list(136, "FX1 TYPE"), knob(137, "FX1 TIME"), knob(138, "FX1 COLOR")},
        {knob(139, "FX1 DEPTH"), list(140, "FX2 TYPE"), knob(141, "FX2 TIME")},
        {knob(142, "FX2 COLOR"), knob(143, "FX2 DEPTH"), knob(144, "FX1 MIX")}},
     {66, 66, 66}},
    {"FX 2", Side::Dark, 2, {
        {knob(145, "FX2 MIX"), choice(146, "PLACEMENT", "Serial", "Parallel"), knob(147, "LOW")},
        {knob(148, "MID"), knob(149, "HIGH"), knob(150, "WIDTH")}},
     {80, 80}},
    {"PLAY", Side::Dark, 2, {
        {list(151, "VOICES"), knob(152, "GLIDE"), knob(153, "BEND")},
        {list(154, "OCTAVE"), knob(155, "SPLIT KEY"), knob(156, "SWITCH VEL")}},
     {80, 80}},
    {"PLAY 2", Side::Dark, 2, {
        {knob(157, "VELOCITY"), knob(158, "DRIFT"), knob(159, "WHEEL > VIBRATO")},
        {knob(160, "PRESS > VIBRATO"), knob(161, "PRESS > LEVEL"), knob(162, "VEL > ATK")}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 26, 179, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Randomizer, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(24, 25, 43), rgb(5, 6, 21), rgb(255, 255, 255), rgb(183, 183, 188), rgb(29, 209, 247), rgb(16, 16, 18)},
    {rgb(24, 25, 43), rgb(5, 6, 21), rgb(255, 255, 255), rgb(183, 183, 188), rgb(29, 209, 247), rgb(16, 16, 18)},
    {rgb(48, 15, 26), rgb(24, 8, 13), rgb(13, 4, 7), rgb(209, 202, 205), rgb(185, 173, 177), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(29, 209, 247)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 67, 68, 69, 70, at); }
void env1(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 109, 110, 111, 112, at); }
void env2(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 151, 152, 153, 154, at); }
void env3(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 193, 194, 195, 196, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(63, "A CUTOFF"), knob(64, "A RESO"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"RAND", Side::Dark, 3, {
        {toggle(1, "RANDOMIZE"), toggle(2, "MUTATE"), toggle(3, "UNDO")},
        {toggle(4, "RECALL IDEA"), knob(5, "IDEA #"), knob(7, "MUTATE AMT")},
        {list(6, "STYLE"), list(13, "PATCH TYPE"), list(14, "TONIC")}},
     {46, 66, 66}},
    {"KEEP", Side::Dark, 2, {
        {toggle(8, "KEEP KEY"), toggle(9, "KEEP TEMPO"), toggle(10, "KEEP TYPE")},
        {toggle(11, "KEEP FX"), toggle(12, "KEEP MIX"), toggle(219, "MIDI KILL")}},
     {60, 60}},
    {"SONG", Side::Dark, 2, {
        {list(15, "SCALE"), list(16, "PLAY"), list(17, "KEYS")},
        {choice(18, "TEMPO", "MPC", "Free"), knob(19, "FREE BPM"), choice(20, "TIME", "1/2x", "1x", "2x")}},
     {80, 80}},
    {"SONG 2", Side::Dark, 2, {
        {knob(21, "SWING"), knob(22, "EVOLVE"), list(23, "JINGLE BARS")},
        {knob(24, "HUMANIZE"), none(), none()}},
     {80, 80}},
    {"FX", Side::Dark, 3, {
        {list(25, "DELAY TIME"), knob(26, "DELAY FDBK"), knob(27, "DELAY TONE")},
        {knob(28, "DELAY MIX"), knob(29, "DELAY WIDTH"), knob(30, "REV SIZE")},
        {knob(31, "REV TONE"), knob(32, "REV MIX"), knob(33, "REV MOD")}},
     {66, 66, 66}},
    {"FX 2", Side::Dark, 2, {
        {knob(34, "GLUE"), knob(35, "DRIVE"), knob(36, "TILT")},
        {knob(37, "WIDTH"), none(), none()}},
     {80, 80}},
    {"MOD", Side::Dark, 3, {
        {list(38, "1 SRC"), list(39, "1 DST"), knob(40, "1 AMT")},
        {list(41, "2 SRC"), list(42, "2 DST"), knob(43, "2 AMT")},
        {list(44, "3 SRC"), list(45, "3 DST"), knob(46, "3 AMT")}},
     {66, 66, 66}},
    {"MOD 2", Side::Dark, 2, {
        {list(47, "MOD 4 SRC"), list(48, "MOD 4 DST"), knob(49, "MOD 4 AMT")},
        {knob(50, "DRIFT SPEED"), none(), none()}},
     {80, 80}},
    {"LAYER A", Side::Dark, 3, {
        {toggle(51, "ON"), list(52, "ENGINE"), knob(53, "LEVEL")},
        {knob(54, "PAN"), list(55, "OCTAVE"), knob(56, "TIMBRE")},
        {knob(57, "COLOR"), knob(58, "DETUNE"), choice(59, "VOICES", "Mono", "Poly")}},
     {66, 66, 66}},
    {"LAYER A 2", Side::Dark, 2, {
        {list(60, "CHORD"), knob(61, "GLIDE"), list(62, "FILTER")},
        {knob(65, "FILTER ENV"), knob(66, "DRIVE"), none()}},
     {80, 80}},
    {"LAYER A 3", Side::Dark, 2, {
        {knob(67, "ATTACK"), knob(68, "DECAY"), knob(69, "SUSTAIN")},
        {knob(70, "RELEASE"), knob(71, "LFO RATE"), list(72, "LFO SHAPE")}},
     {66, 66}, -1, env0, 64},
    {"LAYER A 4", Side::Dark, 3, {
        {list(73, "LFO DEST"), knob(74, "LFO DEPTH"), knob(75, "REV SEND")},
        {knob(76, "DLY SEND"), knob(77, "STEPS"), knob(78, "HITS")},
        {knob(79, "ROTATE"), list(80, "RATE"), knob(81, "MELODY")}},
     {66, 66, 66}},
    {"LAYER A 5", Side::Dark, 3, {
        {list(82, "RANGE"), list(83, "MOTION"), knob(84, "CHANCE")},
        {knob(85, "GATE"), knob(86, "HOLD"), knob(87, "SLIDE")},
        {knob(88, "ACCENT"), knob(89, "RATCHET"), knob(90, "OCT JUMP")}},
     {66, 66, 66}},
    {"LAYER A 6", Side::Dark, 2, {
        {knob(91, "VELOCITY"), list(92, "DEGREE"), knob(220, "VOL")},
        {knob(221, "MIX PAN"), choice(222, "MIX FLT", "Off", "LP", "BP"), knob(223, "FREQ")}},
     {80, 80}},
    {"LAYER B", Side::Dark, 3, {
        {toggle(93, "ON"), list(94, "ENGINE"), knob(95, "LEVEL")},
        {knob(96, "PAN"), list(97, "OCTAVE"), knob(98, "TIMBRE")},
        {knob(99, "COLOR"), knob(100, "DETUNE"), choice(101, "VOICES", "Mono", "Poly")}},
     {66, 66, 66}},
    {"LAYER B 2", Side::Dark, 3, {
        {list(102, "CHORD"), knob(103, "GLIDE"), list(104, "FILTER")},
        {knob(105, "CUTOFF"), knob(106, "RESO"), knob(107, "FILTER ENV")},
        {knob(108, "DRIVE"), none(), none()}},
     {66, 66, 66}},
    {"LAYER B 3", Side::Dark, 2, {
        {knob(109, "ATTACK"), knob(110, "DECAY"), knob(111, "SUSTAIN")},
        {knob(112, "RELEASE"), knob(113, "LFO RATE"), list(114, "LFO SHAPE")}},
     {66, 66}, -1, env1, 64},
    {"LAYER B 4", Side::Dark, 3, {
        {list(115, "LFO DEST"), knob(116, "LFO DEPTH"), knob(117, "REV SEND")},
        {knob(118, "DLY SEND"), knob(119, "STEPS"), knob(120, "HITS")},
        {knob(121, "ROTATE"), list(122, "RATE"), knob(123, "MELODY")}},
     {66, 66, 66}},
    {"LAYER B 5", Side::Dark, 3, {
        {list(124, "RANGE"), list(125, "MOTION"), knob(126, "CHANCE")},
        {knob(127, "GATE"), knob(128, "HOLD"), knob(129, "SLIDE")},
        {knob(130, "ACCENT"), knob(131, "RATCHET"), knob(132, "OCT JUMP")}},
     {66, 66, 66}},
    {"LAYER B 6", Side::Dark, 2, {
        {knob(133, "VELOCITY"), list(134, "DEGREE"), knob(224, "VOL")},
        {knob(225, "MIX PAN"), choice(226, "MIX FLT", "Off", "LP", "BP"), knob(227, "FREQ")}},
     {80, 80}},
    {"LAYER C", Side::Dark, 3, {
        {toggle(135, "ON"), list(136, "ENGINE"), knob(137, "LEVEL")},
        {knob(138, "PAN"), list(139, "OCTAVE"), knob(140, "TIMBRE")},
        {knob(141, "COLOR"), knob(142, "DETUNE"), choice(143, "VOICES", "Mono", "Poly")}},
     {66, 66, 66}},
    {"LAYER C 2", Side::Dark, 3, {
        {list(144, "CHORD"), knob(145, "GLIDE"), list(146, "FILTER")},
        {knob(147, "CUTOFF"), knob(148, "RESO"), knob(149, "FILTER ENV")},
        {knob(150, "DRIVE"), none(), none()}},
     {66, 66, 66}},
    {"LAYER C 3", Side::Dark, 2, {
        {knob(151, "ATTACK"), knob(152, "DECAY"), knob(153, "SUSTAIN")},
        {knob(154, "RELEASE"), knob(155, "LFO RATE"), list(156, "LFO SHAPE")}},
     {66, 66}, -1, env2, 64},
    {"LAYER C 4", Side::Dark, 3, {
        {list(157, "LFO DEST"), knob(158, "LFO DEPTH"), knob(159, "REV SEND")},
        {knob(160, "DLY SEND"), knob(161, "STEPS"), knob(162, "HITS")},
        {knob(163, "ROTATE"), list(164, "RATE"), knob(165, "MELODY")}},
     {66, 66, 66}},
    {"LAYER C 5", Side::Dark, 3, {
        {list(166, "RANGE"), list(167, "MOTION"), knob(168, "CHANCE")},
        {knob(169, "GATE"), knob(170, "HOLD"), knob(171, "SLIDE")},
        {knob(172, "ACCENT"), knob(173, "RATCHET"), knob(174, "OCT JUMP")}},
     {66, 66, 66}},
    {"LAYER C 6", Side::Dark, 2, {
        {knob(175, "VELOCITY"), list(176, "DEGREE"), knob(228, "VOL")},
        {knob(229, "MIX PAN"), choice(230, "MIX FLT", "Off", "LP", "BP"), knob(231, "FREQ")}},
     {80, 80}},
    {"LAYER D", Side::Dark, 3, {
        {toggle(177, "ON"), list(178, "ENGINE"), knob(179, "LEVEL")},
        {knob(180, "PAN"), list(181, "OCTAVE"), knob(182, "TIMBRE")},
        {knob(183, "COLOR"), knob(184, "DETUNE"), choice(185, "VOICES", "Mono", "Poly")}},
     {66, 66, 66}},
    {"LAYER D 2", Side::Dark, 3, {
        {list(186, "CHORD"), knob(187, "GLIDE"), list(188, "FILTER")},
        {knob(189, "CUTOFF"), knob(190, "RESO"), knob(191, "FILTER ENV")},
        {knob(192, "DRIVE"), none(), none()}},
     {66, 66, 66}},
    {"LAYER D 3", Side::Dark, 2, {
        {knob(193, "ATTACK"), knob(194, "DECAY"), knob(195, "SUSTAIN")},
        {knob(196, "RELEASE"), knob(197, "LFO RATE"), list(198, "LFO SHAPE")}},
     {66, 66}, -1, env3, 64},
    {"LAYER D 4", Side::Dark, 3, {
        {list(199, "LFO DEST"), knob(200, "LFO DEPTH"), knob(201, "REV SEND")},
        {knob(202, "DLY SEND"), knob(203, "STEPS"), knob(204, "HITS")},
        {knob(205, "ROTATE"), list(206, "RATE"), knob(207, "MELODY")}},
     {66, 66, 66}},
    {"LAYER D 5", Side::Dark, 3, {
        {list(208, "RANGE"), list(209, "MOTION"), knob(210, "CHANCE")},
        {knob(211, "GATE"), knob(212, "HOLD"), knob(213, "SLIDE")},
        {knob(214, "ACCENT"), knob(215, "RATCHET"), knob(216, "OCT JUMP")}},
     {66, 66, 66}},
    {"LAYER D 6", Side::Dark, 2, {
        {knob(217, "VELOCITY"), list(218, "DEGREE"), knob(232, "VOL")},
        {knob(233, "MIX PAN"), choice(234, "MIX FLT", "Off", "LP", "BP"), knob(235, "FREQ")}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 33, 236, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

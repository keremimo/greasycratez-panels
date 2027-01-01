// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Flarez, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(225, 218, 206), rgb(174, 168, 158), rgb(16, 16, 18), rgb(56, 55, 54), rgb(40, 49, 158), rgb(255, 255, 255)},
    {rgb(225, 218, 206), rgb(174, 168, 158), rgb(16, 16, 18), rgb(56, 55, 54), rgb(40, 49, 158), rgb(255, 255, 255)},
    {rgb(121, 85, 85), rgb(61, 43, 43), rgb(34, 24, 24), rgb(226, 218, 218), rgb(209, 197, 197), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 96, 97, 98, 99, at); }
void env1(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 108, 109, 110, 111, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(11, "D1 VOLT"), knob(27, "D2 VOLT"), knob(0, "MASTER")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"SKY", Side::Dark, 3, {
        {list(179, "SNAP"), toggle(14, "D1 HOLD"), toggle(30, "D2 HOLD")},
        {toggle(46, "D4 HOLD"), toggle(62, "D5 HOLD"), choice(1, "D1 SAW 1", "Mute", "Saw", "Light")},
        {choice(2, "D1 SAW 2", "Mute", "Saw", "Light"), choice(3, "D1 SAW 3", "Mute", "Saw", "Light"), choice(4, "D1 SAW 4", "Mute", "Saw", "Light")}},
     {66, 66, 66}},
    {"SKY 2", Side::Dark, 3, {
        {choice(5, "D1 SAW 5", "Mute", "Saw", "Light"), choice(17, "D2 SAW 1", "Mute", "Saw", "Light"), choice(18, "D2 SAW 2", "Mute", "Saw", "Light")},
        {choice(19, "D2 SAW 3", "Mute", "Saw", "Light"), choice(20, "D2 SAW 4", "Mute", "Saw", "Light"), choice(21, "D2 SAW 5", "Mute", "Saw", "Light")},
        {choice(33, "D4 SAW 1", "Mute", "Saw", "Light"), choice(34, "D4 SAW 2", "Mute", "Saw", "Light"), choice(35, "D4 SAW 3", "Mute", "Saw", "Light")}},
     {66, 66, 66}},
    {"SKY 3", Side::Dark, 3, {
        {choice(36, "D4 SAW 4", "Mute", "Saw", "Light"), choice(37, "D4 SAW 5", "Mute", "Saw", "Light"), choice(49, "D5 SAW 1", "Mute", "Saw", "Light")},
        {choice(50, "D5 SAW 2", "Mute", "Saw", "Light"), choice(51, "D5 SAW 3", "Mute", "Saw", "Light"), choice(52, "D5 SAW 4", "Mute", "Saw", "Light")},
        {choice(53, "D5 SAW 5", "Mute", "Saw", "Light"), choice(195, "PLAY 1", "-", "Play"), choice(196, "PLAY 2", "-", "Play")}},
     {66, 66, 66}},
    {"SKY 4", Side::Dark, 3, {
        {choice(197, "3", "-", "Play"), choice(198, "4", "-", "Play"), choice(199, "5", "-", "Play")},
        {choice(200, "6", "-", "Play"), choice(201, "7", "-", "Play"), choice(202, "8", "-", "Play")},
        {choice(203, "9", "-", "Play"), choice(204, "10", "-", "Play"), choice(205, "11", "-", "Play")}},
     {66, 66, 66}},
    {"SKY 5", Side::Dark, 3, {
        {choice(206, "PLAY 12", "-", "Play"), toggle(77, "N3 HOLD"), toggle(89, "N6 HOLD")},
        {choice(207, "STOP", "-", "Stop"), knob(43, "D4 VOLT"), knob(59, "D5 VOLT")},
        {knob(132, "FILTER L"), knob(133, "RES L"), knob(156, "BLEND")}},
     {66, 66, 66}},
    {"SKY 6", Side::Dark, 3, {
        {knob(117, "DRONE 1 LEVEL"), knob(119, "DRONE 2 LEVEL"), knob(127, "DRONE 4 LEVEL")},
        {knob(129, "DRONE 5 LEVEL"), knob(121, "NOISE 3 LEVEL"), knob(131, "NOISE 6 LEVEL")},
        {knob(123, "OSC A LEVEL"), knob(125, "OSC B LEVEL"), none()}},
     {66, 66, 66}},
    {"DRONE 1", Side::Dark, 3, {
        {knob(6, "TUNE 1"), knob(7, "TUNE 2"), knob(8, "TUNE 3")},
        {knob(9, "TUNE 4"), knob(10, "TUNE 5"), knob(12, "ATTACK")},
        {knob(13, "RELEASE"), knob(15, "LIGHT AMT"), list(16, "LIGHT SRC")}},
     {66, 66, 66}},
    {"DRONE 2", Side::Dark, 3, {
        {knob(22, "TUNE 1"), knob(23, "TUNE 2"), knob(24, "TUNE 3")},
        {knob(25, "TUNE 4"), knob(26, "TUNE 5"), knob(28, "ATTACK")},
        {knob(29, "RELEASE"), knob(31, "LIGHT AMT"), list(32, "LIGHT SRC")}},
     {66, 66, 66}},
    {"DRONE 4", Side::Dark, 3, {
        {knob(38, "TUNE 1"), knob(39, "TUNE 2"), knob(40, "TUNE 3")},
        {knob(41, "TUNE 4"), knob(42, "TUNE 5"), knob(44, "ATTACK")},
        {knob(45, "RELEASE"), knob(47, "LIGHT AMT"), list(48, "LIGHT SRC")}},
     {66, 66, 66}},
    {"DRONE 5", Side::Dark, 3, {
        {knob(54, "TUNE 1"), knob(55, "TUNE 2"), knob(56, "TUNE 3")},
        {knob(57, "TUNE 4"), knob(58, "TUNE 5"), knob(60, "ATTACK")},
        {knob(61, "RELEASE"), knob(63, "LIGHT AMT"), list(64, "LIGHT SRC")}},
     {66, 66, 66}},
    {"NOISE 3", Side::Dark, 2, {
        {knob(66, "RATE"), choice(67, "RATE X10", "x1", "x10"), knob(68, "DEPTH")},
        {knob(69, "DIVIDER"), knob(70, "PITCH"), choice(71, "RANGE", "Low", "High")}},
     {80, 80}},
    {"NOISE 3B", Side::Dark, 2, {
        {knob(72, "N3 NOISE"), toggle(73, "N3 FM"), toggle(74, "N3 AM")},
        {knob(75, "N3 ATTACK"), knob(76, "N3 RELEASE"), knob(120, "NOISE 3 PAN")}},
     {80, 80}},
    {"NOISE 6", Side::Dark, 2, {
        {knob(78, "RATE"), choice(79, "RATE X10", "x1", "x10"), knob(80, "DEPTH")},
        {knob(81, "DIVIDER"), knob(82, "PITCH"), choice(83, "RANGE", "Low", "High")}},
     {80, 80}},
    {"NOISE 6B", Side::Dark, 2, {
        {knob(84, "N6 NOISE"), toggle(85, "N6 FM"), toggle(86, "N6 AM")},
        {knob(87, "N6 ATTACK"), knob(88, "N6 RELEASE"), knob(130, "NOISE 6 PAN")}},
     {80, 80}},
    {"OSC A", Side::Dark, 3, {
        {list(90, "A WAVE"), list(91, "A OCTAVE"), knob(92, "A TUNE")},
        {knob(93, "A SUB"), knob(94, "A WIDTH"), knob(95, "A PWM")},
        {knob(114, "FM A TO B"), knob(115, "GLIDE"), none()}},
     {66, 66, 66}},
    {"OSC A 2", Side::Dark, 3, {
        {knob(96, "A ATTACK"), knob(97, "A DECAY"), knob(98, "A SUSTAIN")},
        {knob(99, "A RELEASE"), toggle(100, "A HOLD"), toggle(101, "A LOOP")},
        {knob(122, "OSC A PAN"), none(), none()}},
     {48, 48, 48}, -1, env0, 64},
    {"OSC B", Side::Dark, 2, {
        {list(102, "WAVE"), list(103, "OCTAVE"), knob(104, "TUNE")},
        {knob(105, "SUB"), knob(106, "WIDTH"), knob(107, "PWM")}},
     {80, 80}},
    {"OSC B 2", Side::Dark, 3, {
        {knob(108, "B ATTACK"), knob(109, "B DECAY"), knob(110, "B SUSTAIN")},
        {knob(111, "B RELEASE"), toggle(112, "B HOLD"), toggle(113, "B LOOP")},
        {knob(124, "OSC B PAN"), none(), none()}},
     {48, 48, 48}, -1, env1, 64},
    {"PLATES", Side::Dark, 2, {
        {knob(183, "1"), knob(184, "2"), knob(185, "3")},
        {knob(186, "4"), knob(187, "5"), knob(188, "6")}},
     {66, 66}, -1, nullptr, 44, nullptr, false, 183, 6},
    {"PLATES 2", Side::Dark, 2, {
        {knob(189, "7"), knob(190, "8"), knob(191, "9")},
        {knob(192, "10"), knob(193, "11"), knob(194, "12")}},
     {66, 66}, -1, nullptr, 44, nullptr, false, 189, 6},
    {"PLATES 3", Side::Dark, 1, {
        {choice(182, "PLATES", "Keys", "Free"), toggle(181, "PAD LATCH"), list(180, "ROOT")}},
     {90}},
    {"MIX", Side::Dark, 2, {
        {knob(116, "1 PAN"), knob(118, "2 PAN"), knob(126, "4 PAN")},
        {knob(128, "5 PAN"), none(), none()}},
     {80, 80}},
    {"FILTER", Side::Dark, 2, {
        {choice(134, "TYPE L", "LP", "BP"), knob(135, "MOD L"), knob(137, "FILTER R")},
        {knob(138, "RES R"), choice(139, "TYPE R", "LP", "BP"), knob(140, "MOD R")}},
     {80, 80}},
    {"FILTER 2", Side::Dark, 2, {
        {list(136, "MOD SRC L"), list(141, "MOD SRC R"), toggle(142, "LINK")},
        {knob(143, "DIST"), knob(144, "GAIN"), none()}},
     {80, 80}},
    {"SPACE", Side::Dark, 2, {
        {list(145, "PROGRAM L"), list(146, "PROGRAM R"), knob(147, "FX X")},
        {knob(148, "FX Y"), knob(149, "FX Z"), list(150, "SOURCE X")}},
     {80, 80}},
    {"SPACE 2", Side::Dark, 2, {
        {list(151, "SOURCE Y"), list(152, "SOURCE Z"), knob(153, "AMOUNT X")},
        {knob(154, "AMOUNT Y"), knob(155, "AMOUNT Z"), none()}},
     {80, 80}},
    {"MOTION", Side::Dark, 3, {
        {knob(157, "LFO A WAVE"), knob(158, "LFO A RATE"), choice(159, "LFO A SPEED", "x1", "x6", "x10")},
        {knob(160, "LFO B WAVE"), knob(161, "LFO B RATE"), choice(162, "LFO B SPEED", "x1", "x6", "x10")},
        {knob(163, "STICK X"), knob(164, "STICK Y"), knob(65, "DRIFT")}},
     {66, 66, 66}},
    {"SEQ", Side::Dark, 3, {
        {knob(168, "STEP 1"), knob(169, "STEP 2"), knob(170, "STEP 3")},
        {knob(171, "STEP 4"), knob(172, "STEP 5"), choice(165, "STAGES", "3", "4", "5")},
        {knob(166, "SEQ RATE"), list(167, "SEQ SYNC"), toggle(173, "GATE 1")}},
     {66, 66, 66}},
    {"SEQ 2", Side::Dark, 2, {
        {toggle(174, "2"), toggle(175, "3"), toggle(176, "4")},
        {toggle(177, "5"), list(178, "TO"), none()}},
     {60, 80}}};
constexpr Spec panel {&theme, pages, 30, 208, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Softkeyz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(41, 41, 41), rgb(20, 20, 20), rgb(255, 255, 255), rgb(188, 188, 188), rgb(177, 78, 66), rgb(255, 255, 255)},
    {rgb(41, 41, 41), rgb(20, 20, 20), rgb(255, 255, 255), rgb(188, 188, 188), rgb(177, 78, 66), rgb(255, 255, 255)},
    {rgb(54, 21, 25), rgb(27, 11, 13), rgb(15, 6, 7), rgb(211, 204, 204), rgb(187, 175, 177), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(177, 78, 66)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(40, "CUTOFF"), knob(135, "REVERB"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"SOFTKEYZ", Side::Dark, 3, {
        {list(1, "OSC 1 WAVE"), knob(13, "OSC 1 VOLUME"), list(14, "OSC 2 WAVE")},
        {knob(26, "OSC 2 VOLUME"), list(27, "OSC 3 WAVE"), knob(39, "OSC 3 VOLUME")},
        {knob(54, "GRIT"), knob(43, "FILTER DRIVE"), knob(41, "RESONANCE")}},
     {66, 66, 66}},
    {"SOFTKEYZ 2", Side::Dark, 2, {
        {knob(45, "FLT AMOUNT 1"), knob(42, "FILTER KEYS"), knob(93, "ENV 4 TIME 1")},
        {knob(95, "ENV 4 TIME 3"), knob(91, "ENV 4 LEVEL 3"), knob(96, "ENV 4 TIME 4")}},
     {80, 80}},
    {"OSC 1", Side::Dark, 2, {
        {list(5, "1 PITCH SOURCE 1"), knob(6, "1 PITCH AMT 1"), list(7, "1 PITCH SOURCE 2")},
        {knob(8, "1 PITCH AMT 2"), list(9, "1 LEVEL SOURCE 1"), knob(10, "1 LEVEL AMT 1")}},
     {80, 80}},
    {"OSC 1B", Side::Dark, 2, {
        {list(11, "1 LEVEL SOURCE 2"), knob(12, "1 LEVEL AMT 2"), list(2, "1 OCTAVE")},
        {list(3, "1 SEMI"), knob(4, "1 FINE"), none()}},
     {80, 80}},
    {"OSC 2", Side::Dark, 2, {
        {list(18, "2 PITCH SOURCE 1"), knob(19, "2 PITCH AMT 1"), list(20, "2 PITCH SOURCE 2")},
        {knob(21, "2 PITCH AMT 2"), list(22, "2 LEVEL SOURCE 1"), knob(23, "2 LEVEL AMT 1")}},
     {80, 80}},
    {"OSC 2B", Side::Dark, 2, {
        {list(24, "2 LEVEL SOURCE 2"), knob(25, "2 LEVEL AMT 2"), list(15, "2 OCTAVE")},
        {list(16, "2 SEMI"), knob(17, "2 FINE"), none()}},
     {80, 80}},
    {"OSC 3", Side::Dark, 2, {
        {list(31, "3 PITCH SOURCE 1"), knob(32, "3 PITCH AMT 1"), list(33, "3 PITCH SOURCE 2")},
        {knob(34, "3 PITCH AMT 2"), list(35, "3 LEVEL SOURCE 1"), knob(36, "3 LEVEL AMT 1")}},
     {80, 80}},
    {"OSC 3B", Side::Dark, 2, {
        {list(37, "3 LEVEL SOURCE 2"), knob(38, "3 LEVEL AMT 2"), list(28, "3 OCTAVE")},
        {list(29, "3 SEMI"), knob(30, "3 FINE"), none()}},
     {80, 80}},
    {"FILTER", Side::Dark, 2, {
        {list(44, "FLT SOURCE 1"), list(46, "FLT SOURCE 2"), knob(47, "FLT AMOUNT 2")},
        {knob(48, "VOICE LEVEL"), list(49, "PAN"), list(50, "PAN SOURCE")}},
     {80, 80}},
    {"FILTER 2", Side::Dark, 2, {
        {knob(51, "PAN AMOUNT"), toggle(52, "SYNC"), knob(53, "AM")},
        {knob(55, "DRIFT"), none(), none()}},
     {80, 80}},
    {"ENV 1", Side::Dark, 2, {
        {knob(56, "1 LEVEL 1"), knob(57, "1 LEVEL 2"), knob(58, "1 LEVEL 3")},
        {knob(60, "1 TIME 1"), knob(61, "1 TIME 2"), knob(62, "1 TIME 3")}},
     {80, 80}},
    {"ENV 1B", Side::Dark, 2, {
        {knob(63, "1 TIME 4"), list(66, "1 MODE"), knob(59, "1 VELOCITY")},
        {knob(64, "1 VEL ATTACK"), knob(65, "1 KEY DECAY"), none()}},
     {80, 80}},
    {"ENV 2", Side::Dark, 2, {
        {knob(67, "2 LEVEL 1"), knob(68, "2 LEVEL 2"), knob(69, "2 LEVEL 3")},
        {knob(71, "2 TIME 1"), knob(72, "2 TIME 2"), knob(73, "2 TIME 3")}},
     {80, 80}},
    {"ENV 2B", Side::Dark, 2, {
        {knob(74, "2 TIME 4"), list(77, "2 MODE"), knob(70, "2 VELOCITY")},
        {knob(75, "2 VEL ATTACK"), knob(76, "2 KEY DECAY"), none()}},
     {80, 80}},
    {"ENV 3", Side::Dark, 2, {
        {knob(78, "3 LEVEL 1"), knob(79, "3 LEVEL 2"), knob(80, "3 LEVEL 3")},
        {knob(82, "3 TIME 1"), knob(83, "3 TIME 2"), knob(84, "3 TIME 3")}},
     {80, 80}},
    {"ENV 3B", Side::Dark, 2, {
        {knob(85, "3 TIME 4"), list(88, "3 MODE"), knob(81, "3 VELOCITY")},
        {knob(86, "3 VEL ATTACK"), knob(87, "3 KEY DECAY"), none()}},
     {80, 80}},
    {"ENV 4", Side::Dark, 3, {
        {knob(89, "4 LEVEL 1"), knob(90, "4 LEVEL 2"), knob(94, "4 TIME 2")},
        {list(99, "4 MODE"), knob(92, "4 VELOCITY"), knob(97, "4 VEL ATTACK")},
        {knob(98, "4 KEY DECAY"), none(), none()}},
     {66, 66, 66}},
    {"LFO 1-2", Side::Dark, 3, {
        {knob(100, "1 RATE"), list(101, "1 SHAPE"), list(102, "1 SYNC")},
        {toggle(103, "1 RESET"), knob(104, "1 START"), knob(105, "1 DELAY")},
        {knob(106, "1 END"), list(107, "1 SOURCE"), knob(108, "2 RATE")}},
     {66, 66, 66}},
    {"LFO 1-2B", Side::Dark, 3, {
        {list(109, "2 SHAPE"), list(110, "2 SYNC"), toggle(111, "2 RESET")},
        {knob(112, "2 START"), knob(113, "2 DELAY"), knob(114, "2 END")},
        {list(115, "2 SOURCE"), none(), none()}},
     {66, 66, 66}},
    {"LFO 3", Side::Dark, 2, {
        {knob(116, "3 RATE"), list(117, "3 SHAPE"), list(118, "3 SYNC")},
        {toggle(119, "3 RESET"), knob(120, "3 START"), knob(121, "3 DELAY")}},
     {80, 80}},
    {"LFO 3B", Side::Dark, 2, {
        {knob(122, "3 END"), list(123, "3 SOURCE"), knob(124, "1 HUMAN")},
        {knob(125, "2 HUMAN"), knob(126, "3 HUMAN"), none()}},
     {80, 80}},
    {"FX", Side::Dark, 3, {
        {knob(127, "CHORUS"), knob(128, "CHORUS RATE"), knob(129, "CHORUS DEPTH")},
        {knob(130, "WIDTH"), knob(131, "DELAY"), list(132, "DELAY TIME")},
        {knob(133, "DELAY REPEAT"), knob(134, "DELAY TONE"), knob(136, "REVERB SIZE")}},
     {66, 66, 66}},
    {"FX 2", Side::Dark, 2, {
        {knob(137, "REVERB DAMP"), knob(138, "REVERB MOD"), knob(139, "DRIVE")},
        {knob(140, "LOW"), knob(141, "HIGH"), none()}},
     {80, 80}},
    {"PLAY", Side::Dark, 3, {
        {list(142, "VOICES"), knob(143, "GLIDE"), list(144, "BEND")},
        {list(145, "OCTAVE"), knob(146, "WHEEL VIBRATO"), knob(147, "SPREAD")},
        {toggle(148, "ENV RESTART"), toggle(149, "PHASE RESET"), none()}},
     {66, 66, 46}}};
constexpr Spec panel {&theme, pages, 25, 150, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

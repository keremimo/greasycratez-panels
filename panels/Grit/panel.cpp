// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Grit, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(61, 63, 67), rgb(36, 38, 41), rgb(255, 255, 255), rgb(193, 194, 195), rgb(208, 91, 87), rgb(16, 16, 18)},
    {rgb(61, 63, 67), rgb(36, 38, 41), rgb(255, 255, 255), rgb(193, 194, 195), rgb(208, 91, 87), rgb(16, 16, 18)},
    {rgb(61, 29, 34), rgb(31, 15, 17), rgb(17, 8, 9), rgb(212, 205, 206), rgb(189, 178, 180), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(200, 64, 60)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
constexpr Files files {157, 164, 7, 156, 155, 152, 153, 154, 3};
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 67, 68, 69, 70, at); }
void env1(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 86, 87, 88, 89, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(61, "CUTOFF"), knob(62, "RESONANCE"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"FILES", Side::Files, 1, {
        {knob(179, "BANK"), none(), none()}},
     {62}, -1, nullptr, 138, nullptr, false, -1, 0, &files},
    {"MAIN", Side::Dark, 3, {
        {list(23, "MACHINE"), list(174, "OPEN LIST"), list(59, "FILTER TYPE")},
        {toggle(2, "SAMPLE -"), toggle(3, "SAMPLE +"), list(60, "FILTER MODE")},
        {knob(12, "START"), knob(13, "END"), knob(24, "SAMPLE RATE")}},
     {66, 66, 66}},
    {"MAIN 2", Side::Dark, 2, {
        {list(25, "BITS"), knob(63, "ENV AMOUNT"), knob(66, "FILTER DRIVE")},
        {knob(115, "DRIVE"), knob(118, "CRUSH RATE"), knob(123, "GLOBAL")}},
     {80, 80}},
    {"MAIN 3", Side::Dark, 2, {
        {knob(121, "LOSS"), knob(71, "AMP ATTACK"), knob(74, "AMP RELEASE")},
        {knob(135, "WOW"), none(), none()}},
     {80, 80}},
    {"SETUP", Side::Dark, 3, {
        {list(6, "VOICE MODE"), list(5, "POLYPHONY"), knob(7, "GLIDE")},
        {knob(8, "BEND RANGE"), knob(9, "TRANSPOSE"), knob(10, "MASTER TUNE")},
        {knob(137, "STEREO WIDTH"), none(), none()}},
     {66, 66, 66}},
    {"SAMPLE", Side::Dark, 2, {
        {toggle(4, "RESCAN"), list(14, "LOOP"), toggle(17, "REVERSE")},
        {toggle(18, "ONE SHOT"), toggle(22, "KEY TRACK"), knob(11, "SAMPLE LEVEL")}},
     {80, 80}},
    {"SAMPLE 2", Side::Dark, 2, {
        {knob(15, "LOOP START"), knob(16, "LOOP X-FADE"), knob(19, "ROOT KEY")},
        {knob(20, "SAMPLE COARSE"), knob(21, "SAMPLE FINE"), none()}},
     {80, 80}},
    {"EDIT", Side::Dark, 3, {
        {toggle(142, "TRIM"), toggle(143, "CUT"), toggle(144, "SILENCE")},
        {toggle(146, "REVERSE"), toggle(145, "NORMALIZE"), toggle(147, "FADE IN")},
        {toggle(148, "FADE OUT"), toggle(149, "APPLY GAIN"), toggle(150, "UNDO")}},
     {46, 46, 46}},
    {"EDIT 2", Side::Dark, 2, {
        {toggle(141, "ZERO SNAP"), list(138, "EDIT ZOOM"), knob(139, "FADE LENGTH")},
        {knob(140, "EDIT GAIN"), none(), none()}},
     {80, 80}},
    {"LOAD", Side::Dark, 1, {
        {toggle(178, "DELETE FILE"), knob(151, "BROWSE"), none()}},
     {90}},
    {"MACHINE", Side::Dark, 2, {
        {list(26, "MACHINE ROUTE"), toggle(27, "OUTPUT FILTER"), knob(175, "RECORD GAIN")},
        {list(176, "RECORD SPEED"), list(177, "SP OUTPUT"), none()}},
     {80, 80}},
    {"INPUT", Side::Dark, 2, {
        {toggle(50, "RECORD"), choice(49, "INPUT ROUTE", "Voices", "Direct"), knob(48, "INPUT LEVEL")},
        {knob(51, "REC THRESHOLD"), none(), none()}},
     {80, 80}},
    {"OSC+WAVE", Side::Dark, 2, {
        {list(29, "OSC WAVE"), list(35, "WAVETABLE"), knob(28, "OSC LEVEL")},
        {knob(30, "OSC SHAPE"), knob(31, "OSC COARSE"), knob(32, "OSC FINE")}},
     {80, 80}},
    {"OSC+WAVE 2", Side::Dark, 2, {
        {knob(33, "SUB LEVEL"), knob(34, "WAVE LEVEL"), knob(36, "WAVE POSITION")},
        {knob(37, "WAVE COARSE"), knob(38, "WAVE FINE"), none()}},
     {80, 80}},
    {"MORPH", Side::Dark, 1, {
        {list(172, "MORPH MODE"), list(173, "MORPH WITH"), knob(171, "MORPH")}},
     {90}},
    {"ADDITIVE", Side::Dark, 3, {
        {list(40, "SPECTRUM"), knob(39, "ADD LEVEL"), knob(41, "PARTIALS")},
        {knob(42, "TILT"), knob(43, "ODD / EVEN"), knob(44, "STRETCH")},
        {knob(45, "PARTIAL DECAY"), knob(46, "ADD COARSE"), knob(47, "ADD FINE")}},
     {66, 66, 66}},
    {"RESONATOR", Side::Dark, 3, {
        {choice(53, "RES MODEL", "String", "Modal"), toggle(58, "RES KEY TRACK"), knob(52, "RES MIX")},
        {knob(54, "RES TUNE"), knob(55, "STRUCTURE"), knob(56, "BRIGHTNESS")},
        {knob(57, "RES DECAY"), none(), none()}},
     {66, 66, 66}},
    {"FILTER", Side::Dark, 2, {
        {knob(67, "FILTER ATTACK"), knob(68, "FILTER DECAY"), knob(69, "FLT SUSTAIN")},
        {knob(70, "FILTER REL"), knob(64, "KEY FOLLOW"), knob(65, "VEL > CUTOFF")}},
     {66, 66}, -1, env0, 64},
    {"AMP", Side::Dark, 2, {
        {knob(72, "AMP DECAY"), knob(73, "AMP SUSTAIN"), knob(75, "VEL > AMP")},
        {knob(76, "PAN"), knob(77, "VOICE SPREAD"), none()}},
     {80, 80}},
    {"LFO+ENV", Side::Dark, 3, {
        {list(79, "1 SHAPE"), toggle(81, "1 KEY SYNC"), list(83, "2 SHAPE")},
        {toggle(85, "2 KEY SYNC"), knob(78, "1 RATE"), knob(80, "1 FADE")},
        {knob(82, "2 RATE"), knob(84, "2 FADE"), none()}},
     {66, 66, 66}},
    {"LFO+ENV 2", Side::Dark, 2, {
        {knob(86, "ATTACK"), knob(87, "DECAY"), knob(88, "SUSTAIN")},
        {knob(89, "RELEASE"), none(), none()}},
     {66, 66}, -1, env1, 64},
    {"MODS 1-4", Side::Dark, 2, {
        {list(90, "1 SOURCE"), list(93, "2 SOURCE"), list(96, "3 SOURCE")},
        {list(99, "4 SOURCE"), list(91, "1 DEST"), list(94, "2 DEST")}},
     {80, 80}},
    {"MODS 1-4B", Side::Dark, 2, {
        {list(97, "3 DEST"), list(100, "4 DEST"), knob(92, "1 AMOUNT")},
        {knob(95, "2 AMOUNT"), knob(98, "3 AMOUNT"), knob(101, "4 AMOUNT")}},
     {80, 80}},
    {"MODS 5-8", Side::Dark, 2, {
        {list(102, "5 SOURCE"), list(105, "6 SOURCE"), list(108, "7 SOURCE")},
        {list(111, "8 SOURCE"), list(103, "5 DEST"), list(106, "6 DEST")}},
     {80, 80}},
    {"MODS 5-8B", Side::Dark, 2, {
        {list(109, "7 DEST"), list(112, "8 DEST"), knob(104, "5 AMOUNT")},
        {knob(107, "6 AMOUNT"), knob(110, "7 AMOUNT"), knob(113, "8 AMOUNT")}},
     {80, 80}},
    {"CRUSH", Side::Dark, 2, {
        {list(114, "DRIVE TYPE"), knob(116, "DRIVE TONE"), list(117, "CRUSH BITS")},
        {knob(119, "CRUSH JITTER"), knob(120, "CRUSH MIX"), none()}},
     {80, 80}},
    {"LOSSY", Side::Dark, 2, {
        {list(129, "LOSS MODE"), list(130, "PACKETS"), list(131, "FILTER SLOPE")},
        {list(132, "FREEZE"), knob(122, "SPEED"), knob(124, "VERB")}},
     {80, 80}},
    {"LOSSY 2", Side::Dark, 2, {
        {knob(125, "FREQ"), knob(126, "FILTER"), knob(127, "GATE")},
        {knob(128, "VERB DECAY"), none(), none()}},
     {80, 80}},
    {"VINYL", Side::Dark, 1, {
        {knob(133, "VINYL COMP"), knob(134, "VINYL NOISE"), knob(136, "FLUTTER")}},
     {90}},
    {"FILES 2", Side::Dark, 1, {
        {knob(1, "SAMPLE"), none(), none()}},
     {90}}};
constexpr Spec panel {&theme, pages, 31, 180, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

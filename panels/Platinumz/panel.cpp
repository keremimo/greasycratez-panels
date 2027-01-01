// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Platinumz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(205, 204, 200), rgb(157, 156, 153), rgb(16, 16, 18), rgb(52, 52, 53), rgb(74, 81, 156), rgb(255, 255, 255)},
    {rgb(205, 204, 200), rgb(157, 156, 153), rgb(16, 16, 18), rgb(52, 52, 53), rgb(74, 81, 156), rgb(255, 255, 255)},
    {rgb(113, 80, 82), rgb(57, 40, 42), rgb(31, 22, 23), rgb(224, 216, 217), rgb(207, 196, 196), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(95, 104, 205)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 24, 25, 26, 27, at); }
void env1(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 28, 29, 30, 31, at); }
void env2(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 51, 52, 53, 54, at); }
void env3(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 55, 56, 57, 58, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(96, "RT CUTOFF"), knob(91, "REVERB SEND"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PLATINUMZ", Side::Dark, 3, {
        {knob(1, "PROGRAM"), knob(104, "TRANSPOSE"), knob(100, "RIBBON")},
        {toggle(144, "ARPEGGIATOR"), list(146, "A PATTERN"), toggle(102, "SW1 OCT UP")},
        {toggle(103, "SW2 OSC2 OFF"), knob(97, "RT RESONANCE"), knob(98, "RT EG INT")}},
     {66, 66, 66}},
    {"PLATINUMZ 2", Side::Dark, 3, {
        {knob(99, "RT RELEASE"), knob(87, "MOD SEND"), knob(11, "OSC1 LEVEL")},
        {knob(38, "OSC2 LEVEL"), list(2, "CATEGORY"), list(8, "OSC1 WAVE")},
        {list(9, "OSC1 HI WAVE"), list(35, "OSC2 WAVE"), list(36, "OSC2 HI WAVE")}},
     {66, 66, 66}},
    {"OSC 1", Side::Dark, 3, {
        {knob(10, "VEL SWITCH"), list(12, "OCTAVE"), knob(13, "SEMI")},
        {knob(14, "FINE"), knob(16, "PAN"), knob(15, "DELAY")},
        {knob(32, "VEL>LEVEL"), knob(33, "PITCH EG"), knob(34, "PITCH TIME")}},
     {66, 66, 66}},
    {"OSC 1B", Side::Dark, 2, {
        {list(5, "VOICE MODE"), knob(6, "GLIDE"), list(7, "BEND RANGE")},
        {knob(3, "PROG LEVEL"), none(), none()}},
     {80, 80}},
    {"OSC 2", Side::Dark, 3, {
        {knob(37, "VEL SWITCH"), list(39, "OCTAVE"), knob(40, "SEMI")},
        {knob(41, "FINE"), knob(43, "PAN"), knob(42, "DELAY")},
        {knob(59, "VEL>LEVEL"), knob(60, "PITCH EG"), knob(61, "PITCH TIME")}},
     {66, 66, 66}},
    {"LFO", Side::Dark, 3, {
        {knob(62, "VIB RATE"), knob(65, "VIB DEPTH"), knob(64, "VIB DELAY")},
        {list(63, "VIB SHAPE"), knob(66, "WHEEL VIB"), knob(73, "PRESS>FILTER")},
        {list(4, "OCTAVE"), knob(67, "LFO2 RATE"), list(68, "LFO2 SHAPE")}},
     {66, 66, 66}},
    {"LFO 2", Side::Dark, 2, {
        {list(69, "LFO2 SYNC"), knob(70, "LFO2>FILTER"), knob(71, "LFO2>LEVEL")},
        {knob(72, "LFO2>PAN"), none(), none()}},
     {80, 80}},
    {"FILTER 1", Side::Dark, 2, {
        {knob(18, "CUTOFF"), knob(19, "RESO"), knob(21, "EG AMOUNT")},
        {list(17, "FILTER"), none(), none()}},
     {80, 80}},
    {"FILTER 1B", Side::Dark, 2, {
        {knob(24, "F ATTACK"), knob(25, "F DECAY"), knob(26, "F SUSTAIN")},
        {knob(27, "F RELEASE"), none(), none()}},
     {66, 66}, -1, env0, 64},
    {"FILTER 1C", Side::Dark, 3, {
        {knob(28, "ATTACK"), knob(29, "DECAY"), knob(30, "SUSTAIN")},
        {knob(31, "RELEASE"), knob(20, "LOW CUT"), knob(22, "KEY TRACK")},
        {knob(23, "VEL>FILTER"), none(), none()}},
     {48, 48, 48}, -1, env1, 64},
    {"FILTER 2", Side::Dark, 2, {
        {knob(45, "CUTOFF"), knob(46, "RESO"), knob(48, "EG AMOUNT")},
        {list(44, "FILTER"), none(), none()}},
     {80, 80}},
    {"FILTER 2B", Side::Dark, 2, {
        {knob(51, "F ATTACK"), knob(52, "F DECAY"), knob(53, "F SUSTAIN")},
        {knob(54, "F RELEASE"), none(), none()}},
     {66, 66}, -1, env2, 64},
    {"FILTER 2C", Side::Dark, 3, {
        {knob(55, "ATTACK"), knob(56, "DECAY"), knob(57, "SUSTAIN")},
        {knob(58, "RELEASE"), knob(47, "LOW CUT"), knob(49, "KEY TRACK")},
        {knob(50, "VEL>FILTER"), none(), none()}},
     {48, 48, 48}, -1, env3, 64},
    {"COMBI", Side::Dark, 3, {
        {knob(106, "P1 LEVEL"), knob(107, "P1 PAN"), choice(112, "P1 ARP", "Off", "A", "B")},
        {knob(114, "P2 PROGRAM"), knob(115, "P2 LEVEL"), knob(116, "P2 PAN")},
        {choice(122, "P2 ARP", "Off", "A", "B"), knob(124, "P3 PROGRAM"), knob(125, "P3 LEVEL")}},
     {66, 66, 66}},
    {"COMBI 2", Side::Dark, 2, {
        {knob(126, "P3 PAN"), choice(132, "P3 ARP", "Off", "A", "B"), knob(134, "P4 PROGRAM")},
        {knob(135, "P4 LEVEL"), knob(136, "P4 PAN"), choice(142, "P4 ARP", "Off", "A", "B")}},
     {80, 80}},
    {"RANGES", Side::Dark, 3, {
        {knob(108, "P1 KEY LOW"), knob(109, "P1 KEY HIGH"), knob(110, "P1 VEL LOW")},
        {knob(111, "P1 VEL HIGH"), knob(118, "P2 KEY LOW"), knob(119, "P2 KEY HIGH")},
        {knob(120, "P2 VEL LOW"), knob(121, "P2 VEL HIGH"), knob(128, "P3 KEY LOW")}},
     {66, 66, 66}},
    {"RANGES 2", Side::Dark, 3, {
        {knob(129, "P3 KEY HIGH"), knob(130, "P3 VEL LOW"), knob(131, "P3 VEL HIGH")},
        {knob(138, "P4 KEY LOW"), knob(139, "P4 KEY HIGH"), knob(140, "P4 VEL LOW")},
        {knob(141, "P4 VEL HIGH"), none(), none()}},
     {66, 66, 66}},
    {"ROUTING", Side::Dark, 3, {
        {choice(113, "P1 OUTPUT", "Effects", "Dry"), knob(117, "P2 TRANSPOSE"), choice(123, "P2 OUTPUT", "Effects", "Dry")},
        {knob(127, "P3 TRANSPOSE"), choice(133, "P3 OUTPUT", "Effects", "Dry"), knob(137, "P4 TRANSPOSE")},
        {choice(143, "P4 OUTPUT", "Effects", "Dry"), none(), none()}},
     {66, 66, 66}},
    {"ARP", Side::Dark, 2, {
        {list(147, "A SPEED"), knob(148, "A GATE"), list(150, "A OCTAVES")},
        {knob(149, "A VELOCITY"), knob(151, "A SWING"), toggle(145, "ARP LATCH")}},
     {80, 80}},
    {"ARP 2", Side::Dark, 2, {
        {list(152, "PATTERN"), list(153, "SPEED"), knob(154, "GATE")},
        {list(156, "OCTAVES"), knob(155, "VELOCITY"), knob(157, "SWING")}},
     {80, 80}},
    {"INSERTS", Side::Dark, 2, {
        {list(74, "INSERT1 TYPE"), knob(75, "INSERT1 TIME"), knob(76, "INSERT1 TONE")},
        {knob(77, "INSERT1 DEPTH"), list(79, "INSERT2 TYPE"), knob(80, "INSERT2 TIME")}},
     {80, 80}},
    {"INSERTS 2", Side::Dark, 2, {
        {knob(81, "INSERT2 TONE"), knob(82, "INSERT2 DEPTH"), knob(78, "INSERT1 MIX")},
        {knob(83, "INSERT2 MIX"), none(), none()}},
     {80, 80}},
    {"MASTER", Side::Dark, 2, {
        {list(84, "MASTER MOD"), knob(85, "MOD TIME"), knob(86, "MOD DEPTH")},
        {list(88, "REVERB TYPE"), knob(89, "REVERB TIME"), knob(90, "REVERB TONE")}},
     {80, 80}},
    {"MASTER 2", Side::Dark, 2, {
        {knob(92, "EQ LOW"), knob(93, "EQ MID"), knob(94, "EQ MID FREQ")},
        {knob(95, "EQ HIGH"), knob(105, "MASTER TUNE"), list(101, "RIBBON TO")}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 25, 158, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

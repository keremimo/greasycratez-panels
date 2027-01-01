// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Palettz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(93, 92, 92), rgb(63, 62, 62), rgb(255, 255, 255), rgb(216, 216, 216), rgb(236, 150, 33), rgb(16, 16, 18)},
    {rgb(93, 92, 92), rgb(63, 62, 62), rgb(255, 255, 255), rgb(216, 216, 216), rgb(236, 150, 33), rgb(16, 16, 18)},
    {rgb(73, 39, 44), rgb(37, 20, 22), rgb(20, 11, 12), rgb(215, 207, 209), rgb(193, 182, 183), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(236, 150, 33)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(15, "A RESO"), knob(29, "A LEVEL"), knob(0, "LEVEL")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PALETTE", Side::Dark, 3, {
        {knob(51, "B LEVEL"), knob(73, "C LEVEL"), knob(95, "D LEVEL")},
        {knob(14, "A CUT"), knob(36, "B CUT"), knob(58, "C CUT")},
        {knob(80, "D CUT"), knob(37, "B RESO"), knob(59, "C RESO")}},
     {66, 66, 66}},
    {"PALETTE 2", Side::Dark, 3, {
        {knob(81, "D RESO"), knob(22, "A ATK"), knob(44, "B ATK")},
        {knob(66, "C ATK"), knob(88, "D ATK"), toggle(8, "A ON")},
        {toggle(30, "B ON"), toggle(52, "C ON"), toggle(74, "D ON")}},
     {66, 66, 46}},
    {"OSC", Side::Dark, 3, {
        {knob(9, "A WAVE"), knob(10, "A COARSE"), knob(11, "A FINE")},
        {knob(13, "A CHOP"), knob(31, "B WAVE"), knob(32, "B COARSE")},
        {knob(33, "B FINE"), knob(35, "B CHOP"), knob(53, "C WAVE")}},
     {66, 66, 66}},
    {"OSC 2", Side::Dark, 3, {
        {knob(54, "C COARSE"), knob(55, "C FINE"), knob(57, "C CHOP")},
        {knob(75, "D WAVE"), knob(76, "D COARSE"), knob(77, "D FINE")},
        {knob(79, "D CHOP"), none(), none()}},
     {66, 66, 66}},
    {"FILTER", Side::Dark, 3, {
        {knob(17, "A F.ENV"), choice(16, "A MODE", "HPF", "BPF", "LPF"), knob(39, "B F.ENV")},
        {choice(38, "B MODE", "HPF", "BPF", "LPF"), knob(61, "C F.ENV"), choice(60, "C MODE", "HPF", "BPF", "LPF")},
        {knob(83, "D F.ENV"), choice(82, "D MODE", "HPF", "BPF", "LPF"), none()}},
     {66, 66, 66}},
    {"FILTER ENV", Side::Dark, 3, {
        {knob(18, "A F.ATK"), knob(19, "A F.DEC"), knob(20, "A F.SUS")},
        {knob(21, "A F.REL"), knob(40, "B F.ATK"), knob(41, "B F.DEC")},
        {knob(42, "B F.SUS"), knob(43, "B F.REL"), knob(62, "C F.ATK")}},
     {66, 66, 66}},
    {"FILTER ENV 2", Side::Dark, 3, {
        {knob(63, "C F.DEC"), knob(64, "C F.SUS"), knob(65, "C F.REL")},
        {knob(84, "D F.ATK"), knob(85, "D F.DEC"), knob(86, "D F.SUS")},
        {knob(87, "D F.REL"), none(), none()}},
     {66, 66, 66}},
    {"AMP", Side::Dark, 2, {
        {knob(26, "A PAN"), knob(27, "A LFO"), knob(28, "A VIB")},
        {knob(48, "B PAN"), knob(49, "B LFO"), knob(50, "B VIB")}},
     {80, 80}},
    {"AMP 2", Side::Dark, 2, {
        {knob(70, "C PAN"), knob(71, "C LFO"), knob(72, "C VIB")},
        {knob(92, "D PAN"), knob(93, "D LFO"), knob(94, "D VIB")}},
     {80, 80}},
    {"AMP ENV", Side::Dark, 2, {
        {knob(23, "A DEC"), knob(24, "A SUS"), knob(25, "A REL")},
        {knob(45, "B DEC"), knob(46, "B SUS"), knob(47, "B REL")}},
     {80, 80}},
    {"AMP ENV 2", Side::Dark, 2, {
        {knob(67, "C DEC"), knob(68, "C SUS"), knob(69, "C REL")},
        {knob(89, "D DEC"), knob(90, "D SUS"), knob(91, "D REL")}},
     {80, 80}},
    {"FX", Side::Dark, 3, {
        {knob(96, "CHO RATE"), knob(97, "CHO DEPTH"), knob(98, "CHO FEED")},
        {knob(99, "CHO LEVEL"), knob(100, "DLY TIME"), knob(101, "DLY FEED")},
        {knob(102, "DLY TONE"), knob(103, "DLY LEVEL"), knob(105, "REV TIME")}},
     {66, 66, 66}},
    {"FX 2", Side::Dark, 3, {
        {knob(106, "REV DAMP"), knob(107, "REV LEVEL"), list(104, "REV TYPE")},
        {knob(108, "EQ LOW"), knob(109, "EQ MID"), knob(110, "EQ HIGH")},
        {knob(111, "WIDTH"), none(), none()}},
     {66, 66, 66}},
    {"SETUP", Side::Dark, 2, {
        {list(2, "OCTAVE"), knob(3, "PORTA"), list(1, "KEY")},
        {toggle(4, "PORTA ON"), list(5, "BEND UP"), knob(6, "BEND DN")}},
     {80, 80}},
    {"SETUP 2", Side::Dark, 2, {
        {knob(7, "TUNE"), list(12, "A GAIN"), list(34, "B GAIN")},
        {list(56, "C GAIN"), list(78, "D GAIN"), none()}},
     {80, 80}},
    {"BENT", Side::Board, 3, {
        {knob(112, "CLOCK"), knob(113, "BITS"), knob(114, "ADDR")},
        {knob(115, "LEAK"), knob(116, "XMOD"), knob(117, "STARVE")},
        {list(118, "DAC"), toggle(119, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 17, 120, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

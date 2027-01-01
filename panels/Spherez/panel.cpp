// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Spherez, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(32, 32, 34), rgb(12, 12, 13), rgb(255, 255, 255), rgb(185, 185, 186), rgb(197, 156, 84), rgb(16, 16, 18)},
    {rgb(32, 32, 34), rgb(12, 12, 13), rgb(255, 255, 255), rgb(185, 185, 186), rgb(197, 156, 84), rgb(16, 16, 18)},
    {rgb(50, 17, 22), rgb(25, 9, 11), rgb(14, 5, 6), rgb(210, 203, 204), rgb(185, 174, 176), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(197, 156, 84)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(26, "SPACE"), knob(1, "BROWSE"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"SPHERE", Side::Dark, 3, {
        {knob(2, "DEPTH"), knob(3, "LATITUDE"), knob(4, "LONGITUDE")},
        {list(5, "SPHERE"), list(6, "WT SPREAD"), knob(7, "DISPERSE")},
        {list(8, "PATTERN"), list(10, "SPREAD"), list(11, "OCTAVE")}},
     {66, 66, 66}},
    {"SPHERE 2", Side::Dark, 3, {
        {list(12, "SCALE"), list(15, "MIDI MODE"), knob(25, "LOW PASS")},
        {knob(27, "SPACE SIZE"), toggle(32, "A ON"), knob(28, "A LEVEL")},
        {toggle(50, "B ON"), knob(46, "B LEVEL"), toggle(68, "C ON")}},
     {66, 66, 66}},
    {"SPHERE 3", Side::Dark, 2, {
        {knob(64, "C LEVEL"), toggle(86, "D ON"), knob(82, "D LEVEL")},
        {toggle(104, "E ON"), knob(100, "E LEVEL"), toggle(122, "F ON")}},
     {80, 80}},
    {"SPHERE 4", Side::Dark, 3, {
        {knob(118, "F LEVEL"), knob(147, "A LIGHT X"), knob(148, "A LIGHT Y")},
        {knob(149, "B LIGHT X"), knob(150, "B LIGHT Y"), knob(151, "C LIGHT X")},
        {knob(152, "C LIGHT Y"), knob(153, "D LIGHT X"), knob(154, "D LIGHT Y")}},
     {66, 66, 66}},
    {"SPHERE 5", Side::Dark, 2, {
        {knob(155, "E LIGHT X"), knob(156, "E LIGHT Y"), knob(157, "F LIGHT X")},
        {knob(158, "F LIGHT Y"), toggle(9, "RESET NAV"), none()}},
     {80, 80}},
    {"VOICES A B", Side::Dark, 2, {
        {knob(29, "PAN"), knob(30, "TRANSPOSE"), knob(31, "FINE")},
        {knob(34, "DEPTH+"), knob(35, "LAT+"), knob(36, "LONG+")}},
     {80, 80}},
    {"VOICES A B 2", Side::Dark, 2, {
        {knob(47, "PAN"), knob(48, "TRANSPOSE"), knob(49, "FINE")},
        {knob(52, "DEPTH+"), knob(53, "LAT+"), knob(54, "LONG+")}},
     {80, 80}},
    {"VOICES C D", Side::Dark, 2, {
        {knob(65, "PAN"), knob(66, "TRANSPOSE"), knob(67, "FINE")},
        {knob(70, "DEPTH+"), knob(71, "LAT+"), knob(72, "LONG+")}},
     {80, 80}},
    {"VOICES C D 2", Side::Dark, 2, {
        {knob(83, "PAN"), knob(84, "TRANSPOSE"), knob(85, "FINE")},
        {knob(88, "DEPTH+"), knob(89, "LAT+"), knob(90, "LONG+")}},
     {80, 80}},
    {"VOICES E F", Side::Dark, 2, {
        {knob(101, "PAN"), knob(102, "TRANSPOSE"), knob(103, "FINE")},
        {knob(106, "DEPTH+"), knob(107, "LAT+"), knob(108, "LONG+")}},
     {80, 80}},
    {"VOICES E F 2", Side::Dark, 2, {
        {knob(119, "PAN"), knob(120, "TRANSPOSE"), knob(121, "FINE")},
        {knob(124, "DEPTH+"), knob(125, "LAT+"), knob(126, "LONG+")}},
     {80, 80}},
    {"LOCK AND VCA", Side::Dark, 2, {
        {toggle(33, "A LOCK"), toggle(51, "B LOCK"), toggle(69, "C LOCK")},
        {toggle(87, "D LOCK"), toggle(105, "E LOCK"), toggle(123, "F LOCK")}},
     {60, 60}},
    {"LOCK AND VCA 2", Side::Dark, 2, {
        {toggle(42, "A LFO VCA"), toggle(60, "B LFO VCA"), toggle(78, "C LFO VCA")},
        {toggle(96, "D LFO VCA"), toggle(114, "E LFO VCA"), toggle(132, "F LFO VCA")}},
     {60, 60}},
    {"MOVE A B", Side::Dark, 3, {
        {list(37, "A RATIO"), list(39, "A SHAPE"), knob(40, "A PHASE")},
        {knob(45, "A AMOUNT"), list(44, "A LFO TO"), list(43, "A MODE")},
        {list(41, "A TYPE"), knob(38, "A TRIM"), list(55, "B RATIO")}},
     {66, 66, 66}},
    {"MOVE A B 2", Side::Dark, 3, {
        {list(57, "SHAPE"), knob(58, "PHASE"), knob(63, "AMOUNT")},
        {list(62, "LFO TO"), list(61, "MODE"), list(59, "TYPE")},
        {knob(56, "TRIM"), none(), none()}},
     {66, 66, 66}},
    {"MOVE C D", Side::Dark, 3, {
        {list(73, "C RATIO"), list(75, "C SHAPE"), knob(76, "C PHASE")},
        {knob(81, "C AMOUNT"), list(80, "C LFO TO"), list(79, "C MODE")},
        {list(77, "C TYPE"), knob(74, "C TRIM"), list(91, "D RATIO")}},
     {66, 66, 66}},
    {"MOVE C D 2", Side::Dark, 3, {
        {list(93, "SHAPE"), knob(94, "PHASE"), knob(99, "AMOUNT")},
        {list(98, "LFO TO"), list(97, "MODE"), list(95, "TYPE")},
        {knob(92, "TRIM"), none(), none()}},
     {66, 66, 66}},
    {"MOVE E F", Side::Dark, 3, {
        {list(109, "E RATIO"), list(111, "E SHAPE"), knob(112, "E PHASE")},
        {knob(117, "E AMOUNT"), list(116, "E LFO TO"), list(115, "E MODE")},
        {list(113, "E TYPE"), knob(110, "E TRIM"), list(127, "F RATIO")}},
     {66, 66, 66}},
    {"MOVE E F 2", Side::Dark, 3, {
        {list(129, "SHAPE"), knob(130, "PHASE"), knob(135, "AMOUNT")},
        {list(134, "LFO TO"), list(133, "MODE"), list(131, "TYPE")},
        {knob(128, "TRIM"), none(), none()}},
     {66, 66, 66}},
    {"MOVE ALL", Side::Dark, 2, {
        {knob(20, "FREE RATE"), list(21, "ALL RATIO"), knob(22, "SHAPE SHIFT")},
        {list(23, "PHASE SET"), choice(19, "LFO CLOCK", "MPC Tempo", "Free"), toggle(24, "LFO SYNC")}},
     {80, 80}},
    {"CHORD", Side::Dark, 2, {
        {knob(14, "TRANSPOSE"), list(13, "DETUNE"), knob(16, "GLIDE")},
        {knob(17, "ATTACK"), knob(18, "RELEASE"), none()}},
     {80, 80}},
    {"OWN WAVES", Side::Dark, 2, {
        {knob(136, "WAVE FILE"), knob(138, "CUT SPREAD"), knob(139, "CUT SHIFT")},
        {knob(140, "CUT STRETCH"), knob(141, "FOLD"), list(142, "BITS")}},
     {80, 80}},
    {"OWN WAVES 2", Side::Dark, 2, {
        {knob(143, "METAL"), knob(144, "HARMONICS"), knob(145, "CUT GAIN")},
        {knob(146, "SEAM"), toggle(137, "RESCAN"), none()}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 24, 159, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

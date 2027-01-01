// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Shortz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(55, 88, 74), rgb(31, 58, 47), rgb(255, 255, 255), rgb(191, 200, 196), rgb(193, 142, 94), rgb(16, 16, 18)},
    {rgb(55, 88, 74), rgb(31, 58, 47), rgb(255, 255, 255), rgb(191, 200, 196), rgb(193, 142, 94), rgb(16, 16, 18)},
    {rgb(58, 38, 37), rgb(30, 19, 19), rgb(16, 10, 10), rgb(212, 207, 207), rgb(188, 181, 181), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(171, 103, 38)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 126, 127, 128, 129, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(122, "CUTOFF"), knob(123, "RESONANCE"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"SHORTZ", Side::Dark, 3, {
        {knob(1, "DAMAGE"), knob(20, "CLOCK"), knob(44, "STARVE")},
        {knob(52, "TAP"), list(2, "A CHIP"), knob(5, "A KNOB 1")},
        {knob(6, "A KNOB 2"), list(7, "B CHIP"), knob(10, "B KNOB 1")}},
     {66, 66, 66}},
    {"SHORTZ 2", Side::Dark, 3, {
        {knob(11, "B KNOB 2"), list(12, "MIX MODE"), knob(58, "CONTACT X")},
        {knob(59, "CONTACT Y"), knob(60, "CONTACT DEPTH"), toggle(62, "ZAP")},
        {toggle(63, "HEAL"), toggle(64, "RESET"), toggle(65, "UNDO")}},
     {66, 66, 46}},
    {"SHORTZ 3", Side::Dark, 2, {
        {toggle(61, "HOLD CONTACT"), toggle(66, "LOCK CLOCK"), toggle(67, "LOCK LINES")},
        {toggle(68, "LOCK MEMORY"), toggle(69, "LOCK POWER"), toggle(70, "LOCK PATCH")}},
     {60, 60}},
    {"CHIPS", Side::Dark, 3, {
        {knob(3, "A TUNE"), knob(8, "B TUNE"), knob(4, "A LEVEL")},
        {knob(9, "B LEVEL"), knob(13, "MIX AMOUNT"), list(14, "VOICES")},
        {knob(15, "GLIDE"), knob(16, "BEND RANGE"), knob(17, "SEED")}},
     {66, 66, 66}},
    {"BENDS 1", Side::Dark, 3, {
        {toggle(19, "CLOCK ON"), toggle(21, "DRIFT ON"), knob(22, "DRIFT")},
        {toggle(23, "ADDRESS ON"), knob(24, "ADDRESS"), toggle(25, "DATA ON")},
        {knob(26, "DATA"), toggle(27, "LADDER ON"), knob(28, "LADDER")}},
     {66, 66, 66}},
    {"BENDS 1B", Side::Dark, 2, {
        {toggle(29, "CHIP SEL ON"), knob(30, "CHIP SEL"), toggle(31, "SYNC SHORT ON")},
        {knob(32, "SYNC SHORT"), toggle(33, "NOISE TAPS ON"), knob(34, "NOISE TAPS")}},
     {80, 80}},
    {"BENDS 2", Side::Dark, 3, {
        {toggle(35, "LOOP ON"), knob(36, "LOOP"), toggle(37, "REFRESH ON")},
        {knob(38, "REFRESH"), toggle(39, "ROT ON"), knob(40, "ROT")},
        {toggle(41, "CRASH ON"), knob(42, "CRASH"), toggle(43, "STARVE ON")}},
     {66, 66, 66}},
    {"BENDS 2B", Side::Dark, 2, {
        {toggle(45, "HUM ON"), knob(46, "HUM"), toggle(47, "ENV STICK ON")},
        {knob(48, "ENV STICK"), toggle(49, "SCRAMBLE ON"), knob(50, "SCRAMBLE")}},
     {80, 80}},
    {"BENDS 3", Side::Dark, 2, {
        {toggle(51, "TAP ON"), list(56, "TAP TO"), toggle(18, "IN TUNE")},
        {list(53, "ADDR MODE"), list(54, "DATA MODE"), knob(55, "LOOP START")}},
     {80, 80}},
    {"BENDS 3B", Side::Dark, 2, {
        {knob(57, "HEAL TIME"), toggle(87, "STEPS ON"), list(88, "STEP RATE")},
        {list(89, "STEP LENGTH"), none(), none()}},
     {80, 80}},
    {"PATCH", Side::Dark, 3, {
        {list(71, "BLINK TO"), list(72, "CHIP A TO"), list(73, "CHIP B TO")},
        {list(74, "NOISE TO"), list(75, "ENVELOPE TO"), list(76, "KEY TO")},
        {list(77, "STEPS TO"), list(78, "FINGER TO"), knob(79, "BLINK DEPTH")}},
     {66, 66, 66}},
    {"PATCH 2", Side::Dark, 3, {
        {knob(80, "CHIP A DEPTH"), knob(81, "CHIP B DEPTH"), knob(82, "NOISE DEPTH")},
        {knob(83, "ENV DEPTH"), knob(84, "KEY DEPTH"), knob(85, "STEPS DEPTH")},
        {knob(86, "FINGER DEPTH"), none(), none()}},
     {66, 66, 66}},
    {"STEPS 1-8", Side::Dark, 3, {
        {knob(106, "1"), knob(107, "2"), knob(108, "3")},
        {knob(109, "4"), list(90, "1 BEND"), list(91, "2 BEND")},
        {list(92, "3 BEND"), list(93, "4 BEND"), knob(110, "5")}},
     {66, 66, 66}},
    {"STEPS 1-8B", Side::Dark, 3, {
        {knob(111, "6"), knob(112, "7"), knob(113, "8")},
        {list(94, "5 BEND"), list(95, "6 BEND"), list(96, "7 BEND")},
        {list(97, "8 BEND"), none(), none()}},
     {66, 66, 66}},
    {"STEPS 9-16", Side::Dark, 3, {
        {knob(114, "9"), knob(115, "10"), knob(116, "11")},
        {knob(117, "12"), list(98, "9 BEND"), list(99, "10 BEND")},
        {list(100, "11 BEND"), list(101, "12 BEND"), knob(118, "13")}},
     {66, 66, 66}},
    {"STEPS 9-16B", Side::Dark, 3, {
        {knob(119, "14"), knob(120, "15"), knob(121, "16")},
        {list(102, "13 BEND"), list(103, "14 BEND"), list(104, "15 BEND")},
        {list(105, "16 BEND"), none(), none()}},
     {66, 66, 66}},
    {"OUT", Side::Dark, 1, {
        {choice(124, "FILTER", "Low", "Band", "High"), knob(125, "ENV AMOUNT"), none()}},
     {90}},
    {"OUT 2", Side::Dark, 2, {
        {knob(126, "ATTACK"), knob(127, "DECAY"), knob(128, "SUSTAIN")},
        {knob(129, "RELEASE"), list(130, "ECHO TIME"), knob(131, "ECHO FEED")}},
     {66, 66}, -1, env0, 64},
    {"OUT 3", Side::Dark, 2, {
        {knob(132, "ECHO MIX"), knob(135, "CONE"), knob(133, "ROOM SIZE")},
        {knob(134, "ROOM MIX"), knob(136, "WIDTH"), none()}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 20, 137, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Mammothz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(47, 41, 41), rgb(24, 20, 20), rgb(255, 255, 255), rgb(189, 188, 188), rgb(154, 87, 50), rgb(255, 255, 255)},
    {rgb(47, 41, 41), rgb(24, 20, 20), rgb(255, 255, 255), rgb(189, 188, 188), rgb(154, 87, 50), rgb(255, 255, 255)},
    {rgb(56, 21, 25), rgb(28, 11, 13), rgb(15, 6, 7), rgb(211, 204, 204), rgb(187, 175, 177), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(154, 87, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 23, 24, 25, 26, at); }
void env1(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 27, 28, 29, 30, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(20, "CUTOFF"), knob(74, "REVERB MIX"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"MAMMOTHZ", Side::Dark, 3, {
        {toggle(84, "KEY 1"), toggle(85, "KEY 2"), toggle(86, "KEY 3")},
        {toggle(79, "NEXT PROGRAM"), toggle(87, "KEY 4"), toggle(88, "KEY 5")},
        {toggle(89, "KEY 6"), toggle(78, "PREV PROGRAM"), toggle(90, "KEY 7")}},
     {46, 46, 46}},
    {"MAMMOTHZ 2", Side::Dark, 2, {
        {toggle(91, "KEY 8"), toggle(92, "KEY 9"), toggle(94, "CLEAR")},
        {toggle(83, "KEY 0"), toggle(93, "ENTER"), list(1, "OSC1 OCTAVE")}},
     {60, 80}},
    {"MAMMOTHZ 3", Side::Dark, 3, {
        {list(2, "OSC1 WAVE"), list(5, "OSC2 OCTAVE"), list(6, "OSC2 WAVE")},
        {list(9, "OSC3 OCTAVE"), list(10, "OSC3 WAVE"), knob(15, "MIX OSC1")},
        {knob(16, "MIX OSC2"), knob(17, "MIX OSC3"), knob(18, "MIX NOISE")}},
     {66, 66, 66}},
    {"MAMMOTHZ 4", Side::Dark, 2, {
        {knob(21, "EMPHASIS"), knob(22, "CONTOUR AMT"), list(19, "KB TRACK")},
        {knob(55, "GLIDE"), knob(8, "OSC2 FREQ"), knob(46, "MOD AMOUNT")}},
     {80, 80}},
    {"OSC", Side::Dark, 3, {
        {toggle(95, "OSC1 TRI KEY"), toggle(96, "OSC1 SAW KEY"), toggle(97, "OSC1 PULSE KEY")},
        {knob(3, "OSC1 PW"), toggle(4, "SYNC 2 TO 1"), toggle(98, "OSC2 TRI KEY")},
        {toggle(99, "OSC2 SAW KEY"), toggle(100, "OSC2 PULSE KEY"), knob(7, "OSC2 PW")}},
     {46, 66, 66}},
    {"OSC 2", Side::Dark, 3, {
        {toggle(101, "OSC3 TRI KEY"), toggle(102, "OSC3 SAW KEY"), toggle(103, "OSC3 PULSE KEY")},
        {knob(11, "OSC3 PW"), knob(12, "OSC3 FREQ"), toggle(13, "OSC3 LOW")},
        {toggle(14, "OSC3 KEYS"), choice(80, "OCTAVE", "-1", "0", "+1"), knob(81, "TUNE")}},
     {46, 66, 66}},
    {"CONTOURS", Side::Dark, 2, {
        {knob(23, "ATTACK"), knob(24, "DECAY"), knob(25, "SUSTAIN")},
        {knob(26, "RELEASE"), none(), none()}},
     {66, 66}, -1, env0, 64},
    {"CONTOURS 2", Side::Dark, 2, {
        {knob(27, "ATTACK"), knob(28, "DECAY"), knob(29, "SUSTAIN")},
        {knob(30, "RELEASE"), none(), none()}},
     {66, 66}, -1, env1, 64},
    {"CONTOURS 3", Side::Dark, 3, {
        {toggle(31, "RETURN ZERO"), toggle(32, "UNCONDITION"), toggle(33, "KB FOLLOW")},
        {toggle(34, "RELEASE"), knob(65, "VEL FILTER"), knob(66, "VEL LEVEL")},
        {knob(77, "PROG VOLUME"), none(), none()}},
     {46, 66, 66}},
    {"MOD", Side::Dark, 3, {
        {knob(35, "MOD OSC3"), knob(36, "MOD CONTOUR"), toggle(37, "CONTOURED")},
        {toggle(38, "INVERT"), toggle(39, "TO OSC1"), toggle(40, "TO OSC2")},
        {toggle(41, "TO PW1"), toggle(42, "TO PW2"), toggle(43, "TO FILTER")}},
     {66, 46, 46}},
    {"MOD 2", Side::Dark, 2, {
        {knob(44, "LFO RATE"), list(45, "LFO SHAPE"), list(63, "ARP CLOCK")},
        {toggle(47, "LFO OSC1"), toggle(48, "LFO OSC2"), toggle(49, "LFO OSC3")}},
     {80, 60}},
    {"MOD 3", Side::Dark, 2, {
        {toggle(53, "FILTER"), toggle(50, "PW1"), toggle(51, "PW2")},
        {toggle(52, "PW3"), none(), none()}},
     {60, 60}},
    {"PLAY", Side::Dark, 2, {
        {toggle(54, "GLIDE ON"), list(64, "BEND RANGE"), toggle(56, "MONO")},
        {list(57, "MONO VOICES"), choice(58, "MONO PRIORITY", "LAST", "LOW", "HIGH"), list(59, "POLY MODE")}},
     {80, 80}},
    {"PLAY 2", Side::Dark, 2, {
        {choice(82, "CHORD HOLD", "OFF", "BUILD", "PLAY"), list(61, "ARPEGGIO"), toggle(62, "ARP LATCH")},
        {toggle(60, "MULTI TRIG"), knob(67, "VINTAGE"), knob(68, "PAN SPREAD")}},
     {80, 80}},
    {"FX", Side::Dark, 3, {
        {knob(69, "CHORUS MIX"), knob(70, "CHORUS RATE"), knob(71, "DELAY MIX")},
        {list(72, "DELAY TIME"), knob(73, "FEEDBACK"), knob(75, "REVERB SIZE")},
        {knob(76, "REVERB TONE"), none(), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 16, 104, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

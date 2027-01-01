// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Monoz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(68, 73, 59), rgb(42, 46, 34), rgb(255, 255, 255), rgb(195, 196, 192), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(68, 73, 59), rgb(42, 46, 34), rgb(255, 255, 255), rgb(195, 196, 192), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(64, 32, 32), rgb(32, 16, 16), rgb(18, 9, 9), rgb(213, 206, 206), rgb(190, 179, 179), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 39, 40, 41, 42, at); }
void env1(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 43, 44, 45, 46, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(23, "CUTOFF"), knob(24, "RESO"), knob(0, "LEVEL")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"SYNTH", Side::Dark, 3, {
        {list(1, "A OCTAVE"), knob(2, "A TUNE"), knob(3, "A FINE")},
        {knob(6, "A PW"), toggle(4, "A SAW"), toggle(5, "A PULSE")},
        {toggle(7, "A SYNC"), list(8, "B OCTAVE"), knob(9, "B TUNE")}},
     {66, 66, 66}},
    {"SYNTH 2", Side::Dark, 3, {
        {knob(10, "B FINE"), knob(14, "B PW"), toggle(11, "B SAW")},
        {toggle(12, "B TRI"), toggle(13, "B PULSE"), toggle(15, "B LO FREQ")},
        {toggle(16, "B KBD"), knob(17, "OSC A"), knob(18, "OSC B")}},
     {66, 46, 66}},
    {"SYNTH 3", Side::Dark, 3, {
        {knob(19, "SUB A"), knob(20, "SUB B"), knob(21, "NOISE")},
        {knob(22, "FEEDBACK"), knob(25, "ENV AMT"), knob(26, "KEY AMT")},
        {knob(27, "AUDIO MOD"), knob(28, "ENV VEL"), list(120, "FILTER 1")}},
     {66, 66, 66}},
    {"TONE", Side::Dark, 3, {
        {knob(29, "CUTOFF 2"), knob(30, "RESO 2"), knob(31, "ENV AMT 2")},
        {knob(32, "KEY AMT 2"), list(121, "FILTER 2"), list(33, "ROUTING")},
        {knob(34, "BALANCE"), list(35, "COLOR"), choice(36, "COLOR POS", "Pre", "Mid", "Post")}},
     {66, 66, 66}},
    {"TONE 2", Side::Dark, 3, {
        {knob(37, "COLOR AMT"), knob(38, "COLOR TONE"), knob(128, "STARVE")},
        {list(125, "SLOP"), knob(129, "PUNCH"), knob(116, "DRIVE")},
        {toggle(126, "OVERLOAD"), toggle(127, "SCREAM"), knob(75, "GLIDE")}},
     {66, 66, 66}},
    {"TONE 3", Side::Dark, 3, {
        {knob(80, "BEND RANGE"), knob(81, "PRESS CUT"), knob(47, "AMP VEL")},
        {toggle(76, "GLIDE AUTO"), toggle(77, "RETRIG"), toggle(78, "REPEAT")},
        {toggle(79, "DRONE"), none(), none()}},
     {66, 46, 46}},
    {"ENV", Side::Dark, 2, {
        {knob(39, "ATTACK"), knob(40, "DECAY"), knob(41, "SUSTAIN")},
        {knob(42, "RELEASE"), list(122, "ENV MODEL"), none()}},
     {66, 66}, -1, env0, 64},
    {"ENV 2", Side::Dark, 2, {
        {knob(43, "ATTACK"), knob(44, "DECAY"), knob(45, "SUSTAIN")},
        {knob(46, "RELEASE"), list(123, "ENV MODEL"), none()}},
     {66, 66}, -1, env1, 64},
    {"ENV 3", Side::Dark, 2, {
        {knob(48, "DELAY"), knob(49, "ATTACK"), knob(50, "DECAY")},
        {knob(51, "AMOUNT"), list(52, "DEST"), toggle(53, "REPEAT")}},
     {80, 80}},
    {"ENV 4", Side::Dark, 2, {
        {knob(60, "RATE"), knob(62, "AMT"), list(61, "SHAPE")},
        {list(63, "DEST"), none(), none()}},
     {80, 80}},
    {"MOD", Side::Dark, 3, {
        {knob(64, "MOD F.ENV"), knob(66, "MOD OSC B"), knob(68, "MOD LFO")},
        {knob(54, "LFO RATE"), toggle(65, "F.ENV WHEEL"), toggle(67, "OSC B WHEEL")},
        {toggle(69, "LFO WHEEL"), toggle(55, "LFO SAW"), toggle(56, "LFO TRI")}},
     {66, 66, 46}},
    {"MOD 2", Side::Dark, 2, {
        {toggle(57, "LFO SQUARE"), toggle(58, "LFO SYNC"), toggle(59, "LFO KEY")},
        {toggle(130, "LFO INVERT"), list(70, "TO A FREQ"), list(71, "TO A PW")}},
     {60, 80}},
    {"MOD 3", Side::Dark, 2, {
        {list(72, "TO B FREQ"), list(73, "TO B PW"), list(74, "TO FILTER")},
        {choice(124, "PRIORITY", "Low", "High", "Last"), toggle(86, "HOLD"), none()}},
     {80, 80}},
    {"GUTS", Side::Dark, 1, {
        {choice(118, "OSC A MODEL", "Ideal", "Solo", "Five"), list(119, "OSC B MODEL"), none()}},
     {90}},
    {"SEQ", Side::Dark, 3, {
        {knob(89, "STEP 1"), knob(90, "STEP 2"), knob(91, "STEP 3")},
        {knob(92, "STEP 4"), toggle(87, "SEQ"), knob(93, "STEP 5")},
        {knob(94, "STEP 6"), knob(95, "STEP 7"), knob(96, "STEP 8")}},
     {66, 66, 66}},
    {"SEQ 2", Side::Dark, 3, {
        {list(88, "SEQ LENGTH"), list(82, "CLOCK"), knob(97, "STEP 9")},
        {knob(98, "STEP 10"), knob(99, "STEP 11"), knob(100, "STEP 12")},
        {knob(85, "GATE"), list(83, "ARP"), knob(101, "STEP 13")}},
     {66, 66, 66}},
    {"SEQ 3", Side::Dark, 2, {
        {knob(102, "STEP 14"), knob(103, "STEP 15"), knob(104, "STEP 16")},
        {list(84, "ARP OCTAVES"), none(), none()}},
     {80, 80}},
    {"FX", Side::Dark, 2, {
        {knob(105, "TIME"), knob(107, "REGEN"), knob(108, "MOD")},
        {knob(110, "MIX"), toggle(106, "SYNC"), knob(109, "TONE")}},
     {80, 80}},
    {"FX 2", Side::Dark, 2, {
        {knob(111, "REV DECAY"), knob(112, "REV TONE"), knob(113, "REV MIX")},
        {knob(117, "WIDTH"), knob(114, "LOW"), knob(115, "HIGH")}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 20, 131, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

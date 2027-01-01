// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Operatorz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(56, 53, 51), rgb(32, 30, 28), rgb(255, 255, 255), rgb(192, 191, 190), rgb(157, 183, 97), rgb(16, 16, 18)},
    {rgb(56, 53, 51), rgb(32, 30, 28), rgb(255, 255, 255), rgb(192, 191, 190), rgb(157, 183, 97), rgb(16, 16, 18)},
    {rgb(59, 26, 28), rgb(30, 13, 14), rgb(16, 7, 8), rgb(212, 205, 205), rgb(188, 177, 178), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
constexpr Files files {170, 159, 8, 178, 167, 168, 169, -1, -1};
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 71, 72, 73, 74, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(64, "CUTOFF"), knob(25, "REVERB"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"FILES", Side::Files, 1, {
        {knob(34, "VOICE BANK"), toggle(179, "LOAD"), choice(32, "CHANNEL", "A", "B")}},
     {62}, -1, nullptr, 138, nullptr, false, -1, 0, &files},
    {"OPERATORZ", Side::Dark, 2, {
        {list(1, "KEY MODE"), knob(2, "BALANCE"), list(3, "DUAL DETUNE")},
        {knob(4, "LINK B > A"), knob(5, "BRIGHT"), knob(6, "ATTACK")}},
     {80, 80}},
    {"OPERATORZ 2", Side::Dark, 2, {
        {knob(7, "DECAY"), knob(8, "RELEASE"), list(9, "CONVERTER")},
        {list(11, "VOICES"), knob(10, "EFFECTS"), none()}},
     {80, 80}},
    {"VOICES", Side::Dark, 1, {
        {knob(35, "VOICE"), none(), none()}},
     {90}},
    {"ALGORITHM", Side::Dark, 3, {
        {knob(44, "ALGORITHM"), toggle(135, "OP1 ON"), toggle(136, "OP2 ON")},
        {toggle(137, "OP3 ON"), toggle(138, "OP4 ON"), toggle(139, "OP5 ON")},
        {toggle(140, "OP6 ON"), list(45, "FEEDBACK"), knob(47, "TRANSPOSE")}},
     {66, 46, 66}},
    {"ALGORITHM 2", Side::Dark, 2, {
        {knob(129, "OP1 LEVEL"), knob(130, "OP2 LEVEL"), knob(131, "OP3 LEVEL")},
        {knob(132, "OP4 LEVEL"), knob(133, "OP5 LEVEL"), knob(134, "OP6 LEVEL")}},
     {66, 66}, -1, nullptr, 44, nullptr, false, 129, 6},
    {"OPERATOR", Side::Dark, 3, {
        {list(33, "OPERATOR"), toggle(99, "OP ON"), list(100, "OP WAVE")},
        {choice(101, "OP MODE", "Ratio", "Fixed"), knob(102, "OP COARSE"), knob(103, "OP FINE")},
        {list(104, "OP DETUNE"), knob(105, "OP LEVEL"), list(106, "OP VELOCITY")}},
     {66, 66, 66}},
    {"OPERATOR 2", Side::Dark, 3, {
        {list(107, "AMP MOD"), knob(108, "BREAK POINT"), knob(109, "LEFT DEPTH")},
        {list(110, "LEFT CURVE"), knob(111, "RIGHT DEPTH"), list(112, "RIGHT CURVE")},
        {list(122, "TOUCH DEPTH"), none(), none()}},
     {66, 66, 66}},
    {"ENVELOPE", Side::Dark, 3, {
        {knob(114, "RATE 1"), knob(115, "RATE 2"), knob(116, "RATE 3")},
        {knob(117, "RATE 4"), knob(118, "LEVEL 1"), knob(119, "LEVEL 2")},
        {knob(120, "LEVEL 3"), knob(121, "LEVEL 4"), list(113, "RATE SCALING")}},
     {66, 66, 66}},
    {"MIX", Side::Dark, 2, {
        {knob(123, "OP1 COARSE"), knob(124, "OP2 COARSE"), knob(125, "OP3 COARSE")},
        {knob(126, "OP4 COARSE"), knob(127, "OP5 COARSE"), knob(128, "OP6 COARSE")}},
     {66, 66}, -1, nullptr, 44, nullptr, false, 123, 6},
    {"LFO", Side::Dark, 3, {
        {list(48, "LFO WAVE"), knob(49, "LFO SPEED"), knob(50, "LFO DELAY")},
        {toggle(51, "LFO KEY SYNC"), knob(52, "PITCH DEPTH"), knob(53, "AMP DEPTH")},
        {list(54, "PITCH SENS"), toggle(46, "OSC SYNC"), knob(55, "PITCH RATE 1")}},
     {66, 66, 66}},
    {"LFO 2", Side::Dark, 3, {
        {knob(56, "RATE 2"), knob(57, "RATE 3"), knob(58, "RATE 4")},
        {knob(59, "LEVEL 1"), knob(60, "LEVEL 2"), knob(61, "LEVEL 3")},
        {knob(62, "LEVEL 4"), none(), none()}},
     {66, 66, 66}},
    {"FILTER", Side::Dark, 3, {
        {list(63, "FILTER"), knob(65, "RESONANCE"), knob(66, "FILTER KEYS")},
        {knob(67, "FILTER ENV"), knob(68, "FILTER VEL"), knob(69, "FILTER LFO")},
        {knob(70, "FILTER PRESS"), none(), none()}},
     {66, 66, 66}},
    {"FILTER 2", Side::Dark, 2, {
        {knob(71, "ATTACK"), knob(72, "DECAY"), knob(73, "SUSTAIN")},
        {knob(74, "RELEASE"), none(), none()}},
     {66, 66}, -1, env0, 64},
    {"FILTER 3", Side::Dark, 2, {
        {list(75, "STACK"), knob(76, "STACK DETUNE"), knob(77, "SPREAD")},
        {knob(78, "PAN"), none(), none()}},
     {80, 80}},
    {"TOUCH", Side::Dark, 2, {
        {list(141, "OP1 TOUCH DEPTH"), list(142, "OP2 TOUCH DEPTH"), list(143, "OP3 TOUCH DEPTH")},
        {list(144, "OP4 TOUCH DEPTH"), list(145, "OP5 TOUCH DEPTH"), list(146, "OP6 TOUCH DEPTH")}},
     {66, 66}, -1, nullptr, 44, nullptr, false, 141, 6},
    {"TOUCH 2", Side::Dark, 2, {
        {list(95, "KEY TOUCH"), knob(96, "TOUCH DECAY"), knob(97, "TOUCH RELEASE")},
        {toggle(148, "MPE ON"), none(), none()}},
     {80, 60}},
    {"CONTROL", Side::Dark, 3, {
        {list(79, "WHEEL RANGE"), list(80, "WHEEL TO"), list(81, "FOOT RANGE")},
        {list(82, "FOOT TO"), list(83, "BREATH RANGE"), list(84, "BREATH TO")},
        {list(85, "TOUCH RANGE"), list(86, "TOUCH TO"), list(87, "BEND RANGE")}},
     {66, 66, 66}},
    {"CONTROL 2", Side::Dark, 3, {
        {list(88, "BEND STEP"), toggle(89, "SUSTAIN PEDAL"), list(90, "OUTPUT LEVEL")},
        {list(91, "PORTA MODE"), choice(92, "PORTA TYPE", "Smooth", "Steps"), knob(93, "PORTA TIME")},
        {toggle(94, "PORTA PEDAL"), none(), none()}},
     {66, 66, 46}},
    {"MPE", Side::Dark, 2, {
        {toggle(147, "PARAMETER LOCK"), list(149, "ZONE"), list(150, "CHANNELS")},
        {knob(151, "BEND RANGE"), toggle(152, "PERF PARAM LOCK"), toggle(153, "PRESS ON")}},
     {80, 80}},
    {"MPE 2", Side::Dark, 2, {
        {list(154, "PRESS DEST"), knob(155, "PRESS DEPTH"), toggle(156, "SLIDE ON")},
        {list(157, "SLIDE DEST"), knob(158, "SLIDE DEPTH"), none()}},
     {80, 80}},
    {"FX", Side::Dark, 3, {
        {knob(17, "CHORUS"), knob(18, "CHORUS RATE"), knob(19, "CHORUS DEPTH")},
        {knob(20, "WIDTH"), knob(21, "DELAY"), list(22, "DELAY TIME")},
        {knob(23, "DELAY REPEAT"), knob(24, "DELAY TONE"), knob(26, "REVERB SIZE")}},
     {66, 66, 66}},
    {"FX 2", Side::Dark, 2, {
        {knob(27, "REVERB DAMP"), knob(28, "REVERB MOD"), knob(29, "DRIVE")},
        {knob(30, "LOW"), knob(31, "HIGH"), none()}},
     {80, 80}},
    {"SETUP", Side::Dark, 3, {
        {toggle(38, "MUTATE"), toggle(39, "GO BACK"), toggle(40, "COPY CHANNEL")},
        {toggle(41, "SWAP CHANNELS"), toggle(42, "COPY OPERATOR"), toggle(43, "INIT VOICE")},
        {knob(12, "SPLIT KEY"), knob(13, "KEY SHIFT"), knob(14, "MASTER TUNE")}},
     {46, 46, 66}},
    {"SETUP 2", Side::Dark, 2, {
        {list(98, "MIDI SOURCE"), list(15, "LINK INTO"), choice(16, "ENGINE", "Classic", "Fine 2x")},
        {knob(36, "MUTATE AMOUNT"), list(37, "COPY OP TO"), none()}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 26, 180, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

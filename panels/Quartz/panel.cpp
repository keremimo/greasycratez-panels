// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Quartz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(56, 57, 60), rgb(32, 33, 35), rgb(255, 255, 255), rgb(192, 192, 193), rgb(183, 99, 93), rgb(16, 16, 18)},
    {rgb(56, 57, 60), rgb(32, 33, 35), rgb(255, 255, 255), rgb(192, 192, 193), rgb(183, 99, 93), rgb(16, 16, 18)},
    {rgb(59, 26, 32), rgb(30, 13, 16), rgb(16, 7, 9), rgb(212, 205, 206), rgb(188, 177, 179), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(171, 74, 67)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
constexpr Files files {107, 95, 8, 115, 103, 104, 105, -1, -1};

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(26, "CUTOFF"), knob(36, "REVERB"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"FILES", Side::Files, 1, {
        {knob(136, "BANK"), toggle(106, "LOAD"), knob(44, "FILE VOICE")}},
     {62}, -1, nullptr, 138, nullptr, false, -1, 0, &files},
    {"VOICE", Side::Dark, 3, {
        {choice(39, "EDIT PATCH", "A", "B"), toggle(116, "OP 1 ON"), toggle(121, "OP 2 ON")},
        {toggle(126, "OP 3 ON"), toggle(131, "OP 4 ON"), choice(1, "MODEL", "Rack", "Compact")},
        {toggle(42, "MUTATE"), toggle(43, "GO BACK"), list(45, "ALGORITHM")}},
     {66, 66, 66}},
    {"VOICE 2", Side::Dark, 3, {
        {list(46, "FEEDBACK"), knob(11, "BRIGHT"), knob(12, "ATTACK")},
        {knob(13, "DECAY"), knob(14, "RELEASE"), knob(27, "RESONANCE")},
        {knob(28, "CHORUS"), knob(32, "DELAY"), none()}},
     {66, 66, 66}},
    {"EDITOR", Side::Dark, 3, {
        {list(40, "EDIT OP"), knob(117, "OP 1 LEVEL"), knob(118, "OP 1 COARSE")},
        {knob(119, "OP 1 ATK RATE"), knob(120, "OP 1 DECAY 1 RATE"), knob(122, "OP 2 LEVEL")},
        {knob(123, "OP 2 COARSE"), knob(124, "OP 2 ATK RATE"), knob(125, "OP 2 DECAY 1 RATE")}},
     {66, 66, 66}},
    {"EDITOR 2", Side::Dark, 3, {
        {knob(127, "3 LEVEL"), knob(128, "3 COARSE"), knob(129, "3 ATTACK RATE")},
        {knob(130, "3 DECAY 1 RATE"), knob(132, "4 LEVEL"), knob(133, "4 COARSE")},
        {knob(134, "4 ATTACK RATE"), knob(135, "4 DECAY 1 RATE"), none()}},
     {66, 66, 66}},
    {"OPERATOR", Side::Dark, 2, {
        {list(77, "WAVE"), knob(91, "LEVEL"), list(92, "VELOCITY")},
        {toggle(76, "ON"), choice(78, "MODE", "Ratio", "Fixed"), knob(80, "COARSE")}},
     {80, 80}},
    {"OPERATOR 2", Side::Dark, 2, {
        {list(81, "FINE"), list(82, "DETUNE"), list(79, "FIX RANGE")},
        {knob(90, "LEVEL SCALING"), toggle(94, "AMP MOD"), list(93, "EG BIAS")}},
     {80, 80}},
    {"ENVELOPE", Side::Dark, 3, {
        {knob(83, "OP ATK RATE"), knob(84, "OP DECAY 1 RATE"), list(85, "OP DECAY 1 LEVEL")},
        {knob(86, "OP DECAY 2 RATE"), list(87, "OP REL RATE"), list(88, "OP EG SHIFT")},
        {list(89, "OP RATE SCALING"), list(66, "REVERB RATE"), none()}},
     {66, 66, 66}},
    {"LFO PITCH", Side::Dark, 3, {
        {list(47, "LFO WAVE"), knob(48, "LFO SPEED"), knob(49, "LFO DELAY")},
        {toggle(50, "LFO KEY SYNC"), knob(51, "PITCH DEPTH"), knob(52, "AMP DEPTH")},
        {list(53, "PITCH SENS"), list(54, "AMP SENS"), knob(56, "PITCH RATE 1")}},
     {66, 66, 66}},
    {"LFO PITCH 2", Side::Dark, 3, {
        {knob(57, "PITCH RATE 2"), knob(58, "PITCH RATE 3"), knob(55, "TRANSPOSE")},
        {knob(59, "PITCH LEVEL 1"), knob(60, "PITCH LEVEL 2"), knob(61, "PITCH LEVEL 3")},
        {list(65, "BEND RANGE"), none(), none()}},
     {66, 66, 66}},
    {"LAYER", Side::Dark, 3, {
        {list(2, "PLAY MODE"), knob(3, "SPLIT KEY"), knob(4, "B DETUNE")},
        {knob(5, "B SHIFT"), knob(6, "BALANCE"), knob(7, "PAN A")},
        {knob(8, "PAN B"), list(9, "MAX NOTES"), list(15, "NOTE EFFECT")}},
     {66, 66, 66}},
    {"LAYER 2", Side::Dark, 3, {
        {knob(16, "ECHO TIME"), knob(17, "ECHO PITCH"), list(18, "ECHO FEEDBACK")},
        {knob(19, "ECHO LEVEL"), list(20, "PAN BY"), choice(21, "PAN WAY", "I to II", "II to I")},
        {knob(22, "PAN RANGE"), none(), none()}},
     {66, 66, 66}},
    {"PLAY", Side::Dark, 3, {
        {choice(62, "POLY MONO", "Poly", "Mono"), list(63, "PORTA MODE"), knob(64, "PORTA TIME")},
        {knob(67, "WHEEL PITCH"), knob(68, "WHEEL AMP"), knob(69, "BREATH PITCH")},
        {knob(70, "BREATH AMP"), knob(71, "BREATH BEND"), knob(72, "BREATH EG")}},
     {66, 66, 66}},
    {"PLAY 2", Side::Dark, 2, {
        {knob(73, "FOOT VOLUME"), knob(74, "FOOT PITCH"), knob(23, "CHORD NOTE 2")},
        {knob(24, "CHORD NOTE 3"), knob(25, "CHORD NOTE 4"), knob(75, "FOOT AMP")}},
     {80, 80}},
    {"FX", Side::Dark, 2, {
        {list(10, "CONVERTER"), knob(41, "MUTATE AMOUNT"), knob(29, "CHORUS RATE")},
        {knob(30, "CHORUS DEPTH"), knob(31, "WIDTH"), list(33, "DELAY TIME")}},
     {80, 80}},
    {"FX 2", Side::Dark, 2, {
        {knob(34, "DELAY REPEAT"), knob(35, "DELAY TONE"), knob(37, "REVERB SIZE")},
        {knob(38, "REVERB DAMP"), none(), none()}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 17, 137, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

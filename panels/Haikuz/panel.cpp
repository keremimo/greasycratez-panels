// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Haikuz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(56, 51, 51), rgb(32, 28, 28), rgb(255, 255, 255), rgb(192, 190, 190), rgb(186, 132, 116), rgb(16, 16, 18)},
    {rgb(56, 51, 51), rgb(32, 28, 28), rgb(255, 255, 255), rgb(192, 190, 190), rgb(186, 132, 116), rgb(16, 16, 18)},
    {rgb(59, 25, 28), rgb(30, 13, 14), rgb(16, 7, 8), rgb(212, 204, 205), rgb(188, 177, 178), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
constexpr Steps steps0 {99, 31};

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(24, "CUTOFF"), knob(25, "RESONANCE"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"HAIKUZ", Side::Dark, 3, {
        {list(1, "TONE"), knob(2, "RING"), knob(3, "BRIGHT")},
        {knob(4, "SHAKE SPEED"), knob(5, "SHAKE DEPTH"), knob(6, "SLIDE UP")},
        {list(7, "TRILL"), list(8, "KEY"), list(9, "SCALE")}},
     {66, 66, 66}},
    {"HAIKUZ 2", Side::Dark, 2, {
        {list(10, "TUNING"), list(11, "KEYS"), list(12, "POEM")},
        {list(13, "POEM RATE"), list(14, "AUTO CHORD"), knob(15, "HALL")}},
     {80, 80}},
    {"HAIKUZ 3", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps0},
    {"SOUND", Side::Dark, 3, {
        {knob(16, "ATTACK"), knob(17, "STRIKE"), knob(18, "TOUCH")},
        {knob(19, "VELOCITY"), knob(20, "BODY"), knob(21, "GRAIN")},
        {knob(22, "WEAR"), knob(23, "SPREAD"), knob(26, "SWEEP")}},
     {66, 66, 66}},
    {"SOUND 2", Side::Dark, 2, {
        {knob(27, "SWEEP TIME"), list(28, "TONE 2"), knob(29, "TONE 2 LEVEL")},
        {knob(30, "TONE 2 SEMI"), knob(31, "TONE 2 FINE"), none()}},
     {80, 80}},
    {"PLAY", Side::Dark, 3, {
        {list(32, "VOICES"), knob(33, "GLIDE"), list(34, "BEND")},
        {list(35, "OCTAVE"), knob(36, "SHAKE DELAY"), list(37, "SHAKE SHAPE")},
        {knob(38, "WHEEL SHAKE"), knob(39, "PRESS SHAKE"), knob(40, "SLIDE TIME")}},
     {66, 66, 66}},
    {"PLAY 2", Side::Dark, 3, {
        {list(41, "TRILL TO"), choice(42, "KEY UP", "Ring On", "Damp"), knob(43, "TOUCH HOLD")},
        {knob(44, "CHORD ROLL"), knob(45, "CHORD LEVEL"), knob(46, "FINE TUNE")},
        {knob(47, "WHEEL BRIGHT"), none(), none()}},
     {66, 66, 66}},
    {"POEM", Side::Dark, 3, {
        {list(58, "1 SYLLABLE 1"), list(59, "1 SYLLABLE 2"), list(60, "1 SYLLABLE 3")},
        {list(61, "1 SYLLABLE 4"), list(62, "1 SYLLABLE 5"), list(67, "2 SYLLABLE 1")},
        {list(68, "2 SYLLABLE 2"), list(69, "2 SYLLABLE 3"), list(70, "2 SYLLABLE 4")}},
     {66, 66, 66}},
    {"POEM 2", Side::Dark, 3, {
        {list(71, "LINE 2 SYLLABLE 5"), list(72, "LINE 2 SYLLABLE 6"), list(73, "LINE 2 SYLLABLE 7")},
        {list(78, "LINE 3 SYLLABLE 1"), list(79, "LINE 3 SYLLABLE 2"), list(80, "LINE 3 SYLLABLE 3")},
        {list(81, "LINE 3 SYLLABLE 4"), list(82, "LINE 3 SYLLABLE 5"), knob(48, "POEM GATE")}},
     {66, 66, 66}},
    {"POEM 3", Side::Dark, 3, {
        {knob(49, "POEM SWING"), list(50, "LINE ORDER"), knob(51, "MUSE")},
        {knob(52, "HUMAN"), knob(53, "ACCENT"), knob(54, "VERSE")},
        {list(55, "POEM OCTAVE"), knob(56, "POEM LEVEL"), choice(57, "POEM ENDS", "Never", "After One")}},
     {66, 66, 66}},
    {"LINE I", Side::Dark, 2, {
        {list(63, "1 TONE"), list(64, "1 SHIFT"), list(65, "1 CUT")},
        {list(66, "1 BREATH"), none(), none()}},
     {80, 80}},
    {"LINE II", Side::Dark, 2, {
        {list(74, "2 TONE"), list(75, "2 SHIFT"), list(76, "2 CUT")},
        {list(77, "2 BREATH"), none(), none()}},
     {80, 80}},
    {"LINE III", Side::Dark, 2, {
        {list(83, "3 TONE"), list(84, "3 SHIFT"), list(85, "3 CUT")},
        {list(86, "3 BREATH"), none(), none()}},
     {80, 80}},
    {"SPACE", Side::Dark, 2, {
        {list(87, "ECHO TIME"), knob(88, "ECHO REPEAT"), knob(89, "ECHO TONE")},
        {knob(90, "ECHO"), knob(91, "HALL TIME"), knob(92, "HALL TONE")}},
     {80, 80}},
    {"SPACE 2", Side::Dark, 2, {
        {knob(93, "HALL SIZE"), knob(94, "ENSEMBLE"), knob(95, "SPEAKER")},
        {knob(96, "LOW"), knob(97, "HIGH"), knob(98, "WIDTH")}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 16, 130, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Undertonez, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(57, 56, 55), rgb(33, 32, 31), rgb(255, 255, 255), rgb(192, 192, 191), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(57, 56, 55), rgb(33, 32, 31), rgb(255, 255, 255), rgb(192, 192, 191), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(59, 26, 30), rgb(30, 13, 15), rgb(16, 7, 8), rgb(212, 205, 206), rgb(188, 177, 178), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 40, 41, 42, 43, at); }
void env1(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 44, 45, 46, 47, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(28, "F1 FREQ"), knob(89, "REVERB"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"MIXTUR", Side::Dark, 2, {
        {list(1, "A SUB 1"), list(2, "A SUB 2"), list(3, "A SUB 3")},
        {list(5, "B SUB 1"), list(6, "B SUB 2"), list(7, "B SUB 3")}},
     {80, 80}},
    {"MIXTUR 2", Side::Dark, 2, {
        {knob(4, "A LEVEL"), knob(8, "B LEVEL"), knob(9, "B INTERVAL")},
        {knob(10, "DETUNE"), knob(11, "GLIDE"), list(12, "OCTAVE")}},
     {80, 80}},
    {"MIXER", Side::Dark, 3, {
        {knob(13, "A MASTER"), knob(14, "A MIX 1"), knob(15, "A MIX 2")},
        {knob(16, "A MIX 3"), knob(17, "B MASTER"), knob(18, "B MIX 1")},
        {knob(19, "B MIX 2"), knob(20, "B MIX 3"), knob(21, "A SHAPE")}},
     {66, 66, 66}},
    {"MIXER 2", Side::Dark, 2, {
        {knob(22, "B SHAPE"), knob(23, "NOISE"), knob(24, "NOISE COLOR")},
        {knob(25, "SPREAD"), knob(26, "DRIFT"), knob(27, "TUBE DRIVE")}},
     {80, 80}},
    {"FORMANT", Side::Dark, 2, {
        {knob(29, "F1 RESO"), knob(30, "F1 LEVEL"), choice(31, "F1 TYPE", "Off", "Low", "Band")},
        {knob(32, "F2 FREQ"), knob(33, "F2 RESO"), knob(34, "F2 LEVEL")}},
     {80, 80}},
    {"FORMANT 2", Side::Dark, 2, {
        {choice(35, "F2 TYPE", "Off", "Low", "Band"), knob(36, "FORMANT ENV"), knob(37, "FORMANT KEY")},
        {knob(38, "FORMANT VEL"), knob(39, "FORMANT PRESS"), none()}},
     {80, 80}},
    {"ENV", Side::Dark, 2, {
        {knob(40, "ATTACK"), knob(41, "DECAY"), knob(42, "SUSTAIN")},
        {knob(43, "RELEASE"), none(), none()}},
     {66, 66}, -1, env0, 64},
    {"ENV 2", Side::Dark, 2, {
        {knob(44, "ATTACK"), knob(45, "DECAY"), knob(46, "SUSTAIN")},
        {knob(47, "RELEASE"), none(), none()}},
     {66, 66}, -1, env1, 64},
    {"ENV 3", Side::Dark, 3, {
        {knob(48, "LFO RATE"), list(49, "LFO SHAPE"), list(50, "LFO SYNC")},
        {knob(51, "LFO FADE"), knob(52, "VIBRATO"), knob(53, "LFO FORMANT")},
        {knob(54, "TREMOLO"), knob(55, "WHEEL VIBRATO"), none()}},
     {66, 66, 66}},
    {"RHYTHM", Side::Dark, 3, {
        {list(56, "1"), list(57, "2"), list(58, "3")},
        {list(59, "4"), list(60, "1 TO"), list(61, "2 TO")},
        {list(62, "3 TO"), list(63, "4 TO"), none()}},
     {66, 66, 66}},
    {"RHYTHM 2", Side::Dark, 3, {
        {knob(64, "1 STEP 1"), knob(65, "1 STEP 2"), knob(66, "1 STEP 3")},
        {knob(67, "1 STEP 4"), knob(68, "2 STEP 1"), knob(69, "2 STEP 2")},
        {knob(70, "2 STEP 3"), knob(71, "2 STEP 4"), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 64, 8},
    {"PULSE", Side::Dark, 3, {
        {list(72, "SEQ 1 TARGET"), list(73, "SEQ 2 TARGET"), choice(74, "SEQ TRIGGER", "Off", "Retrigger")},
        {knob(75, "PULSE"), list(76, "PULSE RATE"), choice(77, "PULSE MODE", "Under", "Over")},
        {knob(78, "PULSE LENGTH"), list(79, "CLOCK RATE"), choice(80, "CLOCK RUN", "Free", "Keys")}},
     {66, 66, 66}},
    {"FX", Side::Dark, 3, {
        {knob(81, "CHORUS"), knob(82, "CHORUS RATE"), knob(83, "CHORUS DEPTH")},
        {knob(84, "WIDTH"), knob(85, "DELAY"), list(86, "DELAY TIME")},
        {knob(87, "DELAY REPEAT"), knob(88, "DELAY TONE"), knob(90, "REVERB SIZE")}},
     {66, 66, 66}},
    {"FX 2", Side::Dark, 2, {
        {knob(91, "REVERB DAMP"), knob(92, "REVERB MOD"), knob(93, "DRIVE")},
        {knob(94, "LOW"), knob(95, "HIGH"), none()}},
     {80, 80}},
    {"PLAY", Side::Dark, 2, {
        {list(96, "VOICES"), list(97, "BEND"), knob(98, "FINE TUNE")},
        {knob(99, "VEL LEVEL"), knob(100, "PRESS LEVEL"), none()}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 16, 101, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

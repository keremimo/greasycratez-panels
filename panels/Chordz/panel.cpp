// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Chordz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(46, 49, 44), rgb(23, 26, 22), rgb(255, 255, 255), rgb(189, 190, 188), rgb(166, 198, 92), rgb(16, 16, 18)},
    {rgb(46, 49, 44), rgb(23, 26, 22), rgb(255, 255, 255), rgb(189, 190, 188), rgb(166, 198, 92), rgb(16, 16, 18)},
    {rgb(56, 23, 26), rgb(28, 12, 13), rgb(15, 7, 7), rgb(211, 204, 205), rgb(187, 176, 177), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(166, 198, 92)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 38, 39, 40, 41, at); }
void env1(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 53, 54, 55, 56, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(34, "CUTOFF"), knob(77, "REVERB"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PLAY", Side::Dark, 3, {
        {toggle(82, "DIM"), toggle(83, "MIN"), toggle(84, "MAJ")},
        {toggle(85, "SUS"), toggle(86, "6"), toggle(87, "M7")},
        {toggle(88, "M7"), toggle(89, "9"), list(1, "VOICING")}},
     {46, 46, 66}},
    {"PLAY 2", Side::Dark, 3, {
        {list(2, "BASS DIAL"), list(3, "SPREAD"), list(4, "PERFORM")},
        {knob(5, "FEEL"), list(6, "RATE"), list(7, "KEY")},
        {knob(8, "TONE"), knob(9, "BASS"), knob(10, "FX")}},
     {66, 66, 66}},
    {"CHORD", Side::Dark, 3, {
        {list(11, "SCALE"), list(12, "DOUBLE"), toggle(13, "FOLLOW OCTAVE")},
        {list(14, "ORDER"), list(15, "PATTERN"), knob(16, "GATE")},
        {knob(17, "SWING"), list(18, "CHORD KEYS"), choice(19, "LAYOUT", "Pads", "White Keys")}},
     {66, 66, 66}},
    {"CHORD 2", Side::Dark, 2, {
        {toggle(20, "HOLD"), list(21, "MOD WHEEL"), list(22, "OCTAVE")},
        {knob(23, "TRANSPOSE"), knob(24, "FINE TUNE"), list(25, "BEND")}},
     {80, 80}},
    {"SOUND", Side::Dark, 2, {
        {list(26, "ENGINE"), knob(27, "SHAPE"), knob(28, "COLOR")},
        {knob(29, "SUB"), knob(30, "DETUNE"), knob(31, "STEREO")}},
     {80, 80}},
    {"SOUND 2", Side::Dark, 2, {
        {knob(32, "VIBRATO"), knob(33, "VIBRATO RATE"), knob(35, "RESONANCE")},
        {knob(36, "FILTER ENV"), knob(37, "TOUCH"), none()}},
     {80, 80}},
    {"SOUND 3", Side::Dark, 2, {
        {knob(38, "ATTACK"), knob(39, "DECAY"), knob(40, "SUSTAIN")},
        {knob(41, "RELEASE"), none(), none()}},
     {66, 66}, -1, env0, 64},
    {"BASS", Side::Dark, 2, {
        {list(42, "BASS MODE"), list(43, "BASS MOVE"), knob(44, "GLIDE")},
        {list(45, "BASS ENGINE"), knob(46, "BASS SHAPE"), knob(47, "BASS COLOR")}},
     {80, 80}},
    {"BASS 2", Side::Dark, 2, {
        {knob(48, "SUB"), knob(49, "CUTOFF"), knob(50, "RESONANCE")},
        {knob(51, "ENV"), knob(52, "DRIVE"), none()}},
     {80, 80}},
    {"BASS 3", Side::Dark, 2, {
        {knob(53, "ATTACK"), knob(54, "DECAY"), knob(55, "SUSTAIN")},
        {knob(56, "RELEASE"), none(), none()}},
     {66, 66}, -1, env1, 64},
    {"MOTION", Side::Dark, 3, {
        {knob(57, "CHORUS"), list(58, "CHORUS TYPE"), knob(59, "CHORUS RATE")},
        {knob(60, "CHORUS DEPTH"), knob(61, "PHASER"), knob(62, "PHASER RATE")},
        {knob(63, "PHASER DEPTH"), knob(64, "PHASER PEAK"), knob(65, "TREMOLO")}},
     {66, 66, 66}},
    {"MOTION 2", Side::Dark, 3, {
        {list(66, "TREMOLO TYPE"), list(67, "TREMOLO RATE"), knob(68, "TREMOLO SHAPE")},
        {knob(69, "DRIVE"), knob(70, "SQUEEZE"), knob(71, "TAPE")},
        {toggle(72, "BASS IN FX"), none(), none()}},
     {66, 66, 46}},
    {"SPACE", Side::Dark, 3, {
        {knob(73, "ECHO"), list(74, "ECHO TIME"), knob(75, "ECHO REPEAT")},
        {knob(76, "ECHO TONE"), knob(78, "REVERB SIZE"), knob(79, "REVERB DAMP")},
        {knob(80, "REVERB AIR"), knob(81, "WIDTH"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 14, 90, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

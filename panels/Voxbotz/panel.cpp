// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Voxbotz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(45, 48, 47), rgb(23, 25, 24), rgb(255, 255, 255), rgb(189, 189, 189), rgb(147, 101, 85), rgb(255, 255, 255)},
    {rgb(45, 48, 47), rgb(23, 25, 24), rgb(255, 255, 255), rgb(189, 189, 189), rgb(147, 101, 85), rgb(255, 255, 255)},
    {rgb(56, 23, 27), rgb(28, 12, 14), rgb(15, 7, 8), rgb(211, 204, 205), rgb(187, 176, 177), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(133, "REVERB"), knob(2, "SPEED"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"VOX", Side::Dark, 3, {
        {list(1, "SOURCE"), knob(3, "SHIFT"), knob(4, "S SOUNDS")},
        {knob(5, "VOCODER"), knob(6, "CHOIR"), knob(7, "TALK BOX")},
        {knob(8, "COMPUTER"), list(121, "ENSEMBLE"), knob(129, "ECHO")}},
     {66, 66, 66}},
    {"SPEAK", Side::Dark, 3, {
        {list(9, "WORD 1"), list(10, "WORD 2"), list(11, "WORD 3")},
        {list(12, "WORD 4"), list(13, "WORD 5"), list(14, "WORD 6")},
        {list(15, "WORD 7"), list(16, "WORD 8"), list(17, "SPEAK ON")}},
     {66, 66, 66}},
    {"SPEAK 2", Side::Dark, 3, {
        {knob(18, "SLUR"), knob(19, "INFLECT"), knob(20, "DICTION")},
        {toggle(21, "RECORD"), list(22, "TAKE"), knob(23, "TAKE START")},
        {knob(24, "TAKE LENGTH"), none(), none()}},
     {66, 66, 66}},
    {"EARS", Side::Dark, 3, {
        {knob(25, "MIC GAIN"), knob(26, "GATE"), knob(27, "EVEN OUT")},
        {knob(28, "CLARITY"), knob(29, "FOLLOW"), list(30, "SNAP")},
        {list(31, "SNAP KEY"), knob(32, "ACCENT BEND"), toggle(33, "FREEZE")}},
     {66, 66, 66}},
    {"EARS 2", Side::Dark, 3, {
        {list(34, "STUTTER"), knob(35, "RISE"), knob(36, "FALL")},
        {choice(37, "CARRIER", "Keys", "Track", "Both"), knob(38, "TRACK GAIN"), knob(39, "SYNTH THRU")},
        {knob(40, "VOICE THRU"), none(), none()}},
     {66, 66, 66}},
    {"ROBOTS", Side::Dark, 3, {
        {knob(41, "VOWEL"), knob(42, "CHOIR SIZE"), knob(43, "CHOIR ATTACK")},
        {knob(44, "CHOIR RELEASE"), knob(45, "TALK BITE"), knob(46, "TALK DRIVE")},
        {knob(47, "TALK MOUTH"), knob(48, "TALK TUBE"), knob(49, "COMP RATE")}},
     {66, 66, 66}},
    {"ROBOTS 2", Side::Dark, 3, {
        {list(50, "COMP BITS"), knob(51, "COMP CRUSH"), knob(52, "COMP BUZZ")},
        {list(53, "BEAT"), knob(54, "BEAT GATE"), knob(55, "BEAT DECAY")},
        {knob(56, "BEAT SWING"), none(), none()}},
     {66, 66, 66}},
    {"FILTER", Side::Dark, 3, {
        {list(57, "BANDS"), knob(58, "BAND WIDTH"), knob(59, "TILT")},
        {knob(60, "SPREAD"), list(61, "PATCH"), knob(62, "PATCH AMOUNT")},
        {knob(63, "STRETCH"), knob(64, "RING ON"), knob(65, "MOTION")}},
     {66, 66, 66}},
    {"FILTER 2", Side::Dark, 3, {
        {knob(66, "MOTION RATE"), list(67, "MOTION SYNC"), list(68, "MOTION SHAPE")},
        {knob(69, "SHIFTER"), knob(70, "SHIFTER HZ"), knob(71, "SHIFTER REPEAT")},
        {knob(72, "SHIFTER WIDE"), none(), none()}},
     {66, 66, 66}},
    {"BANDS", Side::Dark, 3, {
        {knob(73, "1"), knob(74, "2"), knob(75, "3")},
        {knob(76, "4"), knob(77, "5"), knob(78, "6")},
        {knob(79, "7"), knob(80, "8"), knob(81, "9")}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 73, 9},
    {"BANDS 2", Side::Dark, 3, {
        {knob(82, "10"), knob(83, "11"), knob(84, "12")},
        {knob(85, "13"), knob(86, "14"), knob(87, "15")},
        {knob(88, "16"), none(), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 82, 7},
    {"SYNTH", Side::Dark, 3, {
        {list(89, "OSC 1 WAVE"), list(90, "OSC 1 OCTAVE"), knob(91, "OSC 1 SHAPE")},
        {knob(92, "OSC 1 LEVEL"), list(93, "OSC 2 WAVE"), knob(94, "OSC 2 SEMI")},
        {knob(95, "OSC 2 DETUNE"), knob(96, "OSC 2 LEVEL"), knob(97, "SUB")}},
     {66, 66, 66}},
    {"SYNTH 2", Side::Dark, 3, {
        {knob(98, "NOISE"), knob(99, "RING MOD"), knob(100, "FAT")},
        {knob(101, "ATTACK"), knob(102, "RELEASE"), knob(103, "GLIDE")},
        {choice(104, "KEYS", "Poly", "Mono", "Drone"), none(), none()}},
     {66, 66, 66}},
    {"PLAY", Side::Dark, 3, {
        {list(105, "CHORD"), list(106, "CHORD KEY"), list(107, "CHORD VOICING")},
        {knob(108, "CHORD STRUM"), knob(109, "VIBRATO"), knob(110, "VIBRATO RATE")},
        {knob(111, "VIBRATO DELAY"), list(112, "WHEEL"), list(113, "OCTAVE")}},
     {66, 66, 66}},
    {"PLAY 2", Side::Dark, 3, {
        {knob(114, "FINE TUNE"), list(115, "BEND"), knob(116, "VELOCITY")},
        {knob(117, "LOW"), knob(118, "HIGH"), knob(119, "WIDTH")},
        {knob(120, "DRIVE"), none(), none()}},
     {66, 66, 66}},
    {"SPACE", Side::Dark, 3, {
        {knob(122, "ENSEMBLE DEPTH"), knob(123, "ENSEMBLE SPEED"), knob(124, "ENSEMBLE TONE")},
        {knob(125, "PHASER"), knob(126, "PHASER RATE"), knob(127, "PHASER FDBK")},
        {knob(128, "PHASER COLOUR"), list(130, "ECHO TIME"), knob(131, "ECHO REPEAT")}},
     {66, 66, 66}},
    {"SPACE 2", Side::Dark, 2, {
        {knob(132, "ECHO TONE"), knob(134, "REVERB SIZE"), knob(135, "REVERB DAMP")},
        {knob(136, "REVERB MOD"), none(), none()}},
     {80, 80}},
    {"BENT", Side::Board, 3, {
        {choice(144, "BEND", "Stock", "Bent"), knob(137, "CROSS"), knob(138, "LEAK")},
        {knob(139, "HOWL"), knob(140, "STARVE"), knob(141, "XTAL")},
        {knob(142, "BIT ROT"), list(143, "ROM"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 19, 145, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

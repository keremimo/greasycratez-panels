// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Mixtapez, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(75, 76, 79), rgb(48, 48, 51), rgb(255, 255, 255), rgb(197, 197, 198), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(75, 76, 79), rgb(48, 48, 51), rgb(255, 255, 255), rgb(197, 197, 198), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(66, 33, 39), rgb(33, 17, 20), rgb(18, 9, 11), rgb(213, 206, 207), rgb(191, 180, 182), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
constexpr Files files {151, 143, 7, 150, 138, 139, 140, 141, 3};
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 91, 92, 93, 94, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(1, "CUTOFF"), knob(3, "REVERB"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"FILES", Side::Files, 1, {
        {knob(158, "BANK"), none(), list(43, "LOAD TO")}},
     {62}, -1, nullptr, 138, nullptr, false, -1, 0, &files},
    {"DECK", Side::Dark, 3, {
        {toggle(126, "HALF SPEED"), toggle(127, "TAPE STOP"), toggle(128, "REWIND")},
        {toggle(129, "SKIP NOW"), toggle(130, "FREEZE"), toggle(132, "PREVIOUS 1")},
        {toggle(133, "NEXT 1"), toggle(134, "PREVIOUS 2"), toggle(135, "NEXT 2")}},
     {46, 46, 46}},
    {"DECK 2", Side::Dark, 2, {
        {toggle(136, "PREVIOUS 3"), toggle(137, "NEXT 3"), knob(2, "AGE")},
        {list(4, "SOUND 1"), list(5, "SOUND 2"), list(6, "SOUND 3")}},
     {80, 80}},
    {"DECK 3", Side::Dark, 2, {
        {knob(7, "VARISPEED"), list(8, "SPEED 1"), list(9, "SPEED 2")},
        {list(10, "SPEED 3"), knob(98, "RELEASE"), none()}},
     {80, 80}},
    {"TRACKS", Side::Dark, 3, {
        {knob(11, "LEVEL 1"), knob(12, "TUNE 1"), knob(13, "FINE 1")},
        {knob(14, "PAN 1"), knob(15, "LEVEL 2"), knob(16, "TUNE 2")},
        {knob(17, "FINE 2"), knob(18, "PAN 2"), knob(19, "LEVEL 3")}},
     {66, 66, 66}},
    {"TRACKS 2", Side::Dark, 3, {
        {knob(20, "TUNE 3"), knob(21, "FINE 3"), knob(22, "PAN 3")},
        {list(23, "VOICING"), knob(24, "GLIDE"), knob(25, "VELOCITY")},
        {knob(26, "BEND RANGE"), none(), none()}},
     {66, 66, 66}},
    {"SHAPE", Side::Dark, 3, {
        {list(27, "PLAYS 1"), knob(28, "THICK 1"), knob(29, "STRETCH 1")},
        {knob(30, "START 1"), list(31, "PLAYS 2"), knob(32, "THICK 2")},
        {knob(33, "STRETCH 2"), knob(34, "START 2"), list(35, "PLAYS 3")}},
     {66, 66, 66}},
    {"SHAPE 2", Side::Dark, 3, {
        {knob(36, "THICK 3"), knob(37, "STRETCH 3"), knob(38, "START 3")},
        {knob(39, "VIBRATO"), knob(40, "VIBRATO RATE"), knob(41, "DRIFT")},
        {knob(42, "WIDTH"), none(), none()}},
     {66, 66, 66}},
    {"LOAD", Side::Dark, 1, {
        {toggle(142, "LOAD FOLDER"), toggle(131, "LOCK SOUNDS"), knob(44, "BROWSE")}},
     {90}},
    {"PRINT", Side::Dark, 3, {
        {knob(45, "ROOT 1"), list(46, "PITCHING 1"), list(47, "FILL 1")},
        {knob(48, "CUT IN 1"), knob(49, "ROOT 2"), list(50, "PITCHING 2")},
        {list(51, "FILL 2"), knob(52, "CUT IN 2"), knob(53, "ROOT 3")}},
     {66, 66, 66}},
    {"PRINT 2", Side::Dark, 2, {
        {list(54, "PITCHING 3"), list(55, "FILL 3"), knob(56, "CUT IN 3")},
        {knob(57, "PRINT COLOUR"), none(), none()}},
     {80, 80}},
    {"MEDIA", Side::Dark, 3, {
        {knob(58, "WOBBLE"), knob(59, "CRINKLE"), knob(60, "HISS")},
        {knob(61, "WEAR"), knob(62, "TRACKING"), knob(63, "STATIC")},
        {knob(64, "BUZZ"), knob(65, "SMEAR"), knob(66, "WARP")}},
     {66, 66, 66}},
    {"MEDIA 2", Side::Dark, 3, {
        {knob(67, "CRACKLE"), knob(68, "RUMBLE"), knob(69, "NEEDLE JUMP")},
        {knob(70, "SKIP"), list(71, "SKIP LENGTH"), knob(72, "READ ERRORS")},
        {knob(73, "OLD CONVERTER"), none(), none()}},
     {66, 66, 66}},
    {"MOTOR", Side::Dark, 3, {
        {knob(74, "STOP TIME"), knob(75, "REWIND SPEED"), knob(76, "FREEZE SIZE")},
        {list(77, "WHEEL TO"), list(78, "TAPE STOCK"), choice(79, "VHS SPEED", "SP", "LP", "EP")},
        {choice(80, "RECORD RPM", "33", "45", "78"), choice(81, "MAINS", "60 Hz", "50 Hz"), list(82, "SKIP GRID")}},
     {66, 66, 66}},
    {"MOTOR 2", Side::Dark, 2, {
        {list(83, "SKIP KIND"), knob(84, "SKIP CHOP"), knob(85, "NOISE LEVEL")},
        {choice(86, "NOISE WHEN", "Playing", "Always"), knob(87, "NOISE TONE"), none()}},
     {80, 80}},
    {"SYNTH", Side::Dark, 1, {
        {knob(88, "RESONANCE"), knob(89, "ENVELOPE"), knob(90, "HIGH PASS")}},
     {90}},
    {"SYNTH 2", Side::Dark, 2, {
        {knob(91, "ATTACK"), knob(92, "DECAY"), knob(93, "SUSTAIN")},
        {knob(94, "RELEASE"), none(), none()}},
     {66, 66}, -1, env0, 64},
    {"SYNTH 3", Side::Dark, 3, {
        {knob(95, "ATTACK"), knob(96, "DECAY"), knob(97, "SUSTAIN")},
        {list(99, "LFO RATE"), knob(100, "LFO DEPTH"), list(101, "LFO SHAPE")},
        {list(102, "LFO TO"), none(), none()}},
     {66, 66, 66}},
    {"ARP", Side::Dark, 2, {
        {list(103, "PATTERN 1"), list(104, "RATE 1"), list(105, "OCTAVES 1")},
        {knob(106, "GATE 1"), list(107, "PATTERN 2"), list(108, "RATE 2")}},
     {80, 80}},
    {"ARP 2", Side::Dark, 2, {
        {list(109, "OCTAVES 2"), knob(110, "GATE 2"), knob(111, "SWING")},
        {toggle(112, "HOLD"), knob(113, "STEP FILTER"), list(114, "STEP SHAPE")}},
     {80, 80}},
    {"SPACE", Side::Dark, 2, {
        {knob(115, "DRIVE"), knob(116, "BASS"), knob(117, "TREBLE")},
        {knob(118, "CHORUS"), knob(119, "ECHO"), list(120, "ECHO TIME")}},
     {80, 80}},
    {"SPACE 2", Side::Dark, 2, {
        {knob(121, "ECHO REPEATS"), knob(122, "ECHO TONE"), knob(123, "REVERB SIZE")},
        {knob(124, "REVERB DAMP"), knob(125, "SHIMMER"), none()}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 23, 159, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Pondz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(36, 45, 60), rgb(16, 23, 35), rgb(255, 255, 255), rgb(186, 189, 193), rgb(188, 80, 113), rgb(255, 255, 255)},
    {rgb(36, 45, 60), rgb(16, 23, 35), rgb(255, 255, 255), rgb(186, 189, 193), rgb(188, 80, 113), rgb(255, 255, 255)},
    {rgb(52, 22, 32), rgb(27, 11, 16), rgb(15, 6, 9), rgb(210, 204, 206), rgb(186, 176, 179), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(188, 80, 113)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(52, "TONE"), knob(57, "REVERB"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"POND", Side::Dark, 1, {
        {knob(64, "POND X"), knob(65, "POND Y"), toggle(66, "CALM")}},
     {90}},
    {"CHORDS", Side::Dark, 3, {
        {list(1, "ENGINE"), knob(2, "SHAPE"), knob(3, "COLOR")},
        {knob(4, "LEVEL"), knob(5, "BRIGHT"), knob(6, "MOTION")},
        {list(7, "OCTAVE"), knob(8, "SPREAD"), knob(9, "ATTACK")}},
     {66, 66, 66}},
    {"CHORDS 2", Side::Dark, 3, {
        {knob(10, "CHORD LENGTH"), knob(11, "CHORD RELEASE"), knob(12, "STRUM")},
        {knob(13, "BASS"), knob(14, "DRONE"), knob(15, "AIR")},
        {knob(16, "DUCK"), none(), none()}},
     {66, 66, 66}},
    {"FLOW", Side::Dark, 3, {
        {list(17, "KEY"), list(18, "MOOD"), knob(19, "LUSH")},
        {list(20, "CHORD NOTES"), list(21, "FLOW"), list(22, "PACE")},
        {list(23, "PATH"), knob(24, "WANDER"), knob(25, "RETURNS")}},
     {66, 66, 66}},
    {"FLOW 2", Side::Dark, 3, {
        {list(26, "RETURN TIME"), knob(27, "EVOLVE"), knob(28, "SOFTEN")},
        {list(29, "SNAP"), list(30, "DRAG"), knob(31, "REST")},
        {knob(32, "LOOSE"), none(), none()}},
     {66, 66, 66}},
    {"MELODY", Side::Dark, 3, {
        {list(33, "MELODY ENGINE"), knob(34, "MELODY SHAPE"), knob(35, "MELODY COLOR")},
        {knob(36, "MELODY LEVEL"), knob(37, "MELODY BRIGHT"), knob(38, "MELODY MOTION")},
        {list(39, "MELODY OCTAVE"), knob(40, "TOUCH SENSE"), knob(41, "MELODY ATTACK")}},
     {66, 66, 66}},
    {"MELODY 2", Side::Dark, 3, {
        {knob(42, "MELODY SUS"), knob(43, "MELODY REL"), knob(44, "GLIDE")},
        {list(45, "KEYS"), choice(46, "LOW KEYS", "Melody", "Chords"), choice(47, "MELODY VOICE", "Poly", "Mono")},
        {knob(48, "KEY RETURNS"), none(), none()}},
     {66, 66, 66}},
    {"SPACE", Side::Dark, 3, {
        {knob(49, "CHORUS"), knob(50, "WOW"), knob(51, "GLOW")},
        {knob(53, "ECHO"), list(54, "ECHO TIME"), knob(55, "ECHO REPEATS")},
        {knob(56, "ECHO TONE"), knob(58, "REVERB SIZE"), knob(59, "REVERB DAMP")}},
     {66, 66, 66}},
    {"SPACE 2", Side::Dark, 2, {
        {knob(60, "SHIMMER"), knob(61, "WIDTH"), knob(62, "LOW CUT")},
        {list(63, "BEND RANGE"), none(), none()}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 10, 67, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

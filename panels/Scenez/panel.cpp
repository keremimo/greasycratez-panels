// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Scenez, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(40, 40, 40), rgb(19, 19, 19), rgb(255, 255, 255), rgb(188, 188, 188), rgb(152, 123, 77), rgb(16, 16, 18)},
    {rgb(40, 40, 40), rgb(19, 19, 19), rgb(255, 255, 255), rgb(188, 188, 188), rgb(152, 123, 77), rgb(16, 16, 18)},
    {rgb(53, 20, 25), rgb(27, 10, 13), rgb(15, 6, 7), rgb(211, 203, 204), rgb(186, 175, 177), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(14, "BRIGHT"), knob(16, "SPACE"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"SCENE", Side::Dark, 3, {
        {list(1, "MOOD"), list(97, "JUMP"), toggle(90, "NEW SCENE")},
        {toggle(91, "SHUFFLE"), list(2, "ROOT"), list(3, "VARIATION")},
        {list(4, "COMPLEXITY"), list(5, "DURATION"), choice(6, "MODE", "Loop", "Evolve")}},
     {66, 66, 66}},
    {"SCENE 2", Side::Dark, 3, {
        {list(7, "LENGTH"), knob(8, "SEED"), knob(9, "PAD")},
        {toggle(92, "LOCK PAD"), knob(10, "BASS"), toggle(93, "LOCK BASS")},
        {knob(11, "AIR"), toggle(94, "LOCK AIR"), knob(12, "PLACE")}},
     {66, 66, 66}},
    {"SCENE 3", Side::Dark, 2, {
        {toggle(95, "LOCK PLACE"), knob(13, "SHIMMER"), toggle(96, "LOCK SHIMMER")},
        {knob(15, "MOTION"), none(), none()}},
     {80, 80}},
    {"LAYERS", Side::Dark, 2, {
        {list(17, "PAD SOUND"), list(18, "BASS SOUND"), list(19, "AIR SOUND")},
        {list(20, "PLACE SOUND"), knob(21, "PAD TONE"), knob(22, "BASS TONE")}},
     {80, 80}},
    {"LAYERS 2", Side::Dark, 2, {
        {knob(23, "AIR TONE"), knob(24, "PLACE TONE"), knob(25, "PAD MOVE")},
        {knob(26, "BASS MOVE AMT"), knob(27, "AIR MOVE"), knob(28, "PLACE MOVE")}},
     {80, 80}},
    {"MOTION", Side::Dark, 3, {
        {list(29, "PAD SPEED"), list(30, "BASS SPEED"), list(31, "AIR SPEED")},
        {list(32, "PLACE SPEED"), knob(33, "PAD SWEEP"), knob(34, "BASS SWEEP")},
        {knob(35, "AIR SWEEP"), knob(36, "PLACE SWEEP"), list(37, "SHIMMER SOUND")}},
     {66, 66, 66}},
    {"MOTION 2", Side::Dark, 3, {
        {list(38, "SHIMMER RATE"), knob(39, "SHIMMER TONE"), knob(40, "SHIMMER SPREAD")},
        {knob(41, "SWELL"), knob(42, "DRIFT"), knob(43, "GUST")},
        {knob(44, "PULSE"), none(), none()}},
     {66, 66, 66}},
    {"CHORDS", Side::Dark, 3, {
        {list(45, "PHRASE"), knob(46, "HOME"), knob(47, "SURPRISE")},
        {knob(48, "COLOUR"), knob(49, "SPREAD"), list(50, "REGISTER")},
        {knob(51, "VOICE GLIDE"), knob(52, "SUSPEND"), knob(53, "ATTACK")}},
     {66, 66, 66}},
    {"CHORDS 2", Side::Dark, 3, {
        {knob(54, "RELEASE"), knob(55, "STRUM"), knob(56, "LOOSE")},
        {list(57, "BASS WAY"), list(58, "BASS OCTAVE"), knob(59, "BASS GLIDE")},
        {list(60, "BASS RHYTHM"), none(), none()}},
     {66, 66, 66}},
    {"SPACE", Side::Dark, 3, {
        {list(61, "MIX TYPE"), knob(62, "DRIVE"), knob(63, "SMOOTH")},
        {knob(64, "WIDTH"), knob(65, "ECHO"), list(66, "ECHO TIME")},
        {knob(67, "REPEATS"), knob(68, "ECHO TONE"), knob(69, "HALL SIZE")}},
     {66, 66, 66}},
    {"SPACE 2", Side::Dark, 2, {
        {knob(70, "HALL DAMP"), knob(71, "DREAM"), knob(72, "LOW CUT")},
        {knob(73, "CHORUS"), knob(74, "WOW"), none()}},
     {80, 80}},
    {"KEYS", Side::Dark, 3, {
        {list(75, "KEYS"), list(76, "LOW KEYS"), knob(77, "SPLIT")},
        {choice(78, "SNAP", "Mood", "Chord", "Off"), list(79, "MELODY SOUND"), list(98, "MORE MELODY")},
        {knob(80, "MELODY LEVEL"), list(81, "MELODY OCTAVE"), knob(83, "MELODY ATTACK")}},
     {66, 66, 66}},
    {"KEYS 2", Side::Dark, 3, {
        {knob(84, "MELODY REL"), knob(85, "MELODY GLIDE"), knob(86, "VELOCITY")},
        {list(87, "BEND RANGE"), list(88, "WHEEL"), list(89, "PRESSURE")},
        {knob(82, "MELODY ECHO"), none(), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 14, 99, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

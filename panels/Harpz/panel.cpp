// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Harpz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(70, 59, 53), rgb(44, 34, 30), rgb(255, 255, 255), rgb(196, 192, 191), rgb(203, 163, 91), rgb(16, 16, 18)},
    {rgb(70, 59, 53), rgb(44, 34, 30), rgb(255, 255, 255), rgb(196, 192, 191), rgb(203, 163, 91), rgb(16, 16, 18)},
    {rgb(64, 27, 29), rgb(33, 14, 15), rgb(18, 8, 8), rgb(213, 205, 205), rgb(190, 177, 178), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(203, 163, 91)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(1, "FINGER"), knob(2, "PLACE"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PLAY", Side::Dark, 2, {
        {list(60, "D PEDAL"), list(61, "C PEDAL"), list(62, "B PEDAL")},
        {list(63, "E PEDAL"), list(64, "F PEDAL"), list(65, "G PEDAL")}},
     {80, 80}},
    {"PLAY 2", Side::Dark, 2, {
        {list(66, "A PEDAL"), list(56, "TUNING"), list(57, "ROOT")},
        {list(3, "TECHNIQUE"), list(30, "HARP"), none()}},
     {80, 80}},
    {"KNOBS", Side::Dark, 2, {
        {knob(4, "TOUCH TONE"), knob(5, "RING"), knob(6, "HALO")},
        {knob(7, "SHINE"), knob(8, "LET RING"), list(9, "KEY PLAY")}},
     {80, 80}},
    {"KNOBS 2", Side::Dark, 2, {
        {knob(10, "RUN SPEED"), knob(11, "RUN LENGTH"), knob(12, "CHORD ROLL")},
        {knob(13, "WIND"), knob(75, "ECHO"), knob(79, "HALL")}},
     {80, 80}},
    {"STRINGS", Side::Dark, 3, {
        {list(14, "STRINGS"), knob(15, "GAUGE"), knob(16, "STIFFNESS")},
        {knob(17, "AGE"), knob(18, "FINGER NOISE"), knob(19, "PLUCK ANGLE")},
        {knob(20, "PITCH GLIDE"), knob(21, "BUZZ"), knob(22, "TOUCH CURVE")}},
     {66, 66, 66}},
    {"STRINGS 2", Side::Dark, 3, {
        {knob(23, "DYNAMICS"), knob(24, "PLACE BY TOUCH"), knob(25, "HUMAN")},
        {knob(26, "BEATING"), knob(27, "BLOOM"), knob(28, "VIBRATO")},
        {knob(29, "ENDLESS"), none(), none()}},
     {66, 66, 66}},
    {"HARP", Side::Dark, 3, {
        {knob(31, "BODY"), knob(32, "SIZE"), knob(33, "TIGHT")},
        {knob(34, "STRING ANGLE"), knob(35, "KNOCK"), knob(36, "BASS")},
        {knob(37, "TREBLE"), knob(38, "HALO RING"), knob(39, "HALO TONE")}},
     {66, 66, 66}},
    {"HARP 2", Side::Dark, 2, {
        {knob(40, "HALO WIDTH"), knob(41, "GUSTS"), knob(42, "WIND HEIGHT")},
        {list(43, "WIND PLAYS"), none(), none()}},
     {80, 80}},
    {"GLISS", Side::Dark, 2, {
        {knob(44, "RUN CURVE"), list(45, "RUN END"), knob(46, "RUN SWELL")},
        {list(47, "RUN SYNC"), choice(48, "KEY UP", "Stops Run", "Runs On"), list(49, "ROLL ORDER")}},
     {80, 80}},
    {"GLISS 2", Side::Dark, 2, {
        {knob(50, "WHISPER RATE"), knob(51, "WHISPER TONE"), list(52, "LOW STRING")},
        {knob(53, "STRUM FORCE"), list(54, "HARD NOTES"), knob(55, "HARD FROM")}},
     {80, 80}},
    {"TUNING", Side::Dark, 2, {
        {choice(58, "KEYS", "Chromatic", "Harp"), knob(59, "FINE TUNE"), knob(67, "TRANSPOSE")},
        {list(68, "BEND"), list(69, "MOD WHEEL"), knob(70, "PEDAL SLIDE")}},
     {80, 80}},
    {"SPACE", Side::Dark, 3, {
        {list(71, "CHORUS TYPE"), knob(72, "CHORUS RATE"), knob(73, "CHORUS DEPTH")},
        {knob(74, "CHORUS"), list(76, "ECHO TIME"), knob(77, "ECHO REPEAT")},
        {knob(78, "ECHO TONE"), knob(80, "HALL SIZE"), knob(81, "HALL DAMP")}},
     {66, 66, 66}},
    {"SPACE 2", Side::Dark, 2, {
        {knob(82, "HALL AIR"), knob(83, "WARMTH"), knob(84, "STRING SPREAD")},
        {knob(85, "WIDTH"), none(), none()}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 14, 86, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Gloomz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(41, 40, 41), rgb(20, 19, 20), rgb(255, 255, 255), rgb(188, 188, 188), rgb(240, 134, 89), rgb(16, 16, 18)},
    {rgb(41, 40, 41), rgb(20, 19, 20), rgb(255, 255, 255), rgb(188, 188, 188), rgb(240, 134, 89), rgb(16, 16, 18)},
    {rgb(54, 20, 25), rgb(27, 10, 13), rgb(15, 6, 7), rgb(211, 203, 204), rgb(187, 175, 177), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(240, 134, 89)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 41, 42, 43, 44, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(10, "CUTOFF"), knob(11, "RESONANCE"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"GLOOM", Side::Dark, 3, {
        {knob(84, "PUCK ACROSS"), knob(85, "PUCK UP"), toggle(90, "SCARE")},
        {toggle(91, "DICE"), toggle(92, "LOCK A"), toggle(93, "LOCK B")},
        {toggle(94, "LOCK C"), toggle(95, "LOCK D"), knob(1, "DREAD")}},
     {66, 46, 66}},
    {"GLOOM 2", Side::Dark, 3, {
        {knob(2, "ABYSS"), knob(3, "SHATTER"), knob(4, "ROT")},
        {knob(5, "LAYER A"), knob(6, "LAYER B"), knob(7, "LAYER C")},
        {knob(8, "LAYER D"), knob(9, "SUB"), knob(12, "DRIVE")}},
     {66, 66, 66}},
    {"GLOOM 3", Side::Dark, 2, {
        {knob(13, "CIRCLE"), knob(14, "PULSE"), knob(15, "ATTACK")},
        {knob(16, "RELEASE"), none(), none()}},
     {80, 80}},
    {"LAYERS", Side::Dark, 3, {
        {list(17, "SOURCE A"), knob(18, "PITCH A"), knob(19, "TONE A")},
        {knob(20, "AGE A"), list(21, "SOURCE B"), knob(22, "PITCH B")},
        {knob(23, "TONE B"), knob(24, "AGE B"), list(25, "SOURCE C")}},
     {66, 66, 66}},
    {"LAYERS 2", Side::Dark, 3, {
        {knob(26, "PITCH C"), knob(27, "TONE C"), knob(28, "AGE C")},
        {list(29, "SOURCE D"), knob(30, "PITCH D"), knob(31, "TONE D")},
        {knob(32, "AGE D"), none(), none()}},
     {66, 66, 66}},
    {"SHAPE", Side::Dark, 3, {
        {knob(33, "ENV AMOUNT"), choice(34, "FILTER TYPE", "Low", "Band", "High"), knob(35, "CUTOFF 2")},
        {knob(36, "RESO 2"), choice(37, "TYPE 2", "Low", "Band", "High"), choice(38, "ROUTING", "Series", "Parallel")},
        {knob(39, "DECAY"), knob(40, "SUSTAIN"), none()}},
     {66, 66, 66}},
    {"SHAPE 2", Side::Dark, 2, {
        {knob(41, "ATTACK"), knob(42, "DECAY"), knob(43, "SUSTAIN")},
        {knob(44, "RELEASE"), none(), none()}},
     {66, 66}, -1, env0, 64},
    {"KEYS", Side::Dark, 2, {
        {knob(45, "GLIDE"), knob(46, "BEND RANGE"), knob(47, "VELOCITY")},
        {list(48, "VOICES"), list(49, "MOD WHEEL"), list(50, "AFTERTOUCH")}},
     {80, 80}},
    {"KEYS 2", Side::Dark, 2, {
        {list(51, "SCARE KEY"), list(52, "SUB SHAPE"), list(53, "SUB OCTAVE")},
        {knob(54, "SUB DROP"), none(), none()}},
     {80, 80}},
    {"PULSE", Side::Dark, 3, {
        {list(57, "PATTERN"), list(55, "PULSE RATE"), knob(56, "SWING")},
        {knob(58, "EDGE"), choice(59, "PULSE SHAPE", "Pump", "Gate", "Thud"), list(60, "PULSE ON")},
        {knob(61, "SCARE LEVEL"), knob(62, "SCARE TONE"), list(63, "RISER")}},
     {66, 66, 66}},
    {"MACRO", Side::Dark, 3, {
        {knob(64, "PACKET"), knob(65, "CRUSH"), knob(66, "WAVE")},
        {knob(67, "WAVE RATE"), choice(68, "ROT KIND", "Warm", "Fold", "Crush"), knob(69, "NOISE")},
        {knob(70, "CHAOS"), knob(71, "BITS"), knob(72, "CIRCLE RATE")}},
     {66, 66, 66}},
    {"MACRO 2", Side::Dark, 3, {
        {knob(73, "CIRCLE DEPTH"), knob(74, "FLUTTER"), knob(75, "CIRCLE FEED")},
        {list(76, "ECHO TIME"), knob(77, "ECHO REPEAT"), knob(78, "ABYSS SIZE")},
        {knob(79, "ABYSS DARK"), none(), none()}},
     {66, 66, 66}},
    {"SPACE", Side::Dark, 3, {
        {knob(80, "HALL"), knob(81, "HALL SIZE"), knob(82, "HALL DAMP")},
        {knob(83, "PRE-DELAY"), knob(86, "ORBIT"), knob(87, "WIDTH")},
        {knob(88, "TONE"), knob(89, "WEIGHT"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 14, 96, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

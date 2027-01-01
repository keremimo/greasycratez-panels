// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Dronez, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(52, 76, 84), rgb(29, 49, 55), rgb(255, 255, 255), rgb(190, 197, 200), rgb(167, 123, 96), rgb(16, 16, 18)},
    {rgb(52, 76, 84), rgb(29, 49, 55), rgb(255, 255, 255), rgb(190, 197, 200), rgb(167, 123, 96), rgb(16, 16, 18)},
    {rgb(58, 34, 40), rgb(29, 17, 21), rgb(16, 9, 12), rgb(212, 206, 208), rgb(188, 180, 182), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(62, "CUTOFF"), knob(63, "RESONANCE"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PLAY", Side::Dark, 3, {
        {knob(57, "WANDER"), knob(105, "GLASS LIFT"), choice(99, "GLASS UP", "Cross", "Feed")},
        {list(6, "SOURCE A"), list(7, "RATIO A"), toggle(101, "STATION A ON")},
        {list(10, "SOURCE B"), list(11, "RATIO B"), toggle(102, "STATION B ON")}},
     {66, 66, 66}},
    {"PLAY 2", Side::Dark, 3, {
        {list(14, "SOURCE C"), list(15, "RATIO C"), toggle(103, "STATION C ON")},
        {list(18, "SOURCE D"), list(19, "RATIO D"), toggle(104, "STATION D ON")},
        {toggle(100, "STILL"), toggle(96, "HOLD"), list(1, "ROOT")}},
     {66, 66, 66}},
    {"PLAY 3", Side::Dark, 3, {
        {list(2, "RATIO SET"), knob(3, "RISE"), knob(4, "FALL")},
        {knob(55, "DRIFT"), knob(42, "CROSS"), knob(5, "COLOUR")},
        {knob(86, "HAZE"), none(), none()}},
     {66, 66, 66}},
    {"TUNE", Side::Dark, 3, {
        {list(8, "OCTAVE A"), knob(9, "BEAT A"), list(12, "OCTAVE B")},
        {knob(13, "BEAT B"), list(16, "OCTAVE C"), knob(17, "BEAT C")},
        {list(20, "OCTAVE D"), knob(21, "BEAT D"), none()}},
     {66, 66, 66}},
    {"REEDS", Side::Dark, 3, {
        {knob(22, "COLOUR A"), knob(23, "LEVEL A"), knob(24, "DRIFT A")},
        {knob(25, "FLOOR A"), knob(26, "COLOUR B"), knob(27, "LEVEL B")},
        {knob(28, "DRIFT B"), knob(29, "FLOOR B"), knob(30, "COLOUR C")}},
     {66, 66, 66}},
    {"REEDS 2", Side::Dark, 3, {
        {knob(31, "LEVEL C"), knob(32, "DRIFT C"), knob(33, "FLOOR C")},
        {knob(34, "COLOUR D"), knob(35, "LEVEL D"), knob(36, "DRIFT D")},
        {knob(37, "FLOOR D"), none(), none()}},
     {66, 66, 66}},
    {"CROSS", Side::Dark, 3, {
        {knob(38, "FM A"), knob(39, "FM B"), knob(40, "FM C")},
        {knob(41, "FM D"), knob(43, "FEED"), knob(44, "FEED TONE")},
        {choice(45, "ROUTING", "Ring", "Pairs"), knob(46, "BUZZ"), knob(47, "PLUCK CYCLE")}},
     {66, 66, 66}},
    {"CROSS 2", Side::Dark, 2, {
        {knob(48, "STRIKES"), knob(49, "STAIR"), knob(50, "SWARM SPREAD")},
        {list(51, "UNDER"), knob(52, "WIND FOCUS"), knob(53, "BELLOWS")}},
     {80, 80}},
    {"WEATHER", Side::Dark, 2, {
        {knob(54, "SEASON"), knob(56, "TIDE"), knob(58, "GATHER")},
        {knob(59, "PACE"), knob(60, "CROSS TALK"), knob(61, "SWELL")}},
     {80, 80}},
    {"FILTER", Side::Dark, 2, {
        {knob(64, "SPLIT"), choice(65, "SHAPE", "Low", "Band", "Twin"), knob(66, "SWEEP DEPTH")},
        {knob(67, "SWEEP RATE"), knob(68, "THROAT"), knob(69, "VOWEL")}},
     {80, 80}},
    {"DELAY", Side::Dark, 2, {
        {knob(70, "TIME A"), knob(71, "TIME B"), knob(72, "REPEATS")},
        {knob(73, "DELAY"), knob(74, "BEND DEPTH"), knob(75, "BEND RATE")}},
     {80, 80}},
    {"DELAY 2", Side::Dark, 2, {
        {knob(76, "CROSS FEED"), knob(77, "DELAY TONE"), knob(78, "DRIVE")},
        {knob(79, "FOLD"), knob(80, "RUST"), knob(81, "TOP")}},
     {80, 80}},
    {"SPACE", Side::Dark, 2, {
        {knob(82, "HALL"), knob(83, "SIZE"), knob(84, "DAMP")},
        {knob(85, "PRE-DELAY"), knob(87, "HAZE LENGTH"), knob(88, "HAZE TONE")}},
     {80, 80}},
    {"SPACE 2", Side::Dark, 2, {
        {toggle(89, "FREEZE"), knob(90, "WIDTH"), knob(91, "LOW CUT")},
        {knob(92, "TONE"), none(), none()}},
     {80, 80}},
    {"KEYS", Side::Dark, 2, {
        {list(93, "KEYS"), knob(94, "GLIDE"), list(95, "BEND RANGE")},
        {knob(97, "VELOCITY"), list(98, "MOD WHEEL"), none()}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 16, 106, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

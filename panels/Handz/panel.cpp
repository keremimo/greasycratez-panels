// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Handz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(209, 168, 141), rgb(169, 136, 113), rgb(16, 16, 18), rgb(40, 35, 33), rgb(121, 63, 51), rgb(255, 255, 255)},
    {rgb(209, 168, 141), rgb(169, 136, 113), rgb(16, 16, 18), rgb(40, 35, 33), rgb(121, 63, 51), rgb(255, 255, 255)},
    {rgb(111, 60, 53), rgb(56, 30, 27), rgb(31, 16, 15), rgb(223, 212, 211), rgb(206, 189, 186), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(158, 80, 62)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(8, "ROOM"), knob(5, "SKIN"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PLAY", Side::Dark, 2, {
        {list(1, "SEAT A"), list(2, "SEAT B"), list(3, "SEAT C")},
        {list(4, "SEAT D"), knob(6, "RING"), knob(7, "PRESS DEPTH")}},
     {80, 80}},
    {"SEATS", Side::Dark, 3, {
        {knob(9, "A TUNE"), knob(10, "A RING"), knob(11, "A LEVEL")},
        {knob(12, "A PAN"), knob(13, "B TUNE"), knob(14, "B RING")},
        {knob(15, "B LEVEL"), knob(16, "B PAN"), knob(17, "C TUNE")}},
     {66, 66, 66}},
    {"SEATS 2", Side::Dark, 3, {
        {knob(18, "C RING"), knob(19, "C LEVEL"), knob(20, "C PAN")},
        {knob(21, "D TUNE"), knob(22, "D RING"), knob(23, "D LEVEL")},
        {knob(24, "D PAN"), none(), none()}},
     {66, 66, 66}},
    {"SKIN", Side::Dark, 3, {
        {knob(25, "A SKIN"), knob(26, "A SPOT"), knob(27, "A DAMP")},
        {knob(28, "A BODY"), knob(29, "B SKIN"), knob(30, "B SPOT")},
        {knob(31, "B DAMP"), knob(32, "B BODY"), knob(33, "C SKIN")}},
     {66, 66, 66}},
    {"SKIN 2", Side::Dark, 3, {
        {knob(34, "C SPOT"), knob(35, "C DAMP"), knob(36, "C BODY")},
        {knob(37, "D SKIN"), knob(38, "D SPOT"), knob(39, "D DAMP")},
        {knob(40, "D BODY"), none(), none()}},
     {66, 66, 66}},
    {"PRESS", Side::Dark, 3, {
        {knob(41, "PRESS GLIDE"), choice(42, "MOD WHEEL", "Press", "Roll", "Off"), choice(43, "AFTERTOUCH", "Press", "Off")},
        {choice(44, "ROLL", "Off", "Press", "Hold"), knob(45, "ROLL SPEED"), knob(46, "ROLL LOOSE")},
        {knob(47, "FLAM"), knob(48, "HAND MATCH"), knob(49, "HUMAN")}},
     {66, 66, 66}},
    {"PRESS 2", Side::Dark, 2, {
        {knob(50, "DYNAMICS"), knob(51, "TOUCH CURVE"), list(52, "KEYS SEAT")},
        {list(53, "KEYS STROKE"), knob(54, "TRANSPOSE"), knob(55, "FINE TUNE")}},
     {80, 80}},
    {"CIRCLE", Side::Dark, 3, {
        {list(56, "PATTERN"), list(57, "START"), choice(58, "TEMPO SYNC", "Song", "Own")},
        {knob(59, "OWN TEMPO"), knob(60, "DENSITY"), knob(61, "SWING")},
        {knob(62, "FEEL"), list(63, "FILL"), knob(64, "LOOSE")}},
     {66, 66, 66}},
    {"CIRCLE 2", Side::Dark, 3, {
        {knob(65, "GROOVE LEVEL"), knob(66, "ACCENT"), knob(67, "LEAN")},
        {choice(68, "MUTE A", "Play", "Mute"), choice(69, "MUTE B", "Play", "Mute"), choice(70, "MUTE C", "Play", "Mute")},
        {choice(71, "MUTE D", "Play", "Mute"), none(), none()}},
     {66, 66, 66}},
    {"TABLE", Side::Dark, 3, {
        {knob(72, "SYMPATHY"), knob(73, "THUMP"), knob(74, "TABLE TONE")},
        {knob(75, "WIDTH"), knob(76, "CLOSE MIC"), knob(77, "ROOM MICS")},
        {knob(78, "DISTANCE"), knob(79, "WEIGHT"), none()}},
     {66, 66, 66}},
    {"COLOUR", Side::Dark, 3, {
        {knob(80, "DRIVE"), knob(81, "BASS"), knob(82, "TREBLE")},
        {knob(83, "SQUEEZE"), knob(84, "TAPE"), knob(85, "WOW")},
        {knob(86, "HISS"), knob(87, "HIGH CUT"), none()}},
     {66, 66, 66}},
    {"SPACE", Side::Dark, 3, {
        {knob(88, "ROOM SIZE"), knob(89, "ROOM DAMP"), knob(90, "ROOM AIR")},
        {knob(91, "ECHO"), list(92, "ECHO TIME"), knob(93, "ECHO REPEAT")},
        {knob(94, "ECHO TONE"), knob(95, "STEREO"), none()}},
     {66, 66, 66}},
    {"PADS", Side::Dark, 1, {
        {list(96, "LEARN"), none(), none()}},
     {90}}};
constexpr Spec panel {&theme, pages, 14, 97, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

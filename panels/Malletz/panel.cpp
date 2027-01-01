// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Malletz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(212, 201, 183), rgb(163, 154, 139), rgb(16, 16, 18), rgb(40, 39, 38), rgb(129, 74, 60), rgb(255, 255, 255)},
    {rgb(212, 201, 183), rgb(163, 154, 139), rgb(16, 16, 18), rgb(40, 39, 38), rgb(129, 74, 60), rgb(255, 255, 255)},
    {rgb(116, 79, 76), rgb(59, 40, 39), rgb(32, 22, 21), rgb(224, 216, 216), rgb(208, 195, 194), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(3, "MORPH"), knob(101, "ROOM"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PLAY", Side::Dark, 3, {
        {list(1, "BAR A"), list(2, "BAR B"), knob(4, "MALLET")},
        {knob(5, "STRIKE POINT"), knob(6, "RING"), knob(7, "MOTOR")},
        {toggle(107, "MPE ON"), none(), none()}},
     {66, 66, 46}},
    {"MPE", Side::Dark, 3, {
        {toggle(106, "PARAMETER LOCK"), list(108, "ZONE"), list(109, "CHANNELS")},
        {knob(110, "BEND RANGE"), toggle(111, "PERF PARAM LOCK"), toggle(112, "PRESS ON")},
        {toggle(113, "SLIDE ON"), none(), none()}},
     {66, 66, 46}},
    {"BAR", Side::Dark, 3, {
        {knob(8, "OVERTONES"), knob(9, "OVERTONE RING"), knob(10, "OVERTONE TUNE")},
        {knob(11, "DEAD STROKE"), knob(12, "WEIGHT"), knob(13, "STICK")},
        {knob(14, "HARD BY TOUCH"), knob(15, "MALLET LEVEL"), knob(16, "MORPH BY TOUCH")}},
     {66, 66, 66}},
    {"BAR 2", Side::Dark, 3, {
        {knob(17, "MORPH BY KEY"), knob(18, "HUMAN"), knob(19, "POINT BY TOUCH")},
        {knob(20, "BOW"), knob(21, "BOW SWELL"), knob(22, "BOW GRIT")},
        {knob(23, "BOW EDGE"), none(), none()}},
     {66, 66, 66}},
    {"TUBE", Side::Dark, 3, {
        {knob(24, "TUBES"), knob(25, "TUBE TUNE"), knob(26, "TUBE RING")},
        {knob(27, "BUZZ"), knob(28, "BUZZ POINT"), knob(29, "BUZZ TONE")},
        {knob(30, "BUZZ GRAIN"), knob(31, "BOX"), knob(32, "BOX SIZE")}},
     {66, 66, 66}},
    {"TUBE 2", Side::Dark, 2, {
        {knob(33, "RATTLE"), knob(34, "RATTLE TONE"), knob(35, "MOTOR SPEED")},
        {list(36, "MOTOR SYNC"), knob(37, "MOTOR FANS"), none()}},
     {80, 80}},
    {"ROLL", Side::Dark, 3, {
        {choice(38, "ROLL", "Off", "Press", "Hold"), list(39, "ROLL STYLE"), knob(40, "ROLL SPEED")},
        {list(41, "ROLL SYNC"), knob(42, "ROLL SWELL"), knob(43, "ROLL LOOSE")},
        {knob(44, "ROLL LEVEL"), knob(45, "PRESS DEPTH"), knob(46, "FLAM")}},
     {66, 66, 66}},
    {"ROLL 2", Side::Dark, 3, {
        {knob(47, "RIPPLE"), knob(48, "HAND DAMP"), knob(49, "RELEASE")},
        {knob(50, "TOUCH CURVE"), knob(51, "DYNAMICS"), list(52, "MOD WHEEL")},
        {list(53, "BEND"), none(), none()}},
     {66, 66, 66}},
    {"WEAVE", Side::Dark, 3, {
        {toggle(54, "WEAVE"), list(55, "PATTERN"), list(56, "RATE")},
        {list(57, "OCTAVES"), list(58, "PARTNER"), list(59, "PARTNER VOICE")},
        {list(60, "PARTNER SHIFT"), knob(61, "PARTNER DRIFT"), knob(62, "SWING")}},
     {66, 66, 66}},
    {"WEAVE 2", Side::Dark, 2, {
        {knob(63, "ACCENT"), knob(64, "RESTS"), toggle(65, "LATCH")},
        {knob(66, "PARTNER LEVEL"), knob(67, "PARTNER MALLET"), knob(68, "STAGE")}},
     {80, 80}},
    {"KEYS", Side::Dark, 2, {
        {list(69, "TUNING"), list(70, "KEY"), knob(71, "TRANSPOSE")},
        {knob(72, "FINE TUNE"), knob(73, "AGE"), knob(74, "SERIAL NO.")}},
     {80, 80}},
    {"KEYS 2", Side::Dark, 2, {
        {knob(75, "KEY SPREAD"), list(76, "SCREEN OCTAVE"), knob(77, "HALO")},
        {knob(78, "HALO SWELL"), knob(79, "HALO SHADE"), list(80, "HALO OCTAVE")}},
     {80, 80}},
    {"COLOUR", Side::Dark, 3, {
        {knob(81, "DRIVE"), knob(82, "BASS"), knob(83, "TREBLE")},
        {knob(84, "SQUEEZE"), knob(85, "CHORUS"), list(86, "CHORUS TYPE")},
        {knob(87, "CHORUS RATE"), knob(88, "CHORUS DEPTH"), knob(89, "LO-FI")}},
     {66, 66, 66}},
    {"COLOUR 2", Side::Dark, 3, {
        {knob(90, "HIGH CUT"), knob(91, "WOW"), knob(92, "DUST")},
        {knob(93, "BIT CRUSH"), knob(94, "RATE CRUSH"), knob(95, "TAPE DRIVE")},
        {knob(96, "HISS"), none(), none()}},
     {66, 66, 66}},
    {"SPACE", Side::Dark, 3, {
        {knob(97, "ECHO"), list(98, "ECHO TIME"), knob(99, "ECHO REPEAT")},
        {knob(100, "ECHO TONE"), knob(102, "ROOM SIZE"), knob(103, "ROOM DAMP")},
        {knob(104, "ROOM AIR"), knob(105, "WIDTH"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 16, 114, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

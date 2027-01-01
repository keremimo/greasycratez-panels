// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Grandz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(219, 211, 199), rgb(168, 162, 152), rgb(16, 16, 18), rgb(55, 53, 53), rgb(101, 26, 28), rgb(255, 255, 255)},
    {rgb(219, 211, 199), rgb(168, 162, 152), rgb(16, 16, 18), rgb(55, 53, 53), rgb(101, 26, 28), rgb(255, 255, 255)},
    {rgb(118, 82, 82), rgb(60, 42, 42), rgb(33, 23, 23), rgb(225, 217, 217), rgb(208, 196, 196), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(3, "MORPH"), knob(8, "ROOM"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PLAY", Side::Dark, 3, {
        {knob(45, "SOFT PEDAL"), toggle(44, "SOSTENUTO"), knob(43, "SUSTAIN")},
        {list(1, "PIANO A"), list(2, "PIANO B"), knob(4, "HAMMER")},
        {knob(5, "FELT STRIP"), knob(6, "RESONANCE"), knob(7, "LID")}},
     {66, 66, 66}},
    {"HAMMER", Side::Dark, 2, {
        {knob(9, "WEIGHT"), knob(10, "STRIKE POINT"), knob(11, "BRIGHT TOUCH")},
        {knob(12, "TOUCH CURVE"), knob(13, "DYNAMICS"), knob(14, "SOFTEST")}},
     {80, 80}},
    {"HAMMER 2", Side::Dark, 2, {
        {knob(15, "HUMAN"), knob(16, "KNOCK"), knob(17, "FELT TICK")},
        {knob(18, "KEY THUMP"), knob(19, "KEY UP"), none()}},
     {80, 80}},
    {"STRINGS", Side::Dark, 2, {
        {knob(20, "RING"), knob(21, "AFTERGLOW"), knob(22, "HIGH RING")},
        {knob(23, "UNEVEN"), knob(24, "DETUNE"), knob(25, "BEATING")}},
     {80, 80}},
    {"STRINGS 2", Side::Dark, 2, {
        {knob(26, "STIFFNESS"), knob(27, "SERIAL NO."), knob(28, "BASS BITE")},
        {knob(29, "CLANG"), knob(30, "BASS LENGTH"), knob(31, "LOOSE BRIDGE")}},
     {80, 80}},
    {"BODY", Side::Dark, 2, {
        {knob(32, "BOARD"), knob(33, "BOARD SIZE"), knob(34, "BOARD DAMP")},
        {knob(35, "DIFFUSION"), knob(36, "MIC DISTANCE"), choice(37, "SIDE", "Player", "Audience")}},
     {80, 80}},
    {"BODY 2", Side::Dark, 2, {
        {knob(38, "WIDTH"), knob(39, "KEY SPREAD"), knob(40, "TILT")},
        {knob(41, "BASS KEYS"), knob(42, "TREBLE KEYS"), none()}},
     {80, 80}},
    {"PEDALS", Side::Dark, 3, {
        {knob(46, "PEDAL NOISE"), knob(47, "RELEASE"), knob(48, "DAMPER TONE")},
        {list(49, "DAMPERS"), knob(50, "BASS LINGER"), knob(51, "OPEN RING")},
        {knob(52, "OPEN TONE"), knob(53, "OPEN WIDTH"), none()}},
     {66, 66, 66}},
    {"PREPARE", Side::Dark, 3, {
        {knob(54, "MUTE"), knob(55, "TACK"), knob(56, "PAPER")},
        {knob(57, "E-BOW"), knob(58, "E-BOW TONE"), list(59, "HARMONIC")},
        {list(60, "ON KEYS"), none(), none()}},
     {66, 66, 66}},
    {"KEYS", Side::Dark, 2, {
        {knob(61, "TRANSPOSE"), knob(62, "FINE TUNE"), knob(63, "STRETCH")},
        {list(64, "TEMPERAMENT"), list(65, "ROOT"), list(66, "BEND")}},
     {80, 80}},
    {"KEYS 2", Side::Dark, 2, {
        {list(67, "MOD WHEEL"), list(68, "AFTERTOUCH"), knob(69, "TAP LENGTH")},
        {knob(70, "TAP FORCE"), choice(71, "DETAIL", "Eco", "Normal", "Full"), none()}},
     {80, 80}},
    {"COLOUR", Side::Dark, 2, {
        {knob(72, "BASS"), knob(73, "MIDDLE"), knob(74, "TREBLE")},
        {knob(75, "WARMTH"), knob(76, "OLD TAPE"), knob(77, "WOW")}},
     {80, 80}},
    {"COLOUR 2", Side::Dark, 2, {
        {knob(78, "HISS"), knob(79, "SQUEEZE"), list(80, "CHORUS TYPE")},
        {knob(81, "CHORUS RATE"), knob(82, "CHORUS DEPTH"), knob(83, "CHORUS")}},
     {80, 80}},
    {"SPACE", Side::Dark, 2, {
        {knob(84, "ECHO"), list(85, "ECHO TIME"), knob(86, "ECHO REPEAT")},
        {knob(87, "ECHO TONE"), knob(88, "ROOM SIZE"), knob(89, "ROOM DAMP")}},
     {80, 80}},
    {"SPACE 2", Side::Dark, 2, {
        {knob(90, "ROOM AIR"), choice(91, "ROOM KIND", "Chamber", "Hall"), knob(92, "ROOM WALLS")},
        {knob(93, "OUT WIDTH"), none(), none()}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 16, 94, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

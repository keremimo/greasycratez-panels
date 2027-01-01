// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Roadcasez, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(49, 49, 49), rgb(27, 26, 27), rgb(255, 255, 255), rgb(190, 190, 190), rgb(210, 172, 104), rgb(16, 16, 18)},
    {rgb(49, 49, 49), rgb(27, 26, 27), rgb(255, 255, 255), rgb(190, 190, 190), rgb(210, 172, 104), rgb(16, 16, 18)},
    {rgb(57, 23, 28), rgb(29, 12, 14), rgb(16, 7, 8), rgb(211, 204, 205), rgb(188, 176, 178), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(210, 172, 104)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(8, "ROOM"), knob(2, "PICKUP"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PLAY", Side::Dark, 3, {
        {toggle(62, "PIANO"), toggle(63, "SOFT PIANO"), toggle(64, "HARPSI")},
        {toggle(65, "SOFT HARPSI"), toggle(66, "LUTE"), toggle(67, "4 FOOT")},
        {toggle(68, "ORGAN"), toggle(69, "ACCENT"), knob(1, "STRINGS")}},
     {46, 46, 66}},
    {"PLAY 2", Side::Dark, 2, {
        {knob(3, "REEDS"), knob(4, "TABS"), knob(5, "HAMMER")},
        {knob(6, "TREMOLO"), knob(7, "CHORUS"), none()}},
     {80, 80}},
    {"HAMMER", Side::Dark, 3, {
        {knob(9, "WEIGHT"), knob(10, "STRIKE POINT"), knob(11, "BRIGHT TOUCH")},
        {knob(12, "TOUCH CURVE"), knob(13, "DYNAMICS"), knob(14, "SOFTEST")},
        {knob(15, "HUMAN"), knob(16, "KNOCK"), knob(17, "HAMMER TICK")}},
     {66, 66, 66}},
    {"HAMMER 2", Side::Dark, 2, {
        {knob(18, "KEY THUMP"), knob(19, "KEY UP"), knob(20, "FELT STRIP")},
        {knob(21, "MUTE"), knob(22, "TACK"), knob(23, "E-BOW")}},
     {80, 80}},
    {"STRINGS", Side::Dark, 3, {
        {list(24, "HARP"), knob(25, "RING"), knob(26, "AFTERGLOW")},
        {knob(27, "HIGH RING"), knob(28, "DETUNE"), knob(29, "BEATING")},
        {knob(30, "STIFFNESS"), knob(31, "UNEVEN"), knob(32, "BASS BITE")}},
     {66, 66, 66}},
    {"STRINGS 2", Side::Dark, 3, {
        {knob(33, "CLANG"), knob(34, "BASS LENGTH"), knob(35, "LOOSE BRIDGE")},
        {knob(36, "BASS KEYS"), knob(37, "TREBLE KEYS"), knob(38, "KEY SPREAD")},
        {knob(39, "SERIAL NO."), none(), none()}},
     {66, 66, 66}},
    {"PICKUP", Side::Dark, 2, {
        {knob(40, "BY KEY"), knob(41, "BY TOUCH"), knob(42, "WIDTH")},
        {knob(43, "EDGE"), knob(44, "CASE WOOD"), knob(45, "LOW CUT")}},
     {80, 80}},
    {"PICKUP 2", Side::Dark, 2, {
        {knob(46, "OLD CRYSTALS"), knob(47, "SPOT"), knob(48, "CLOSENESS")},
        {knob(49, "COIL TONE"), knob(50, "HUM"), none()}},
     {80, 80}},
    {"REEDS", Side::Dark, 2, {
        {knob(51, "PAD"), knob(52, "REED TOUCH"), list(53, "REED OCTAVE")},
        {knob(54, "PLATE / COIL"), knob(55, "BARK"), knob(56, "THIN")}},
     {80, 80}},
    {"REEDS 2", Side::Dark, 2, {
        {knob(57, "REED WEAR"), knob(58, "REED RING"), knob(59, "REED RELEASE")},
        {knob(60, "PAD NOISE"), toggle(61, "REED PEDAL"), none()}},
     {80, 80}},
    {"TABS", Side::Dark, 3, {
        {knob(70, "BUZZ"), knob(71, "TAB TONE"), knob(72, "TAB BASS")},
        {knob(73, "TAB DECAY"), knob(74, "TAB RELEASE"), knob(75, "DRIFT")},
        {knob(76, "TAB TOUCH"), none(), none()}},
     {66, 66, 66}},
    {"PEDALS", Side::Dark, 2, {
        {knob(77, "SUSTAIN"), toggle(78, "SOSTENUTO"), knob(79, "SOFT PEDAL")},
        {knob(80, "PEDAL NOISE"), knob(81, "RELEASE"), knob(82, "DAMPER TONE")}},
     {80, 80}},
    {"PEDALS 2", Side::Dark, 2, {
        {list(83, "DAMPERS"), knob(84, "BASS LINGER"), knob(85, "RESONANCE")},
        {knob(86, "OPEN RING"), knob(87, "OPEN TONE"), knob(88, "OPEN WIDTH")}},
     {80, 80}},
    {"KEYS", Side::Dark, 3, {
        {knob(89, "TRANSPOSE"), knob(90, "FINE TUNE"), knob(91, "STRETCH")},
        {list(92, "TEMPERAMENT"), list(93, "STRINGS ON"), list(94, "REEDS ON")},
        {list(95, "TABS ON"), knob(96, "SPLIT KEY"), list(97, "ROOT")}},
     {66, 66, 66}},
    {"KEYS 2", Side::Dark, 2, {
        {list(98, "BEND"), list(99, "MOD WHEEL"), list(100, "AFTERTOUCH")},
        {knob(101, "TAP LENGTH"), knob(102, "TAP FORCE"), choice(103, "DETAIL", "Eco", "Normal", "Full")}},
     {80, 80}},
    {"AMP", Side::Dark, 2, {
        {knob(104, "BASS"), knob(105, "MIDDLE"), knob(106, "TREBLE")},
        {knob(107, "BRILLIANCE"), list(108, "AMP"), knob(109, "DRIVE")}},
     {80, 80}},
    {"AMP 2", Side::Dark, 2, {
        {knob(110, "SQUEEZE"), knob(111, "LOW GROWL"), knob(112, "LO-FI")},
        {knob(113, "WOW"), knob(114, "DUST"), knob(115, "OLD SAMPLER")}},
     {80, 80}},
    {"MOTION", Side::Dark, 2, {
        {list(116, "TREMOLO TYPE"), knob(117, "TREMOLO RATE"), list(118, "TREMOLO SYNC")},
        {list(119, "CHORUS TYPE"), knob(120, "CHORUS RATE"), knob(121, "CHORUS DEPTH")}},
     {80, 80}},
    {"MOTION 2", Side::Dark, 2, {
        {knob(122, "PHASER RATE"), knob(123, "PHASER DEPTH"), knob(124, "PHASER RING")},
        {knob(125, "PHASER"), none(), none()}},
     {80, 80}},
    {"SPACE", Side::Dark, 3, {
        {knob(126, "ECHO"), list(127, "ECHO TIME"), knob(128, "ECHO REPEAT")},
        {knob(129, "ECHO TONE"), knob(130, "ROOM SIZE"), knob(131, "ROOM DAMP")},
        {knob(132, "ROOM AIR"), knob(133, "OUT WIDTH"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 21, 134, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

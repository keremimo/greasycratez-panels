// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Beaconz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(25, 28, 32), rgb(6, 9, 12), rgb(255, 255, 255), rgb(183, 184, 185), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(25, 28, 32), rgb(6, 9, 12), rgb(255, 255, 255), rgb(183, 184, 185), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(48, 16, 22), rgb(24, 8, 11), rgb(13, 4, 6), rgb(209, 202, 204), rgb(185, 174, 176), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
constexpr Files files {142, 135, 5, 147, 134, 132, 133, 140, 2};

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(45, "1 CUTOFF"), knob(6, "SPACE"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"FILES", Side::Files, 1, {
        {knob(148, "BANK"), toggle(141, "CLEAR FILE"), list(131, "LOAD TO")}},
     {62}, -1, nullptr, 138, nullptr, false, -1, 0, &files},
    {"PLAY", Side::Dark, 3, {
        {toggle(3, "LATCH"), toggle(4, "STOP"), toggle(15, "RANDOMISE")},
        {list(13, "SCALE"), list(14, "ROOT"), list(2, "KEYS")},
        {choice(41, "1 MODE", "Tape", "Radio"), choice(50, "2 MODE", "Tape", "Radio"), choice(59, "3 MODE", "Tape", "Radio")}},
     {46, 66, 66}},
    {"PLAY 2", Side::Dark, 3, {
        {choice(68, "4 MODE", "Tape", "Radio"), knob(5, "ENTROPY"), knob(7, "WEAR")},
        {knob(8, "SIGNAL"), list(9, "BEAM MODE"), knob(10, "BEAM")},
        {list(11, "BURST"), knob(12, "COHERENCY"), none()}},
     {66, 66, 66}},
    {"DECKS", Side::Dark, 3, {
        {knob(43, "1 PITCH"), knob(44, "1 DIAL"), knob(46, "1 LEVEL")},
        {toggle(48, "1 SOLO"), toggle(47, "1 MUTE"), toggle(49, "1 PITCH LOCK")},
        {knob(52, "2 PITCH"), knob(53, "2 DIAL"), knob(54, "2 CUTOFF")}},
     {66, 46, 66}},
    {"DECKS 2", Side::Dark, 3, {
        {knob(55, "2 LEVEL"), toggle(57, "2 SOLO"), toggle(56, "2 MUTE")},
        {toggle(58, "2 PITCH LOCK"), knob(61, "3 PITCH"), knob(62, "3 DIAL")},
        {knob(63, "3 CUTOFF"), knob(64, "3 LEVEL"), toggle(66, "3 SOLO")}},
     {66, 66, 66}},
    {"DECKS 3", Side::Dark, 3, {
        {toggle(65, "3 MUTE"), toggle(67, "3 PITCH LOCK"), knob(70, "4 PITCH")},
        {knob(71, "4 DIAL"), knob(72, "4 CUTOFF"), knob(73, "4 LEVEL")},
        {toggle(75, "4 SOLO"), toggle(74, "4 MUTE"), toggle(76, "4 PITCH LOCK")}},
     {66, 66, 46}},
    {"DECKS 4", Side::Dark, 2, {
        {list(42, "1 SOURCE"), list(51, "2 SOURCE"), list(60, "3 SOURCE")},
        {list(69, "4 SOURCE"), none(), none()}},
     {80, 80}},
    {"BEAM", Side::Dark, 1, {
        {knob(1, "KEY GLIDE"), none(), none()}},
     {90}},
    {"DECK EDIT", Side::Dark, 3, {
        {list(77, "DECK"), choice(79, "MODE", "Tape", "Radio"), list(80, "SOURCE")},
        {knob(81, "START"), knob(82, "END"), knob(83, "PITCH")},
        {knob(86, "WOW"), knob(87, "AGE"), list(88, "FORMULA")}},
     {66, 66, 66}},
    {"DECK EDIT 2", Side::Dark, 3, {
        {knob(89, "DIAL"), knob(90, "LOCK"), knob(91, "STATIC")},
        {knob(92, "DROPOUT"), list(94, "FILTER"), knob(95, "CUTOFF")},
        {knob(96, "RESONANCE"), knob(103, "LEVEL"), toggle(84, "HALF SPEED")}},
     {66, 66, 66}},
    {"DECK EDIT 3", Side::Dark, 2, {
        {toggle(85, "REVERSE"), toggle(105, "MUTE"), toggle(106, "SOLO")},
        {toggle(107, "PITCH LOCK"), toggle(108, "RANDOM LOCK"), none()}},
     {60, 60}},
    {"SENDS", Side::Dark, 3, {
        {knob(99, "TO ROOM"), knob(100, "TO ECHO"), knob(101, "TO CLOUD")},
        {knob(102, "TO SWIRL"), knob(97, "DRIFT"), knob(98, "SHIFT")},
        {knob(93, "HOPPER"), knob(104, "PAN"), none()}},
     {66, 66, 66}},
    {"LANES", Side::Dark, 1, {
        {list(78, "EDIT LANE"), toggle(109, "EDIT ON"), none()}},
     {90}},
    {"LANES 2", Side::Dark, 3, {
        {knob(115, "STEP 1"), knob(116, "STEP 2"), knob(117, "STEP 3")},
        {knob(118, "STEP 4"), knob(119, "STEP 5"), knob(120, "STEP 6")},
        {knob(121, "STEP 7"), knob(122, "STEP 8"), knob(123, "STEP 9")}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 115, 9},
    {"LANES 3", Side::Dark, 3, {
        {knob(124, "STEP 10"), knob(125, "STEP 11"), knob(126, "STEP 12")},
        {knob(127, "STEP 13"), knob(128, "STEP 14"), knob(129, "STEP 15")},
        {knob(130, "STEP 16"), none(), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 124, 7},
    {"LANE SETUP", Side::Dark, 2, {
        {list(110, "DECK"), list(111, "TARGET"), knob(112, "DEPTH")},
        {list(113, "STEP"), list(114, "LENGTH"), none()}},
     {80, 80}},
    {"SPACE", Side::Dark, 3, {
        {knob(17, "ROOM SIZE"), knob(18, "SHIMMER"), knob(19, "ROOM DAMP")},
        {knob(21, "ROOM LEVEL"), list(22, "ECHO TIME"), knob(24, "ECHO REPEAT")},
        {knob(25, "ECHO WOW"), knob(27, "ECHO LEVEL"), knob(28, "CLOUD DENSITY")}},
     {66, 66, 66}},
    {"SPACE 2", Side::Dark, 2, {
        {knob(29, "GRAIN SIZE"), knob(30, "CLOUD SPREAD"), knob(32, "CLOUD LEVEL")},
        {knob(33, "SWIRL RATE"), knob(34, "SWIRL DEPTH"), choice(35, "SWIRL MODE", "Chorus", "Phaser")}},
     {80, 80}},
    {"SPACE 3", Side::Dark, 2, {
        {knob(36, "SWIRL LEVEL"), toggle(20, "ROOM FREEZE"), toggle(26, "PING PONG")},
        {toggle(31, "CLOUD FREEZE"), none(), none()}},
     {80, 60}},
    {"MASTER", Side::Dark, 2, {
        {knob(37, "TAPE DRIVE"), knob(38, "DEGRADE"), knob(39, "WIDTH")},
        {knob(23, "ECHO FREE"), toggle(40, "LEVEL KEEPER"), none()}},
     {80, 80}},
    {"FILES 2", Side::Dark, 1, {
        {choice(16, "PRESETS KEEP", "My Files", "Nothing"), none(), none()}},
     {90}}};
constexpr Spec panel {&theme, pages, 22, 149, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

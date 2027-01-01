// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Spoolz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(191, 194, 197), rgb(145, 147, 151), rgb(16, 16, 18), rgb(37, 38, 40), rgb(103, 72, 54), rgb(255, 255, 255)},
    {rgb(191, 194, 197), rgb(145, 147, 151), rgb(16, 16, 18), rgb(37, 38, 40), rgb(103, 72, 54), rgb(255, 255, 255)},
    {rgb(108, 76, 82), rgb(55, 39, 41), rgb(30, 21, 23), rgb(223, 216, 217), rgb(205, 194, 196), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
constexpr Files files {94, 86, 7, 93, 81, 82, 83, 84, 3};

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(1, "TONE"), knob(11, "REVERB"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"FILES", Side::Files, 1, {
        {knob(101, "BANK"), none(), list(12, "LOAD TO")}},
     {62}, -1, nullptr, 138, nullptr, false, -1, 0, &files},
    {"CONSOLE", Side::Dark, 3, {
        {toggle(78, "PLAY A"), toggle(72, "A PREVIOUS"), toggle(73, "A NEXT")},
        {toggle(79, "PLAY B"), toggle(74, "B PREVIOUS"), toggle(75, "B NEXT")},
        {toggle(80, "PLAY C"), toggle(76, "C PREVIOUS"), toggle(77, "C NEXT")}},
     {46, 46, 46}},
    {"CONSOLE 2", Side::Dark, 3, {
        {knob(2, "PITCH"), list(3, "STATION"), list(4, "TRACK A")},
        {list(5, "TRACK B"), list(6, "TRACK C"), knob(7, "BLEND")},
        {knob(8, "START"), knob(9, "RELEASE"), knob(10, "WOW")}},
     {66, 66, 66}},
    {"LOAD", Side::Dark, 2, {
        {toggle(85, "LOAD FOLDER"), toggle(71, "LOCK TAPES"), knob(13, "BROWSE")},
        {knob(14, "LEVEL A"), knob(15, "LEVEL B"), knob(16, "LEVEL C")}},
     {80, 80}},
    {"PRINT", Side::Dark, 3, {
        {knob(17, "A ROOT"), list(18, "A PITCHING"), list(19, "A FILL")},
        {knob(20, "A CUT IN"), knob(21, "B ROOT"), list(22, "B PITCHING")},
        {list(23, "B FILL"), knob(24, "B CUT IN"), knob(25, "C ROOT")}},
     {66, 66, 66}},
    {"PRINT 2", Side::Dark, 2, {
        {list(26, "C PITCHING"), list(27, "C FILL"), knob(28, "C CUT IN")},
        {knob(29, "PRINT COLOUR"), none(), none()}},
     {80, 80}},
    {"TUNE", Side::Dark, 3, {
        {knob(30, "A TUNE"), knob(31, "A FINE"), knob(32, "A PAN")},
        {knob(33, "B TUNE"), knob(34, "B FINE"), knob(35, "B PAN")},
        {knob(36, "C TUNE"), knob(37, "C FINE"), knob(38, "C PAN")}},
     {66, 66, 66}},
    {"TAPE", Side::Dark, 3, {
        {knob(39, "FLUTTER"), knob(40, "DRIFT"), knob(41, "SAG")},
        {list(42, "LENGTH"), knob(43, "WEAR"), knob(44, "HISS")},
        {knob(45, "BLEED"), knob(46, "RETURN"), knob(47, "MECHANICS")}},
     {66, 66, 66}},
    {"TAPE 2", Side::Dark, 2, {
        {list(48, "SPEED"), list(49, "KEYS"), knob(50, "VELOCITY")},
        {list(51, "BEND RANGE"), none(), none()}},
     {80, 80}},
    {"SPACE", Side::Dark, 2, {
        {knob(52, "DRIVE"), knob(53, "BASS"), knob(54, "TREBLE")},
        {knob(55, "WIDTH"), knob(56, "ECHO"), list(57, "ECHO TIME")}},
     {80, 80}},
    {"SPACE 2", Side::Dark, 2, {
        {knob(58, "ECHO REPEATS"), knob(59, "ECHO TONE"), knob(60, "REVERB SIZE")},
        {knob(61, "REVERB DAMP"), knob(62, "ENSEMBLE"), none()}},
     {80, 80}},
    {"BENT", Side::Board, 3, {
        {knob(63, "CAPSTAN"), knob(64, "SPRING"), knob(65, "STRETCH")},
        {knob(66, "SPLICE"), knob(67, "AZIMUTH"), knob(68, "MAGNET")},
        {list(69, "MOTOR"), choice(70, "BEND", "Stock", "Bent"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 13, 102, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

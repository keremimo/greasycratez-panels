// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Abbotz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(227, 222, 217), rgb(176, 172, 167), rgb(16, 16, 18), rgb(57, 56, 56), rgb(117, 89, 69), rgb(255, 255, 255)},
    {rgb(217, 213, 209), rgb(167, 164, 161), rgb(16, 16, 18), rgb(55, 54, 55), rgb(117, 89, 69), rgb(255, 255, 255)},
    {rgb(118, 83, 86), rgb(60, 42, 44), rgb(33, 23, 24), rgb(225, 217, 218), rgb(208, 197, 198), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(6, "VOWEL"), toggle(11, "MACRO HOLD"), knob(1, "MIX")},
        {knob(2, "BALANCE"), knob(3, "TIME"), foot(10, "ENGAGE", true)}},
     {61, 61}, -1, picture, 78},
    {"PEDAL 2", Side::Dark, 3, {
        {knob(4, "FEEDBACK"), knob(5, "VOICE"), knob(7, "MOD")},
        {knob(8, "GRIND"), knob(9, "MACRO"), knob(13, "CHARACTER")},
        {knob(14, "GLIDE"), knob(15, "DECAY"), choice(16, "MIX MODE", "Normal", "Input")}},
     {66, 66, 66}},
    {"PEDAL 3", Side::Dark, 3, {
        {toggle(17, "PRE HALF"), toggle(12, "REVERSE"), toggle(18, "GRAINS")},
        {toggle(21, "FREEZE"), toggle(19, "AUTO VOWEL"), toggle(20, "FLUCTUATE")},
        {toggle(22, "TAILS"), none(), none()}},
     {46, 46, 46}},
    {"MORE", Side::Dark, 2, {
        {knob(24, "PING PONG"), knob(25, "PRE-DELAY"), knob(26, "GRAIN AMT")},
        {knob(27, "FLUCT RANGE"), knob(30, "RAMP"), knob(0, "WET LEVEL")}},
     {80, 80}},
    {"MORE 2", Side::Dark, 2, {
        {knob(31, "DUCK"), knob(28, "LOW CUT"), knob(29, "HIGH CUT")},
        {knob(32, "WIDTH"), none(), none()}},
     {80, 80}},
    {"KEYS", Side::Dark, 1, {
        {toggle(23, "SYNC"), none(), none()}},
     {90}},
    {"MACRO", Side::Dark, 3, {
        {knob(33, "MIX"), knob(34, "BALANCE"), knob(35, "TIME")},
        {knob(36, "FEEDBACK"), knob(37, "VOICE"), knob(38, "VOWEL")},
        {knob(39, "MOD"), knob(40, "GRIND"), knob(41, "CHARACTER")}},
     {66, 66, 66}},
    {"MACRO 2", Side::Dark, 3, {
        {knob(42, "M DECAY"), knob(43, "M LOW CUT"), knob(44, "M HIGH CUT")},
        {knob(45, "FLIP REV"), knob(46, "FLIP GRAIN"), knob(47, "FLIP AUTO")},
        {knob(48, "FLIP FLUCT"), none(), none()}},
     {66, 66, 66}},
    {"BENT", Side::Board, 3, {
        {knob(49, "SHUFFLE"), knob(50, "SOUR"), knob(51, "DRAG")},
        {knob(52, "STUCK REV"), knob(53, "NO ROOM"), knob(54, "HOWL")},
        {knob(55, "INVERT"), toggle(56, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 9, 57, 10, {{-1, -1}, {10, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

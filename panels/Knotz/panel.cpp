// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Knotz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(234, 244, 248), rgb(181, 190, 193), rgb(16, 16, 18), rgb(74, 76, 79), rgb(46, 106, 252), rgb(255, 255, 255)},
    {rgb(217, 227, 233), rgb(167, 176, 180), rgb(16, 16, 18), rgb(55, 57, 59), rgb(42, 93, 219), rgb(255, 255, 255)},
    {rgb(118, 88, 94), rgb(60, 45, 48), rgb(33, 25, 26), rgb(225, 218, 220), rgb(208, 198, 200), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(46, 106, 252)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(19, "SCROLL"), toggle(12, "MULTIPLY"), toggle(11, "INSERT")},
        {toggle(10, "REPLACE"), toggle(9, "OVERDUB"), foot(28, "ENGAGE", true)}},
     {61, 61}, -1, picture, 78},
    {"PEDAL 2", Side::Dark, 2, {
        {toggle(8, "RECORD"), choice(18, "QUANTISE", "Off", "Step", "Bar"), knob(3, "HEAD MIX")},
        {knob(1, "DRY / LOOP"), knob(2, "DECAY"), toggle(27, "AUTO")}},
     {80, 80}},
    {"PEDAL 3", Side::Dark, 2, {
        {toggle(13, "STUTTER PASTE"), toggle(21, "KEEP"), toggle(15, "MUTE")},
        {toggle(17, "CLEAR"), toggle(16, "RESTART"), toggle(14, "UNDO")}},
     {60, 60}},
    {"HEAD", Side::Dark, 2, {
        {knob(4, "HEAD PITCH"), list(5, "STUTTER"), knob(24, "DRIFT")},
        {knob(25, "FEED"), knob(22, "GLIDE"), knob(6, "LOW CUT")}},
     {80, 80}},
    {"HEAD 2", Side::Dark, 2, {
        {knob(7, "HIGH CUT"), knob(0, "OUTPUT"), toggle(23, "REVERSE")},
        {choice(26, "HEAD", "A", "B", "C"), none(), none()}},
     {80, 80}},
    {"HISTORY", Side::Dark, 1, {
        {list(20, "SCROLL STEP"), none(), none()}},
     {90}},
    {"BENT", Side::Board, 3, {
        {knob(29, "SHUFFLE"), knob(30, "SLIP"), knob(31, "STUCK")},
        {knob(32, "GAPS"), knob(33, "LIES"), knob(34, "FRAY")},
        {knob(35, "DRAG"), toggle(36, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 7, 37, 28, {{-1, -1}, {28, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

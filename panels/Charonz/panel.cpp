// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Charonz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(248, 248, 247), rgb(193, 193, 192), rgb(16, 16, 18), rgb(77, 77, 79), rgb(63, 115, 157), rgb(255, 255, 255)},
    {rgb(248, 248, 247), rgb(193, 193, 192), rgb(16, 16, 18), rgb(77, 77, 79), rgb(63, 115, 157), rgb(255, 255, 255)},
    {rgb(129, 96, 100), rgb(65, 49, 51), rgb(36, 27, 28), rgb(227, 220, 221), rgb(212, 201, 202), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(71, 131, 180)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(53, "TONE"), knob(10, "TIME"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"BOARD", Side::Dark, 3, {
        {list(6, "MODE 1"), list(8, "MODE 2"), list(32, "SHUFFLE IN")},
        {list(33, "STEP 1 IN"), list(34, "LEVEL 1 IN"), list(35, "MOD 1 IN")},
        {list(36, "STEP 2 IN"), list(37, "DIRECTION IN"), list(38, "LEVEL 2 IN")}},
     {66, 66, 66}},
    {"BOARD 2", Side::Dark, 2, {
        {list(39, "MOD 2 IN"), list(11, "SCALE"), knob(1, "CLOCK")},
        {knob(2, "SPREAD"), knob(3, "WIDTH"), knob(9, "INTENSITY")}},
     {80, 80}},
    {"BOARD 3", Side::Dark, 3, {
        {knob(16, "STEP A1"), knob(17, "STEP A2"), knob(18, "STEP A3")},
        {knob(19, "STEP A4"), knob(20, "STEP B1"), knob(21, "STEP B2")},
        {knob(22, "STEP B3"), knob(23, "STEP B4"), knob(5, "VOICE 1")}},
     {66, 66, 66}},
    {"BOARD 4", Side::Dark, 2, {
        {knob(7, "VOICE 2"), list(4, "SHUFFLE"), list(12, "ROOT")},
        {knob(15, "SWING"), toggle(13, "PLAY"), toggle(14, "SYNC")}},
     {80, 80}},
    {"SEQ", Side::Dark, 2, {
        {knob(51, "PATTERN"), toggle(24, "TURN 1"), toggle(25, "TURN 2")},
        {toggle(26, "TURN 3"), toggle(27, "TURN 4"), none()}},
     {80, 60}},
    {"PATCH", Side::Dark, 1, {
        {knob(46, "MOD 1"), knob(47, "MOD 2"), none()}},
     {90}},
    {"VOICE", Side::Dark, 3, {
        {list(40, "OCTAVE 1"), knob(42, "GLIDE 1"), list(41, "OCTAVE 2")},
        {knob(43, "GLIDE 2"), knob(44, "ATTACK"), knob(45, "DECAY")},
        {knob(48, "BALANCE"), knob(49, "VOICE PAN"), knob(50, "DRIVE")}},
     {66, 66, 66}},
    {"FX", Side::Dark, 1, {
        {knob(52, "SHIMMER"), knob(54, "LOW CUT"), toggle(55, "LOOP")}},
     {90}},
    {"PADS", Side::Dark, 2, {
        {toggle(28, "1"), toggle(29, "2"), toggle(30, "3")},
        {toggle(31, "4"), none(), none()}},
     {60, 60}}};
constexpr Spec panel {&theme, pages, 10, 56, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Bowz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(35, 34, 34), rgb(14, 13, 13), rgb(255, 255, 255), rgb(186, 186, 186), rgb(193, 113, 62), rgb(16, 16, 18)},
    {rgb(35, 34, 34), rgb(14, 13, 13), rgb(255, 255, 255), rgb(186, 186, 186), rgb(193, 113, 62), rgb(16, 16, 18)},
    {rgb(52, 18, 22), rgb(26, 9, 11), rgb(14, 5, 6), rgb(210, 203, 204), rgb(186, 174, 176), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(193, 113, 62)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(1, "MORPH"), knob(7, "ROOM"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PLAY", Side::Dark, 3, {
        {list(29, "INSTRUMENT"), list(31, "BOW STROKE"), toggle(25, "MUTE")},
        {toggle(19, "TRILL"), choice(5, "PLAYERS", "Solo", "Trio"), choice(30, "BOWING", "Auto", "Hand")},
        {toggle(33, "MPE ON"), none(), none()}},
     {66, 66, 46}},
    {"KNOBS", Side::Dark, 2, {
        {knob(2, "PRESSURE"), knob(3, "POSITION"), list(4, "STROKE")},
        {knob(6, "VIBRATO"), knob(8, "ATTACK"), knob(9, "RELEASE")}},
     {80, 80}},
    {"KNOBS 2", Side::Dark, 2, {
        {knob(10, "ROSIN"), knob(11, "WARMTH"), knob(12, "SPEED")},
        {knob(13, "DEPTH"), knob(14, "GLIDE"), knob(15, "SPREAD")}},
     {80, 80}},
    {"MPE", Side::Dark, 3, {
        {toggle(32, "PARAMETER LOCK"), list(34, "ZONE"), list(35, "CHANNELS")},
        {knob(36, "BEND RANGE"), toggle(37, "PERF PARAM LOCK"), toggle(38, "PRESS ON")},
        {toggle(39, "SLIDE ON"), none(), none()}},
     {66, 66, 46}},
    {"PLAYING", Side::Dark, 2, {
        {list(16, "SHORT BOWS"), knob(17, "LENGTH"), knob(18, "BITE")},
        {list(20, "TRILL STEP"), knob(21, "TRILL SPEED"), choice(22, "TRILL BY", "Every Note", "Press")}},
     {80, 80}},
    {"PLAYING 2", Side::Dark, 2, {
        {choice(23, "SLIDE", "On", "Off", "New Bow"), list(24, "HARMONIC"), list(27, "SCALE LOCK")},
        {list(28, "KEY"), knob(26, "MUTE WEIGHT"), none()}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 7, 40, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

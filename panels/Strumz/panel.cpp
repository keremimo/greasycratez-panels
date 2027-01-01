// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Strumz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(216, 208, 189), rgb(166, 159, 144), rgb(16, 16, 18), rgb(54, 53, 51), rgb(94, 85, 65), rgb(255, 255, 255)},
    {rgb(216, 208, 189), rgb(166, 159, 144), rgb(16, 16, 18), rgb(54, 53, 51), rgb(94, 85, 65), rgb(255, 255, 255)},
    {rgb(117, 81, 79), rgb(59, 41, 40), rgb(32, 23, 22), rgb(225, 217, 216), rgb(208, 196, 195), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(1, "STRUM"), knob(7, "SUSTAIN"), knob(0, "LEVEL")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PLAY", Side::Dark, 2, {
        {list(2, "CHORD"), toggle(8, "HOLD"), toggle(17, "VIBRATO")},
        {knob(11, "TEMPO"), list(10, "PATTERN"), choice(9, "RHYTHM", "Stop", "Sync", "Run")}},
     {80, 80}},
    {"PLAY 2", Side::Dark, 2, {
        {choice(12, "BASS", "Off", "Vamp", "Walk"), knob(3, "HARP VOL"), knob(4, "CHORD VOL")},
        {knob(5, "DRUM VOL"), knob(6, "BASS VOL"), none()}},
     {80, 80}},
    {"SOUND", Side::Dark, 3, {
        {knob(15, "HARP TONE"), list(13, "HARP VOICE"), knob(16, "CHORD TONE")},
        {knob(29, "ATTACK"), list(14, "CHORD VOICE"), knob(30, "RELEASE")},
        {knob(27, "WIDTH"), none(), none()}},
     {66, 66, 66}},
    {"RHYTHM", Side::Dark, 1, {
        {knob(26, "SWING"), choice(28, "CLOCK", "MPC", "Free"), list(31, "PROGRESSION")}},
     {90}},
    {"STRUM", Side::Dark, 3, {
        {list(18, "AUTO STRUM"), list(19, "STRUM RATE"), list(23, "OCTAVE")},
        {knob(25, "ROLL"), list(20, "SPAN"), choice(24, "PAD STRUM", "Off", "Up", "Down")},
        {list(21, "KEYS"), list(22, "CHORD TYPE"), none()}},
     {66, 66, 66}},
    {"BENT", Side::Board, 3, {
        {knob(32, "SAG"), knob(33, "STUTTER"), knob(34, "RATCHET")},
        {knob(35, "CROSSTALK"), knob(36, "CRUSH"), knob(37, "DRIFT")},
        {list(38, "PLATE"), toggle(39, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 7, 40, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

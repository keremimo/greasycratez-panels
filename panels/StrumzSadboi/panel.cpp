// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Strumz Sadboi, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(73, 71, 73), rgb(46, 44, 46), rgb(255, 255, 255), rgb(196, 196, 196), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(73, 71, 73), rgb(46, 44, 46), rgb(255, 255, 255), rgb(196, 196, 196), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(65, 32, 37), rgb(33, 16, 19), rgb(18, 9, 10), rgb(213, 206, 207), rgb(190, 179, 181), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(44, "REVERB"), knob(1, "STRUM"), knob(0, "LEVEL")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PLAY", Side::Dark, 2, {
        {list(2, "CHORD"), toggle(8, "HOLD"), knob(7, "SUSTAIN")},
        {toggle(17, "VIBRATO"), knob(11, "TEMPO"), list(10, "PATTERN")}},
     {80, 80}},
    {"PLAY 2", Side::Dark, 2, {
        {choice(9, "RHYTHM", "Stop", "Sync", "Run"), choice(12, "808", "Off", "Line", "Long"), knob(3, "GUITAR VOL")},
        {knob(45, "DISTANCE"), knob(5, "DRUM VOL"), knob(6, "808 VOL")}},
     {80, 80}},
    {"SOUND", Side::Dark, 3, {
        {knob(15, "GUITAR TONE"), knob(41, "DRIVE"), list(13, "GUITAR")},
        {knob(4, "PAD VOL"), knob(16, "PAD TONE"), knob(29, "ATTACK")},
        {list(14, "PAD VOICE"), knob(30, "RELEASE"), choice(40, "VOICING", "Plain", "Emo", "Power")}},
     {66, 66, 66}},
    {"RHYTHM", Side::Dark, 2, {
        {knob(26, "SWING"), choice(28, "CLOCK", "MPC", "Free"), list(51, "FEEL")},
        {list(31, "PROGRESSION"), none(), none()}},
     {80, 80}},
    {"STRUM", Side::Dark, 3, {
        {list(18, "AUTO STRUM"), list(19, "STRUM RATE"), list(23, "OCTAVE")},
        {knob(25, "ROLL"), list(20, "SPAN"), choice(24, "PAD STRUM", "Off", "Up", "Down")},
        {list(21, "KEYS"), list(22, "CHORD TYPE"), none()}},
     {66, 66, 66}},
    {"FX", Side::Dark, 3, {
        {knob(42, "CHORUS"), knob(43, "DELAY"), knob(27, "WIDTH")},
        {knob(46, "WOBBLE"), knob(47, "DUST"), knob(48, "DUCK")},
        {knob(49, "808 DECAY"), knob(50, "808 DRIVE"), none()}},
     {66, 66, 66}},
    {"BENT", Side::Board, 3, {
        {knob(32, "SAG"), knob(33, "STUTTER"), knob(34, "RATCHET")},
        {knob(35, "CROSSTALK"), knob(36, "CRUSH"), knob(37, "DRIFT")},
        {list(38, "PLATE"), toggle(39, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 8, 52, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

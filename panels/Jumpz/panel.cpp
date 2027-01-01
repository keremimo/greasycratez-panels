// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Jumpz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(39, 38, 39), rgb(18, 17, 18), rgb(255, 255, 255), rgb(187, 187, 187), rgb(72, 103, 163), rgb(255, 255, 255)},
    {rgb(39, 38, 39), rgb(18, 17, 18), rgb(255, 255, 255), rgb(187, 187, 187), rgb(72, 103, 163), rgb(255, 255, 255)},
    {rgb(53, 20, 24), rgb(27, 10, 12), rgb(15, 6, 7), rgb(211, 203, 204), rgb(186, 175, 176), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(72, 103, 163)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 44, 45, 46, 47, at); }
void env1(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 48, 49, 50, 51, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(35, "CUTOFF"), knob(64, "REVERB MIX"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"JUMPZ", Side::Dark, 3, {
        {knob(1, "BALANCE"), knob(2, "MASTER TUNE"), knob(3, "DRIFT")},
        {knob(6, "PORTAMENTO"), knob(9, "OSC 2 DETUNE"), knob(15, "LFO RATE")},
        {knob(17, "FREQ DEPTH"), knob(21, "PW DEPTH"), list(24, "OSC 1 RANGE")}},
     {66, 66, 66}},
    {"JUMPZ 2", Side::Dark, 2, {
        {knob(25, "PULSE WIDTH"), knob(26, "OSC 2 FREQ"), knob(36, "RESONANCE")},
        {knob(37, "MODULATION"), none(), none()}},
     {80, 80}},
    {"JUMPZ 3", Side::Dark, 2, {
        {knob(44, "ATTACK"), knob(45, "DECAY"), knob(46, "SUSTAIN")},
        {knob(47, "RELEASE"), none(), none()}},
     {66, 66}, -1, env0, 64},
    {"JUMPZ 4", Side::Dark, 2, {
        {knob(48, "ATTACK"), knob(49, "DECAY"), knob(50, "SUSTAIN")},
        {knob(51, "RELEASE"), none(), none()}},
     {66, 66}, -1, env1, 64},
    {"JUMPZ 5", Side::Dark, 3, {
        {toggle(7, "UNISON"), toggle(10, "HOLD"), toggle(11, "CHORD")},
        {list(16, "LFO WAVE"), toggle(18, "MOD FREQ 1"), toggle(19, "MOD FREQ 2")},
        {toggle(22, "MOD PW 1"), toggle(23, "MOD PW 2"), toggle(20, "MOD FILTER")}},
     {46, 66, 46}},
    {"JUMPZ 6", Side::Dark, 3, {
        {toggle(27, "SAW 1"), toggle(28, "PULSE 1"), toggle(29, "SYNC")},
        {toggle(30, "F-ENV"), toggle(32, "SAW 2"), toggle(33, "PULSE 2")},
        {toggle(38, "FILTER OSC 1"), toggle(41, "NOISE"), toggle(39, "OSC 2 HALF")}},
     {46, 46, 46}},
    {"JUMPZ 7", Side::Dark, 2, {
        {toggle(40, "OSC 2 FULL"), toggle(42, "4 POLE"), toggle(43, "TRACK")},
        {list(12, "KEYBOARD"), none(), none()}},
     {60, 80}},
    {"OSC", Side::Dark, 1, {
        {knob(31, "F-ENV DEPTH"), knob(34, "CROSS MOD"), none()}},
     {90}},
    {"FILTER", Side::Dark, 1, {
        {knob(58, "VELOCITY"), knob(59, "PRESSURE"), none()}},
     {90}},
    {"MOD", Side::Dark, 2, {
        {knob(52, "LEVER RATE"), knob(53, "LEVER DEPTH"), list(54, "LEVER TO")},
        {list(55, "BEND RANGE"), toggle(56, "BEND OSC 2 ONLY"), choice(57, "TRANSPOSE", "-1 OCT", "0", "+1 OCT")}},
     {80, 80}},
    {"VOICES", Side::Dark, 2, {
        {choice(5, "VOICES", "4", "6", "8"), knob(8, "UNISON SPREAD"), knob(13, "SPLIT POINT")},
        {knob(14, "LOWER SOUND"), knob(4, "VOICE PAN"), none()}},
     {80, 80}},
    {"FX", Side::Dark, 2, {
        {choice(60, "CHORUS", "OFF", "I", "II"), knob(65, "REVERB SIZE"), knob(61, "ECHO MIX")},
        {list(62, "ECHO TIME"), knob(63, "ECHO REPEAT"), none()}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 13, 66, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

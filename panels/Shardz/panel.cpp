// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Shardz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(38, 44, 62), rgb(17, 22, 37), rgb(255, 255, 255), rgb(187, 188, 194), rgb(37, 106, 169), rgb(255, 255, 255)},
    {rgb(38, 44, 62), rgb(17, 22, 37), rgb(255, 255, 255), rgb(187, 188, 194), rgb(37, 106, 169), rgb(255, 255, 255)},
    {rgb(52, 22, 33), rgb(27, 11, 17), rgb(15, 6, 9), rgb(210, 204, 206), rgb(186, 176, 180), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(37, 106, 169)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
constexpr Files files {104, 99, 5, 109, 97, 95, 96, 98, 2};
constexpr short steps0_at[] {37, 39, 41, 43, 45, 47, 49, 51, 53, 55, 57, 59, 61, 63, 65, 67};
constexpr Steps steps0 {0, 16, steps0_at};

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(77, "REVERB"), knob(3, "START"), knob(0, "OUTPUT")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"FILES", Side::Files, 1, {
        {knob(110, "BANK"), toggle(93, "CLEAR FILE"), none()}},
     {62}, -1, nullptr, 138, nullptr, false, -1, 0, &files},
    {"PLAY", Side::Dark, 3, {
        {knob(4, "END"), list(1, "SAMPLE"), list(68, "SLICE")},
        {knob(36, "S1 VOLUME"), knob(38, "S2 VOLUME"), list(5, "SLICES")},
        {knob(40, "S3 VOLUME"), knob(42, "S4 VOLUME"), knob(44, "S5 VOLUME")}},
     {66, 66, 66}},
    {"PLAY 2", Side::Dark, 3, {
        {knob(46, "S6 VOLUME"), knob(48, "S7 VOLUME"), knob(50, "S8 VOLUME")},
        {knob(52, "S9 VOLUME"), knob(54, "S10 VOLUME"), knob(56, "S11 VOLUME")},
        {knob(58, "S12 VOLUME"), knob(60, "S13 VOLUME"), knob(62, "S14 VOLUME")}},
     {66, 66, 66}},
    {"PLAY 3", Side::Dark, 3, {
        {knob(64, "S15 VOLUME"), knob(66, "S16 VOLUME"), toggle(90, "PLAY ORIGINAL")},
        {toggle(89, "PLAY SLICE"), toggle(15, "ARP"), toggle(13, "BPM SYNC")},
        {toggle(91, "RANDOMISE FX"), toggle(92, "CLEAR FX"), toggle(94, "CAPTURE")}},
     {66, 46, 46}},
    {"PLAY 4", Side::Dark, 3, {
        {list(8, "SELECTION"), list(9, "PLAYBACK"), list(7, "KEY MODE")},
        {knob(12, "TRANSPOSE"), knob(2, "ATTACK"), knob(10, "RELEASE")},
        {knob(11, "SUSTAIN"), none(), none()}},
     {66, 66, 66}},
    {"SLICE", Side::Dark, 3, {
        {toggle(82, "FX ON"), toggle(83, "MUTE"), toggle(84, "SOLO")},
        {toggle(72, "REVERSE"), toggle(87, "LOCK"), knob(69, "VOLUME")},
        {knob(70, "PITCH"), knob(71, "CENTS"), knob(73, "PAN")}},
     {46, 66, 66}},
    {"SLICE 2", Side::Dark, 3, {
        {knob(75, "CRUSH"), knob(76, "ECHO"), knob(74, "AUTO PAN")},
        {knob(78, "EQ LOW"), knob(79, "EQ MID"), knob(80, "EQ HIGH")},
        {list(81, "EQ FILTER"), knob(85, "START EDGE"), knob(86, "END EDGE")}},
     {66, 66, 66}},
    {"MUTES", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps0},
    {"FX", Side::Dark, 3, {
        {toggle(31, "RND CRUSH"), toggle(32, "RND ECHO"), toggle(33, "RND REVERB")},
        {toggle(29, "RND PAN"), toggle(30, "RND AUTO PAN"), toggle(34, "RND EQ")},
        {toggle(35, "RND REVERSE"), list(22, "ECHO TIME"), knob(23, "ECHO REPEAT")}},
     {46, 46, 66}},
    {"FX 2", Side::Dark, 2, {
        {knob(24, "ECHO TONE"), knob(25, "ECHO LEVEL"), knob(26, "REVERB SIZE")},
        {knob(27, "REVERB DAMP"), knob(28, "REVERB LEVEL"), none()}},
     {80, 80}},
    {"MOTION", Side::Dark, 3, {
        {knob(14, "SAMPLE BPM"), list(16, "ARP RATE"), list(17, "ARP DIRECTION")},
        {list(19, "PULSE RATE"), knob(18, "PULSE DEPTH"), list(20, "PULSE FEEL")},
        {knob(21, "PULSE SWING"), none(), none()}},
     {66, 66, 66}},
    {"FILE", Side::Dark, 1, {
        {choice(88, "KEEP", "My File", "Preset"), choice(6, "SLICING", "Equal", "Attacks"), none()}},
     {90}}};
constexpr Spec panel {&theme, pages, 13, 111, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Blurtz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(189, 195, 196), rgb(144, 148, 150), rgb(16, 16, 18), rgb(37, 38, 40), rgb(32, 91, 95), rgb(255, 255, 255)},
    {rgb(189, 195, 196), rgb(144, 148, 150), rgb(16, 16, 18), rgb(37, 38, 40), rgb(32, 91, 95), rgb(255, 255, 255)},
    {rgb(107, 76, 81), rgb(54, 39, 41), rgb(30, 21, 23), rgb(222, 216, 217), rgb(205, 194, 196), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(73, "SPACE"), knob(1, "RATE A"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"BOX", Side::Dark, 3, {
        {toggle(80, "MUTATE"), toggle(81, "BACK"), knob(2, "RUNG TO A")},
        {knob(3, "HOLD TO A"), knob(4, "B TO A"), knob(5, "RATE B")},
        {knob(6, "RUNG TO B"), knob(7, "HOLD TO B"), knob(8, "A TO B")}},
     {66, 66, 66}},
    {"BOX 2", Side::Dark, 3, {
        {knob(9, "PEAK 1"), knob(10, "RUNG TO PEAK 1"), knob(11, "HOLD TO PEAKS")},
        {knob(12, "RESONANCE"), knob(13, "PEAK 2"), knob(14, "RUNG TO PEAK 2")},
        {knob(15, "SOURCE MIX"), knob(16, "LOOP"), none()}},
     {66, 66, 66}},
    {"BRAIN", Side::Dark, 3, {
        {list(17, "CLOCK A"), list(18, "CLOCK B"), list(19, "HOLD CLOCK")},
        {knob(20, "SWING"), list(21, "LENGTH"), list(22, "STEPS")},
        {toggle(23, "TWIST"), list(24, "HOLD SOURCE"), list(25, "SCALE")}},
     {66, 66, 66}},
    {"BRAIN 2", Side::Dark, 3, {
        {list(26, "ROOT"), list(27, "SCALE TO"), knob(28, "SMOOTH")},
        {knob(29, "SEED"), choice(30, "RESTART", "Free", "Key"), knob(31, "CHAOS")},
        {knob(32, "DRIFT"), none(), none()}},
     {66, 66, 66}},
    {"PEAKS", Side::Dark, 3, {
        {choice(33, "MODE", "Twin", "Sum", "Chain"), knob(34, "BALANCE"), knob(35, "GRIT")},
        {knob(36, "BITE"), list(37, "SOURCE 2"), knob(38, "BIAS")},
        {knob(39, "EDGE"), knob(40, "HOWL"), knob(41, "PLUCK")}},
     {66, 66, 66}},
    {"PEAKS 2", Side::Dark, 3, {
        {knob(42, "PLUCK DECAY"), list(43, "PLUCK FROM"), knob(44, "PLUCK TONE")},
        {knob(45, "SUB"), list(46, "SUB FROM"), knob(47, "SUB SHAPE")},
        {knob(48, "SUB PLUCK"), none(), none()}},
     {66, 66, 66}},
    {"PLAY", Side::Dark, 3, {
        {list(49, "PLAY"), knob(50, "ATTACK"), knob(51, "RELEASE")},
        {knob(52, "VELOCITY"), knob(53, "TRACK RATES"), knob(54, "TRACK PEAKS")},
        {knob(55, "GLIDE"), list(56, "BEND"), knob(57, "POKE RATES")}},
     {66, 66, 66}},
    {"PLAY 2", Side::Dark, 3, {
        {knob(58, "POKE PEAKS"), knob(59, "WHEEL CHAOS"), knob(60, "PRESS PEAKS")},
        {choice(61, "SWARM", "One", "Two", "Three"), knob(62, "DIFFER"), knob(63, "WIDTH")},
        {knob(64, "TUNE"), none(), none()}},
     {66, 66, 66}},
    {"FX", Side::Dark, 3, {
        {knob(65, "CHORUS"), knob(66, "CHORUS RATE"), knob(67, "CHORUS DEPTH")},
        {knob(68, "DRIVE"), knob(69, "ECHO"), list(70, "ECHO TIME")},
        {knob(71, "ECHO REPEAT"), knob(72, "ECHO TONE"), knob(74, "SPACE SIZE")}},
     {66, 66, 66}},
    {"FX 2", Side::Dark, 2, {
        {knob(75, "SPACE DAMP"), knob(76, "SPACE MOD"), knob(77, "LOW")},
        {knob(78, "HIGH"), knob(79, "STEREO"), none()}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 11, 82, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

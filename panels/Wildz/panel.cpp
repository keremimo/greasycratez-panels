// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Wildz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(47, 49, 48), rgb(24, 26, 25), rgb(255, 255, 255), rgb(189, 190, 189), rgb(140, 112, 74), rgb(255, 255, 255)},
    {rgb(47, 49, 48), rgb(24, 26, 25), rgb(255, 255, 255), rgb(189, 190, 189), rgb(140, 112, 74), rgb(255, 255, 255)},
    {rgb(56, 23, 27), rgb(28, 12, 14), rgb(15, 7, 8), rgb(211, 204, 205), rgb(187, 176, 177), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 55, 56, 57, 58, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(51, "CUTOFF"), knob(16, "SPACE"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"WILD", Side::Dark, 3, {
        {knob(1, "WEATHER"), knob(86, "SNOW"), knob(2, "TIME OF DAY")},
        {knob(3, "TUNED"), knob(5, "A LEVEL"), knob(6, "B LEVEL")},
        {knob(7, "C LEVEL"), knob(8, "D LEVEL"), knob(9, "DEW")}},
     {66, 66, 66}},
    {"WILD 2", Side::Dark, 2, {
        {knob(10, "BARK"), knob(11, "BREEZE"), knob(12, "MOSS")},
        {knob(13, "TONE"), knob(14, "ATTACK"), knob(15, "RELEASE")}},
     {80, 80}},
    {"WILD 3", Side::Dark, 2, {
        {list(17, "A SOURCE"), list(25, "B SOURCE"), list(33, "C SOURCE")},
        {list(41, "D SOURCE"), knob(66, "BLEND X"), knob(67, "BLEND Y")}},
     {80, 80}},
    {"NATURE", Side::Dark, 3, {
        {knob(18, "A LIFE"), knob(19, "A NEAR"), knob(20, "A TUNED")},
        {knob(21, "A PITCH"), knob(22, "A FINE"), knob(23, "A PAN")},
        {knob(24, "A COLOR"), knob(26, "B LIFE"), knob(27, "B NEAR")}},
     {66, 66, 66}},
    {"NATURE 2", Side::Dark, 2, {
        {knob(28, "TUNED"), knob(29, "PITCH"), knob(30, "FINE")},
        {knob(31, "PAN"), knob(32, "COLOR"), none()}},
     {80, 80}},
    {"SYNTH", Side::Dark, 3, {
        {knob(34, "C LIFE"), knob(35, "C NEAR"), knob(36, "C TUNED")},
        {knob(37, "C PITCH"), knob(38, "C FINE"), knob(39, "C PAN")},
        {knob(40, "C COLOR"), knob(42, "D LIFE"), knob(43, "D NEAR")}},
     {66, 66, 66}},
    {"SYNTH 2", Side::Dark, 2, {
        {knob(44, "TUNED"), knob(45, "PITCH"), knob(46, "FINE")},
        {knob(47, "PAN"), knob(48, "COLOR"), none()}},
     {80, 80}},
    {"SHAPE", Side::Dark, 2, {
        {knob(49, "DECAY"), knob(50, "SUSTAIN"), knob(52, "RESONANCE")},
        {knob(53, "KEY TRACK"), knob(54, "ENV AMOUNT"), none()}},
     {80, 80}},
    {"SHAPE 2", Side::Dark, 3, {
        {knob(55, "FILTER ATTACK"), knob(56, "FILTER DECAY"), knob(57, "FLT SUSTAIN")},
        {knob(58, "FILTER REL"), knob(59, "VELOCITY"), list(60, "BEND RANGE")},
        {knob(61, "GLIDE"), none(), none()}},
     {48, 48, 48}, -1, env0, 64},
    {"MOVE", Side::Dark, 3, {
        {knob(62, "LFO RATE"), knob(63, "LFO DEPTH"), list(64, "LFO TARGET")},
        {list(65, "LFO SHAPE"), knob(68, "DRIFT"), knob(69, "DRIFT SPEED")},
        {knob(70, "GUSTS"), knob(71, "ANSWERING"), knob(72, "SWELL")}},
     {66, 66, 66}},
    {"MOVE 2", Side::Dark, 2, {
        {list(73, "OUTDOORS"), list(74, "KEY"), list(75, "SCALE")},
        {knob(4, "LIFE"), none(), none()}},
     {80, 80}},
    {"SPACE", Side::Dark, 2, {
        {knob(76, "SIZE"), knob(77, "DAMP"), knob(78, "PREDELAY")},
        {knob(79, "ECHO"), list(80, "ECHO TIME"), knob(81, "REPEATS")}},
     {80, 80}},
    {"SPACE 2", Side::Dark, 2, {
        {knob(82, "ECHO TONE"), knob(83, "WIDTH"), knob(84, "LOW CUT")},
        {knob(85, "SHIMMER"), none(), none()}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 14, 87, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

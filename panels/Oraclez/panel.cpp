// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Oraclez, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(50, 51, 53), rgb(27, 28, 30), rgb(255, 255, 255), rgb(190, 190, 191), rgb(159, 117, 98), rgb(16, 16, 18)},
    {rgb(50, 51, 53), rgb(27, 28, 30), rgb(255, 255, 255), rgb(190, 190, 191), rgb(159, 117, 98), rgb(16, 16, 18)},
    {rgb(57, 25, 29), rgb(29, 13, 15), rgb(16, 7, 8), rgb(211, 204, 205), rgb(188, 177, 178), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 22, 23, 24, 25, at); }
void env1(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 26, 27, 28, 29, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(18, "CUTOFF"), knob(19, "RESONANCE"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"ORACLEZ", Side::Dark, 2, {
        {knob(30, "PM FILT ENV"), knob(31, "PM OSC B"), knob(2, "A FREQ")},
        {knob(5, "A WIDTH"), knob(7, "B FREQ"), knob(8, "B FINE")}},
     {80, 80}},
    {"ORACLEZ 2", Side::Dark, 2, {
        {knob(12, "B WIDTH"), knob(15, "MIX A"), knob(16, "MIX B")},
        {knob(17, "NOISE"), knob(20, "ENV AMT"), knob(49, "VINTAGE")}},
     {80, 80}},
    {"ORACLEZ 3", Side::Dark, 2, {
        {knob(22, "ATTACK"), knob(23, "DECAY"), knob(24, "SUSTAIN")},
        {knob(25, "RELEASE"), none(), none()}},
     {66, 66}, -1, env0, 64},
    {"ORACLEZ 4", Side::Dark, 2, {
        {knob(26, "ATTACK"), knob(27, "DECAY"), knob(28, "SUSTAIN")},
        {knob(29, "RELEASE"), none(), none()}},
     {66, 66}, -1, env1, 64},
    {"ORACLEZ 5", Side::Dark, 3, {
        {toggle(32, "PM FREQ A"), toggle(33, "PM PW A"), toggle(34, "PM FILTER")},
        {toggle(3, "A SAW"), toggle(4, "A PULSE"), toggle(6, "SYNC")},
        {toggle(9, "B SAW"), toggle(10, "B TRIANGLE"), toggle(11, "B PULSE")}},
     {46, 46, 46}},
    {"ORACLEZ 6", Side::Dark, 2, {
        {toggle(13, "B LO FREQ"), toggle(14, "B KEYBOARD"), choice(1, "REV", "'78", "'80")},
        {list(55, "PROGRAM KEY"), none(), none()}},
     {80, 80}},
    {"MOD", Side::Dark, 2, {
        {knob(35, "LFO FREQ"), toggle(36, "LFO SAW"), toggle(37, "LFO TRIANGLE")},
        {toggle(38, "LFO SQUARE"), knob(39, "INITIAL AMT"), knob(40, "SOURCE MIX")}},
     {80, 80}},
    {"MOD 2", Side::Dark, 2, {
        {toggle(45, "FILTER"), toggle(41, "FREQ A"), toggle(42, "FREQ B")},
        {toggle(43, "PW A"), toggle(44, "PW B"), none()}},
     {60, 60}},
    {"FILTER", Side::Dark, 2, {
        {choice(21, "KBD TRACK", "OFF", "HALF", "FULL"), toggle(48, "RELEASE SW"), knob(52, "VEL FILTER")},
        {knob(53, "VEL AMP"), none(), none()}},
     {80, 80}},
    {"PLAY", Side::Dark, 2, {
        {toggle(47, "UNISON"), knob(46, "GLIDE"), list(50, "BEND RANGE")},
        {knob(51, "TUNE"), list(54, "BANK"), none()}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 11, 56, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

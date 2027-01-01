// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Crystalz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(35, 48, 37), rgb(14, 25, 16), rgb(255, 255, 255), rgb(186, 189, 186), rgb(200, 149, 76), rgb(16, 16, 18)},
    {rgb(35, 48, 37), rgb(14, 25, 16), rgb(255, 255, 255), rgb(186, 189, 186), rgb(200, 149, 76), rgb(16, 16, 18)},
    {rgb(52, 23, 23), rgb(26, 12, 12), rgb(14, 7, 7), rgb(210, 204, 204), rgb(186, 176, 176), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(200, 149, 76)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(14, "CUTOFF"), knob(16, "RESONANCE"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"CRYSTALZ", Side::Dark, 3, {
        {knob(32, "FINE TUNE"), knob(33, "PITCH"), list(35, "SEQ RATE")},
        {list(36, "SEQ DELAY"), knob(2, "OSC1 GAIN"), list(5, "OSC1 SHAPE")},
        {knob(3, "OSC2 GAIN"), list(6, "OSC2 SHAPE"), knob(4, "OSC3 GAIN")}},
     {66, 66, 66}},
    {"CRYSTALZ 2", Side::Dark, 3, {
        {list(7, "OSC3 SHAPE"), knob(11, "MOD RATE"), knob(12, "MOD DEPTH")},
        {knob(26, "GLIDE SPEED"), knob(15, "ENV AMOUNT"), knob(17, "FLT ATTACK")},
        {knob(19, "FLT SUSTAIN"), knob(18, "FLT DECAY"), knob(20, "FLT RELEASE")}},
     {66, 66, 66}},
    {"CRYSTALZ 3", Side::Dark, 3, {
        {knob(37, "SEQ GAIN"), knob(21, "AMP ATTACK"), knob(23, "AMP SUSTAIN")},
        {knob(38, "KEYS GAIN"), knob(22, "AMP DECAY"), knob(24, "AMP RELEASE")},
        {choice(1, "CHORUSING", "SLOW", "FAST"), choice(34, "SEQUENCER", "PLAY", "OFF", "RECORD"), choice(8, "OSC1 OCTAVE", "LOW", "HIGH")}},
     {66, 66, 66}},
    {"CRYSTALZ 4", Side::Dark, 2, {
        {choice(9, "OSC2 OCTAVE", "LOW", "HIGH"), choice(10, "OSC3 OCTAVE", "LOW", "HIGH"), list(13, "MOD DEST")},
        {choice(25, "KEY MODE", "POLY", "MONO"), none(), none()}},
     {80, 80}},
    {"OSCILLATORS", Side::Dark, 1, {
        {knob(28, "WIDTH"), none(), none()}},
     {90}},
    {"FILTER & AMP", Side::Dark, 1, {
        {knob(27, "VELOCITY"), none(), none()}},
     {90}},
    {"SEQUENCER", Side::Dark, 2, {
        {choice(41, "RECORD BY", "PLAYING", "STEPS"), choice(42, "STEP LENGTH", "1/16", "1/8", "1/4"), toggle(43, "REST")},
        {toggle(44, "TIE"), toggle(45, "ERASE"), none()}},
     {80, 60}},
    {"PLAY", Side::Dark, 2, {
        {list(39, "BEND RANGE"), choice(40, "WHEEL TO", "MOD", "CUTOFF"), knob(29, "ECHO MIX")},
        {list(30, "ECHO TIME"), knob(31, "ECHO REPEAT"), none()}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 9, 46, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

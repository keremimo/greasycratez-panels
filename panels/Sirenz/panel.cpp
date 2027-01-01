// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Sirenz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(52, 55, 53), rgb(29, 31, 30), rgb(255, 255, 255), rgb(190, 191, 191), rgb(201, 116, 36), rgb(16, 16, 18)},
    {rgb(52, 55, 53), rgb(29, 31, 30), rgb(255, 255, 255), rgb(190, 191, 191), rgb(201, 116, 36), rgb(16, 16, 18)},
    {rgb(58, 26, 29), rgb(29, 13, 15), rgb(16, 7, 8), rgb(212, 205, 205), rgb(188, 177, 178), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(201, 116, 36)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(21, "CUTOFF"), knob(22, "RESONANCE"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PLAY", Side::Dark, 3, {
        {toggle(72, "SIREN KEY"), toggle(73, "SHOT KEY"), toggle(74, "THROW KEY")},
        {toggle(75, "CUT KEY"), toggle(76, "HOWL KEY"), toggle(77, "KICK KEY")},
        {list(1, "SIREN"), knob(2, "PITCH"), knob(3, "RATE")}},
     {46, 46, 66}},
    {"PLAY 2", Side::Dark, 2, {
        {knob(4, "DEPTH"), knob(5, "ECHO SEND"), knob(6, "ECHO TIME")},
        {knob(7, "FEEDBACK"), list(8, "BIG KNOB"), none()}},
     {80, 80}},
    {"TONE", Side::Dark, 3, {
        {list(9, "TONE"), knob(10, "COLOUR"), knob(11, "GLIDE")},
        {knob(12, "BATTERY"), knob(13, "OSC 2"), knob(14, "INTERVAL")},
        {knob(15, "DETUNE"), knob(16, "JITTER"), knob(17, "NOISE")}},
     {66, 66, 66}},
    {"TONE 2", Side::Dark, 2, {
        {knob(18, "NOISE DECAY"), knob(19, "NOISE TONE"), knob(20, "TOY STEP")},
        {knob(23, "DRIVE"), list(24, "SPEAKER"), none()}},
     {80, 80}},
    {"SWEEP", Side::Dark, 3, {
        {list(25, "SHAPE"), choice(26, "DIRECTION", "Normal", "Flipped"), list(27, "SWEEP SYNC")},
        {choice(28, "SPEED", "Slow", "Mid", "Fast"), knob(29, "CHARGE"), knob(30, "DISCHARGE")},
        {list(31, "DRIFT WAVE"), list(32, "DRIFT TO"), knob(33, "DRIFT RATE")}},
     {66, 66, 66}},
    {"SWEEP 2", Side::Dark, 2, {
        {knob(34, "DRIFT AMOUNT"), knob(35, "FIRST SWEEP"), toggle(36, "RESTART")},
        {knob(37, "ATTACK"), knob(38, "PAD RANGE"), none()}},
     {80, 80}},
    {"SHOT", Side::Dark, 3, {
        {knob(39, "SHOT AMOUNT"), knob(40, "SHOT TIME"), knob(41, "SHOT CURVE")},
        {knob(42, "REPEAT"), knob(43, "DECAY"), knob(44, "FILTER SWEEP")},
        {knob(45, "PITCH SWEEP"), knob(46, "VELOCITY"), none()}},
     {66, 66, 66}},
    {"ECHO", Side::Dark, 2, {
        {choice(47, "TIME MODE", "Free", "Synced"), knob(48, "LOW CUT"), knob(49, "HIGH CUT")},
        {knob(50, "WOW"), knob(51, "FLUTTER"), knob(52, "SECOND HEAD")}},
     {80, 80}},
    {"ECHO 2", Side::Dark, 2, {
        {knob(53, "PING WIDTH"), knob(54, "ECHO LEVEL"), knob(55, "TAPE DRIVE")},
        {knob(56, "THROW LEVEL"), knob(57, "HOWL PUSH"), knob(58, "TIME GLIDE")}},
     {80, 80}},
    {"SPACE", Side::Dark, 2, {
        {knob(59, "SPRING"), knob(60, "SPRING DECAY"), knob(61, "SPRING TONE")},
        {knob(62, "KICK LEVEL"), knob(63, "WIDTH"), none()}},
     {80, 80}},
    {"KEYS", Side::Dark, 3, {
        {choice(64, "KEYS", "Pitch", "Sirens"), choice(65, "TRIGGER", "Hold", "Latch"), choice(66, "VOICES", "Mono", "Stack 4")},
        {knob(67, "BEND"), list(68, "MOD WHEEL"), list(69, "AFTERTOUCH")},
        {knob(70, "TRANSPOSE"), knob(71, "FINE TUNE"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 12, 78, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

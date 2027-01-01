// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Moorz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(49, 48, 37), rgb(26, 25, 16), rgb(255, 255, 255), rgb(190, 189, 186), rgb(166, 164, 108), rgb(16, 16, 18)},
    {rgb(49, 48, 37), rgb(26, 25, 16), rgb(255, 255, 255), rgb(190, 189, 186), rgb(166, 164, 108), rgb(16, 16, 18)},
    {rgb(56, 23, 23), rgb(28, 12, 12), rgb(15, 7, 7), rgb(211, 204, 204), rgb(187, 176, 176), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(24, "REVERB MIX"), knob(14, "FILTER"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PLAY", Side::Dark, 3, {
        {knob(3, "FAR"), knob(2, "LOW"), knob(4, "STRAY")},
        {toggle(28, "PUMP 1"), toggle(29, "PUMP 2"), toggle(30, "PUMP 3")},
        {toggle(31, "PUMP 4"), toggle(36, "SPARKLE"), list(1, "SOUND")}},
     {66, 46, 66}},
    {"PLAY 2", Side::Dark, 2, {
        {knob(16, "STARVE"), knob(17, "STRAY AMT"), knob(18, "WEAR")},
        {knob(15, "EXPRESSION"), knob(20, "DELAY MIX"), none()}},
     {80, 80}},
    {"LAYERS", Side::Dark, 3, {
        {toggle(7, "LOW ZERO"), toggle(10, "FAR ZERO"), toggle(13, "STRAY ZERO")},
        {knob(5, "LOW TUNE"), knob(6, "LOW FINE"), knob(43, "LOW TONE")},
        {knob(44, "LOW DRIVE"), knob(8, "FAR TUNE"), knob(9, "FAR FINE")}},
     {46, 66, 66}},
    {"LAYERS 2", Side::Dark, 2, {
        {knob(45, "FAR TONE"), knob(46, "FAR WATER"), knob(11, "STRAY TUNE")},
        {knob(12, "STRAY FINE"), knob(48, "STRAY TONE"), knob(47, "STRAY SPEED")}},
     {80, 80}},
    {"LAYERS 3", Side::Dark, 2, {
        {knob(39, "ATTACK"), knob(40, "RELEASE"), knob(41, "VELOCITY")},
        {list(42, "BEND RANGE"), none(), none()}},
     {80, 80}},
    {"SPACE", Side::Dark, 2, {
        {list(21, "DELAY TIME"), knob(22, "DELAY FDBK"), knob(23, "DELAY TONE")},
        {knob(25, "REVERB TIME"), knob(26, "REVERB TONE"), knob(27, "COMPRESS")}},
     {80, 80}},
    {"SPACE 2", Side::Dark, 2, {
        {knob(19, "WOBBLE"), knob(49, "WOW"), knob(50, "WOW RATE")},
        {knob(51, "WIDTH"), none(), none()}},
     {80, 80}},
    {"MOTION", Side::Dark, 2, {
        {knob(32, "PUMP TIME"), knob(33, "PUMP DEPTH"), list(34, "PUMP SYNC")},
        {list(35, "PUMP SHAPE"), knob(37, "SPARK LEVEL"), knob(38, "SPARK LENGTH")}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 9, 52, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

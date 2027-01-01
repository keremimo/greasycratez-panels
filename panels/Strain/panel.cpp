// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Strain, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(42, 43, 44), rgb(20, 21, 22), rgb(255, 255, 255), rgb(188, 188, 188), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(42, 43, 44), rgb(20, 21, 22), rgb(255, 255, 255), rgb(188, 188, 188), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(54, 22, 26), rgb(27, 11, 13), rgb(15, 6, 7), rgb(211, 204, 205), rgb(187, 176, 177), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
constexpr Files files {80, 87, 7, 79, 78, 75, 76, 77, 3};

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(1, "STRETCH"), knob(4, "START"), knob(0, "LEVEL")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"FILES", Side::Files, 1, {
        {knob(96, "BANK"), none(), none()}},
     {62}, -1, nullptr, 138, nullptr, false, -1, 0, &files},
    {"MAIN", Side::Dark, 3, {
        {toggle(94, "SAMPLE PREV"), toggle(95, "SAMPLE NEXT"), toggle(8, "PLAY")},
        {toggle(9, "FREEZE"), toggle(10, "LOOP"), toggle(11, "REWIND")},
        {toggle(53, "HARMONICS ON"), toggle(54, "TONAL ON"), toggle(55, "OCTAVE ON")}},
     {46, 46, 46}},
    {"MAIN 2", Side::Dark, 2, {
        {toggle(56, "RATIO ON"), toggle(57, "SPREAD ON"), toggle(58, "COMPRESS ON")},
        {toggle(59, "PITCH ON"), toggle(60, "SHIFT ON"), toggle(61, "FILTER ON")}},
     {60, 60}},
    {"MAIN 3", Side::Dark, 2, {
        {toggle(62, "FREE FLT ON"), list(2, "FFT SIZE"), list(3, "WINDOW")},
        {knob(5, "END"), list(6, "PLAYHEAD"), choice(7, "DIRECTION", "Fwd", "Ping", "Rev")}},
     {80, 80}},
    {"SPECTRAL", Side::Dark, 3, {
        {knob(12, "PITCH SHIFT"), knob(13, "FREQ SHIFT"), knob(14, "SPREAD")},
        {knob(15, "BINAURAL"), knob(16, "TONAL/NOISE"), knob(17, "T/N BANDWIDTH")},
        {knob(18, "COMPRESS"), knob(19, "SMOOTH"), knob(20, "HARM COUNT")}},
     {66, 66, 66}},
    {"SPECTRAL 2", Side::Dark, 3, {
        {knob(21, "HARM BASE"), knob(22, "HARM BANDWIDTH"), toggle(23, "HARM GAUSS")},
        {knob(24, "LOW CUT"), knob(25, "HIGH CUT"), knob(26, "DAMP")},
        {toggle(27, "STOP BAND"), none(), none()}},
     {66, 66, 46}},
    {"MIXERS", Side::Dark, 3, {
        {knob(28, "OCTAVE -3"), knob(29, "OCTAVE -2"), knob(30, "OCTAVE -1")},
        {knob(31, "OCTAVE 0"), knob(32, "OCTAVE +1"), knob(33, "OCTAVE +1.5")},
        {knob(34, "OCTAVE +2"), knob(35, "OCTAVE +3"), knob(36, "RATIO 1")}},
     {66, 66, 66}},
    {"MIXERS 2", Side::Dark, 3, {
        {knob(40, "LEVEL 1"), knob(37, "2"), knob(41, "LEVEL 2")},
        {knob(38, "3"), knob(42, "LEVEL 3"), knob(39, "4")},
        {knob(43, "LEVEL 4"), none(), none()}},
     {66, 66, 66}},
    {"FREE FILTER", Side::Dark, 3, {
        {knob(44, "BAND 62"), knob(45, "BAND 125"), knob(46, "BAND 250")},
        {knob(47, "BAND 500"), knob(48, "BAND 1K"), knob(49, "BAND 2K")},
        {knob(50, "BAND 4K"), knob(51, "BAND 8K"), list(52, "FF SHAPE")}},
     {66, 66, 66}},
    {"PLAY", Side::Dark, 2, {
        {knob(63, "ATTACK"), knob(64, "RELEASE"), choice(65, "VELOCITY", "Off", "Soft", "Full")},
        {list(66, "VOICES"), knob(67, "ROOT KEY"), knob(68, "BEND RANGE")}},
     {80, 80}},
    {"PLAY 2", Side::Dark, 2, {
        {toggle(69, "KEYTRACK"), toggle(70, "MONO"), choice(71, "WIDTH", "Mono", "Wide", "Huge")},
        {knob(72, "GLIDE"), knob(73, "MOD DEPTH"), none()}},
     {80, 80}},
    {"SAMPLE", Side::Dark, 1, {
        {knob(74, "BROWSE"), none(), none()}},
     {90}}};
constexpr Spec panel {&theme, pages, 13, 97, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

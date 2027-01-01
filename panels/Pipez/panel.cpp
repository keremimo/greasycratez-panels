// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Pipez, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(68, 62, 59), rgb(42, 37, 34), rgb(255, 255, 255), rgb(195, 194, 192), rgb(154, 124, 104), rgb(16, 16, 18)},
    {rgb(68, 62, 59), rgb(42, 37, 34), rgb(255, 255, 255), rgb(195, 194, 192), rgb(154, 124, 104), rgb(16, 16, 18)},
    {rgb(64, 28, 32), rgb(32, 14, 16), rgb(18, 8, 9), rgb(213, 205, 206), rgb(190, 178, 179), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(50, "BRIGHTNESS"), knob(1, "SWELL PEDAL"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PLAY", Side::Dark, 2, {
        {knob(2, "CRESCENDO"), knob(3, "CHURCH"), toggle(4, "TREM SWELL")},
        {toggle(5, "TREM GREAT"), toggle(6, "ZIMBELSTERN"), toggle(7, "SWELL-GREAT")}},
     {80, 60}},
    {"STOPS", Side::Dark, 3, {
        {toggle(8, "BOURDON"), toggle(9, "PRINCIPAL"), toggle(10, "ROHR FLUTE")},
        {toggle(11, "OCTAVE"), toggle(12, "QUINT"), toggle(13, "FIFTEENTH")},
        {toggle(14, "MIXTURE"), toggle(15, "TRUMPET"), toggle(16, "GEDECKT")}},
     {46, 46, 46}},
    {"STOPS 2", Side::Dark, 3, {
        {toggle(17, "GAMBA"), toggle(18, "CELESTE"), toggle(19, "FLUTE")},
        {toggle(20, "NAZARD"), toggle(21, "FLAGEOLET"), toggle(22, "TIERCE")},
        {toggle(23, "OBOE"), none(), none()}},
     {46, 46, 46}},
    {"PEDAL", Side::Dark, 2, {
        {toggle(24, "UNTERSATZ"), toggle(25, "SUBBASS"), toggle(26, "OCTAVE")},
        {toggle(27, "GEDACKT"), toggle(28, "QUINT"), toggle(29, "CHORAL BASS")}},
     {60, 60}},
    {"PEDAL 2", Side::Dark, 2, {
        {toggle(30, "TROMBONE"), toggle(31, "SCHALMEY"), toggle(32, "GREAT-PEDAL")},
        {toggle(33, "SWELL-PEDAL"), toggle(34, "SWELL SUB 16"), toggle(35, "SWELL SUPER 4")}},
     {60, 60}},
    {"VOICE", Side::Dark, 3, {
        {knob(36, "CHIFF"), knob(37, "WIND NOISE"), knob(38, "WIND SAG")},
        {knob(39, "OUT OF TUNE"), knob(40, "TREM RATE"), knob(41, "TREM DEPTH")},
        {knob(42, "CELESTE BEAT"), knob(43, "VELOCITY"), choice(44, "KEYS PLAY", "Great", "Swell")}},
     {66, 66, 66}},
    {"VOICE 2", Side::Dark, 2, {
        {list(45, "PEDAL KEYS"), knob(46, "SPLIT POINT"), knob(47, "TRANSPOSE")},
        {list(48, "TEMPERAMENT"), knob(49, "FINE TUNE"), knob(51, "PEDAL LEVEL")}},
     {80, 80}},
    {"CHURCH", Side::Dark, 3, {
        {knob(52, "SIZE"), knob(53, "DECAY"), knob(54, "DAMPING")},
        {knob(55, "PRE-DELAY"), knob(56, "WIDTH"), knob(57, "DISTANCE")},
        {knob(58, "BELL LEVEL"), knob(59, "BOX DEPTH"), knob(60, "BOX TONE")}},
     {66, 66, 66}},
    {"CHURCH 2", Side::Dark, 2, {
        {knob(61, "RELEASE"), knob(62, "BASS"), knob(63, "TREBLE")},
        {knob(64, "WARMTH"), none(), none()}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 10, 65, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

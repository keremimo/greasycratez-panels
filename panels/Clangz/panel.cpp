// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Clangz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(222, 221, 221), rgb(172, 170, 170), rgb(16, 16, 18), rgb(56, 56, 57), rgb(16, 16, 18), rgb(255, 255, 255)},
    {rgb(222, 221, 221), rgb(172, 170, 170), rgb(16, 16, 18), rgb(56, 56, 57), rgb(16, 16, 18), rgb(255, 255, 255)},
    {rgb(120, 86, 90), rgb(61, 44, 46), rgb(34, 24, 25), rgb(225, 218, 219), rgb(209, 198, 199), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(47, "SPACE"), knob(23, "MIX OSC2"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PLAY", Side::Dark, 3, {
        {choice(3, "OSC1 RANGE", "LO", "HI"), choice(42, "AMP ENV", "ENV 1", "ENV 2"), choice(11, "CM2", "KB 1", "KB1+MIX")},
        {toggle(52, "GLIDE SWITCH"), toggle(39, "SUSTAIN SW"), knob(24, "MIX OSC3")},
        {knob(25, "MIX OSC4"), knob(26, "NOISE/EXT"), knob(27, "FILTER TUNE")}},
     {66, 66, 66}},
    {"PLAY 2", Side::Dark, 2, {
        {knob(28, "RESONANCE"), knob(29, "LP-BP-HP"), knob(30, "CUT OSC1<>ENV2")},
        {knob(10, "GLIDE"), knob(41, "MODULATOR"), none()}},
     {80, 80}},
    {"OSC", Side::Dark, 3, {
        {list(5, "CM1"), knob(4, "OSC1 SENS"), knob(2, "OSC1 TUNE")},
        {list(1, "OSC1 COLOR"), choice(12, "OSC2 OCTAVE", "-1", "0", "+1"), knob(13, "OSC2 TUNE")},
        {knob(14, "OSC2 COLOR"), list(15, "CM3"), choice(16, "OSC3 OCTAVE", "-1", "0", "+1")}},
     {66, 66, 66}},
    {"OSC 2", Side::Dark, 2, {
        {knob(17, "OSC3 TUNE"), knob(18, "OSC3 COLOR"), choice(19, "CM4", "CM 3", "Manual", "MIX")},
        {list(20, "OSC4 OCTAVE"), knob(21, "OSC4 TUNE"), knob(22, "OSC4 COLOR")}},
     {80, 80}},
    {"PITCH", Side::Dark, 3, {
        {knob(6, "BUS OSC1<>ENV1"), knob(7, "BUS OSC4<>S&H"), knob(40, "S&H RATE")},
        {list(46, "S&H SYNC"), knob(8, "KEYS/OCTAVE"), knob(9, "KEYS FINE")},
        {knob(51, "FINE TUNE"), knob(45, "DRIFT"), list(50, "BEND RANGE")}},
     {66, 66, 66}},
    {"SHAPE", Side::Dark, 3, {
        {knob(31, "CUT OSC4<>S&H"), knob(32, "TRACK KB1<>KB2"), knob(33, "ENV1 ATTACK")},
        {knob(34, "ENV1 DECAY"), knob(35, "ENV1 SUSTAIN"), knob(36, "ENV2 ATTACK")},
        {knob(37, "ENV2 DECAY"), knob(38, "ENV2 SUSTAIN"), none()}},
     {66, 66, 66}},
    {"MIX", Side::Dark, 2, {
        {knob(43, "EXT LEVEL"), knob(44, "PREAMP"), knob(49, "VELOCITY>AMP")},
        {knob(48, "SPACE SIZE"), none(), none()}},
     {80, 80}},
    {"PATCH 1", Side::Dark, 2, {
        {list(53, "OSC1 CV"), knob(71, "OSC1 CV AMT"), list(54, "OSC2 CV")},
        {knob(72, "OSC2 CV AMT"), list(55, "OSC3 CV"), knob(73, "OSC3 CV AMT")}},
     {80, 80}},
    {"PATCH 1B", Side::Dark, 2, {
        {list(56, "OSC4 CV"), knob(74, "OSC4 CV AMT"), list(57, "SEQ CV")},
        {knob(75, "SEQ CV AMT"), list(58, "MOD BUS EXT"), knob(76, "MOD BUS EXT AMT")}},
     {80, 80}},
    {"PATCH 2", Side::Dark, 3, {
        {list(59, "MIXER EXT"), knob(77, "MIXER EXT AMT"), list(60, "FILTER IN")},
        {knob(78, "FILTER IN AMT"), list(61, "FILTER CV EXT"), knob(79, "FLT CV EXT AMT")},
        {list(67, "AMP CV"), knob(85, "AMP CV AMT"), list(65, "MOD AUDIO IN")}},
     {66, 66, 66}},
    {"PATCH 2B", Side::Dark, 3, {
        {knob(83, "MOD AUDIO IN AMT"), list(66, "MOD SOURCE"), knob(84, "MOD SOURCE AMT")},
        {list(68, "OUTPUT EXT"), knob(86, "OUTPUT EXT AMT"), list(69, "PREAMP IN")},
        {knob(87, "PREAMP IN AMT"), none(), none()}},
     {66, 66, 66}},
    {"PATCH 3", Side::Dark, 3, {
        {list(63, "ENV TRIG"), list(64, "ENV2 TRIG"), list(62, "S&H TRIG")},
        {list(70, "GLIDE JACK"), knob(81, "ENV TRIG AMT"), knob(82, "ENV2 TRIG AMT")},
        {knob(80, "S&H TRIG AMT"), knob(88, "GLIDE JACK AMT"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 13, 89, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

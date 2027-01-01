// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Wavez, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(56, 105, 177), rgb(32, 73, 133), rgb(255, 255, 255), rgb(240, 243, 248), rgb(86, 233, 219), rgb(16, 16, 18)},
    {rgb(56, 105, 177), rgb(32, 73, 133), rgb(255, 255, 255), rgb(240, 243, 248), rgb(86, 233, 219), rgb(16, 16, 18)},
    {rgb(59, 44, 74), rgb(30, 22, 38), rgb(16, 12, 21), rgb(212, 209, 215), rgb(188, 183, 193), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(86, 233, 219)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(16, "CUTOFF"), knob(17, "EMPHASIS"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PANEL", Side::Dark, 3, {
        {knob(29, "WAVETABLE"), list(31, "SUB MODE"), list(53, "KEY MODE")},
        {list(3, "LFO SHAPE"), list(58, "ARP"), knob(1, "BASIS")},
        {knob(2, "LFO DELAY"), knob(4, "LFO RATE"), knob(8, "ENV1 ATTACK")}},
     {66, 66, 66}},
    {"PANEL 2", Side::Dark, 3, {
        {knob(9, "ENV1 DECAY"), knob(10, "ENV1 SUST"), knob(11, "ENV1 REL")},
        {knob(19, "WAVES"), knob(20, "SUB WAVES"), knob(5, "ENV3 ATTACK")},
        {knob(6, "ENV3 DECAY"), knob(7, "ENV3 ATT"), knob(12, "ENV2 ATTACK")}},
     {66, 66, 66}},
    {"PANEL 3", Side::Dark, 3, {
        {knob(13, "ENV2 DECAY"), knob(14, "ENV2 SUST"), knob(15, "ENV2 REL")},
        {knob(21, "ENV1 VCF"), knob(22, "ENV2 VCA"), knob(23, "ENV1 WAVES")},
        {knob(18, "DRIVE"), toggle(30, "UPPER WAVES"), choice(24, "SLOPE", "24 dB", "12 dB")}},
     {66, 66, 66}},
    {"PANEL 4", Side::Dark, 2, {
        {toggle(25, "TUBE"), choice(26, "WAVE INTERP", "Stepped", "Smooth"), toggle(28, "DAC IMAGES")},
        {toggle(62, "ARP HOLD"), none(), none()}},
     {80, 60}},
    {"WAVES", Side::Dark, 3, {
        {list(32, "OCTAVE"), knob(35, "OSC/SUB"), knob(33, "SUB SEMI")},
        {knob(34, "SUB DETUNE"), knob(42, "LFO>WAVES"), knob(37, "KEY>WAVES")},
        {knob(41, "VEL>WAVES"), list(27, "BITS"), none()}},
     {66, 66, 66}},
    {"MOD", Side::Dark, 3, {
        {knob(43, "LFO>PITCH"), knob(44, "LFO>VCF"), knob(45, "LFO>VCA")},
        {knob(38, "KEY>VCF"), knob(47, "WHEEL>WAVES"), list(46, "LFO DEPTH")},
        {knob(39, "VEL>VCF"), knob(40, "VEL>VCA"), choice(36, "ENV3 TO", "Osc+Sub", "Osc", "Sub")}},
     {66, 66, 66}},
    {"MOD 2", Side::Dark, 2, {
        {knob(48, "TOUCH>WAVES"), knob(49, "TOUCH>VCF"), knob(50, "TOUCH>VCA")},
        {list(51, "BEND RANGE"), none(), none()}},
     {80, 80}},
    {"PLAY", Side::Dark, 3, {
        {list(54, "VOICES"), knob(55, "UNI DETUNE"), knob(52, "GLIDE")},
        {knob(57, "SPREAD"), knob(56, "ANALOG"), knob(61, "ARP GATE")},
        {list(59, "ARP RATE"), list(60, "ARP OCTAVES"), none()}},
     {66, 66, 66}},
    {"TUNE", Side::Dark, 3, {
        {knob(66, "SEMI 2"), knob(67, "SEMI 3"), knob(68, "SEMI 4")},
        {list(64, "BEND TO"), knob(69, "MOD WHEEL"), choice(65, "LFO PITCH TO", "Osc+Sub", "Osc", "Sub")},
        {knob(63, "KEY>VCA"), none(), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 10, 70, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

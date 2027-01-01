// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Notchz FX, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(220, 211, 194), rgb(169, 162, 147), rgb(16, 16, 18), rgb(55, 53, 51), rgb(16, 16, 18), rgb(255, 255, 255)},
    {rgb(215, 208, 192), rgb(165, 159, 146), rgb(16, 16, 18), rgb(54, 53, 51), rgb(16, 16, 18), rgb(255, 255, 255)},
    {rgb(117, 81, 80), rgb(59, 41, 40), rgb(32, 23, 22), rgb(225, 217, 216), rgb(208, 196, 196), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"PANEL", Side::Face, 2, {
        {knob(1, "CUTOFF"), knob(2, "RESONANCE"), knob(3, "SWEEP")},
        {toggle(5, "BAND-PASS"), choice(8, "ENVELOPE MODE", "Follow", "Trigger"), knob(9, "SENSITIVITY")}},
     {61, 61}, -1, picture, 78},
    {"PANEL 2", Side::Dark, 2, {
        {knob(10, "ENV ATTACK"), knob(11, "ENV DECAY"), knob(12, "ENV TO CUTOFF")},
        {knob(13, "ENV TO SWEEP"), knob(17, "LFO TO CUTOFF"), knob(18, "LFO TO SWEEP")}},
     {80, 80}},
    {"PANEL 3", Side::Dark, 2, {
        {knob(6, "OVERLOAD"), knob(20, "DRIVE"), knob(4, "MIX")},
        {knob(0, "VOLUME"), none(), none()}},
     {80, 80}},
    {"LFO", Side::Dark, 2, {
        {knob(14, "LFO RATE"), list(15, "LFO SHAPE"), list(16, "LFO SYNC")},
        {knob(19, "LFO STEREO"), knob(7, "INPUT"), none()}},
     {80, 80}},
    {"FX", Side::Dark, 2, {
        {knob(23, "CHORUS"), knob(24, "CHORUS RATE"), knob(21, "LOW")},
        {knob(22, "HIGH"), knob(25, "ECHO"), list(26, "ECHO TIME")}},
     {80, 80}},
    {"FX 2", Side::Dark, 2, {
        {knob(27, "ECHO REPEATS"), knob(28, "ECHO TONE"), knob(29, "REVERB")},
        {knob(30, "REVERB SIZE"), knob(31, "REVERB DAMP"), knob(32, "REV PRE-DELAY")}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 6, 33, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, 1};
} // namespace
KIT_PANEL(panel)

// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Twentyz FX, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(53, 54, 55), rgb(30, 30, 31), rgb(255, 255, 255), rgb(191, 191, 191), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(51, 52, 53), rgb(28, 29, 30), rgb(255, 255, 255), rgb(190, 190, 191), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(58, 25, 29), rgb(29, 13, 15), rgb(16, 7, 8), rgb(212, 204, 205), rgb(188, 177, 178), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 18, 19, 20, 21, at); }

const Page pages[] {
    {"PANEL", Side::Face, 2, {
        {knob(5, "DRIVE"), knob(6, "ENV AMOUNT"), knob(3, "MIX")},
        {knob(0, "VOLUME"), knob(4, "HP CUTOFF"), knob(7, "HP PEAK")}},
     {61, 61}, -1, picture, 78},
    {"PANEL 2", Side::Dark, 3, {
        {knob(8, "HP MG"), knob(10, "HP EG2/EXT"), knob(1, "LP CUTOFF")},
        {knob(2, "LP PEAK"), knob(9, "LP MG"), knob(11, "LP EG2/EXT")},
        {knob(39, "LOW CUT"), knob(40, "HIGH CUT"), knob(41, "THRESHOLD")}},
     {66, 66, 66}},
    {"PANEL 3", Side::Dark, 2, {
        {list(43, "VCA MODE"), list(48, "TOTAL IN"), list(49, "PITCH IN")},
        {list(50, "HP FREQ IN"), list(51, "LP FREQ IN"), none()}},
     {80, 80}},
    {"INPUT", Side::Dark, 3, {
        {knob(38, "INPUT"), list(44, "AUDIO IN"), choice(45, "CHANNELS", "Stereo", "Mono")},
        {knob(42, "ENV RELEASE"), knob(46, "TRACK MIX"), knob(47, "CV ADJUST")},
        {knob(35, "TUNE"), knob(36, "PORTAMENTO"), none()}},
     {66, 66, 66}},
    {"FILTER", Side::Dark, 2, {
        {knob(22, "RETURN"), knob(23, "NOISE"), knob(12, "MG RATE")},
        {knob(13, "MG SHAPE"), knob(24, "MOD VCA"), choice(37, "NOISE TYPE", "White", "Pink")}},
     {80, 80}},
    {"ENVELOPES", Side::Dark, 1, {
        {knob(14, "DELAY"), knob(15, "ATTACK"), knob(16, "RELEASE")}},
     {90}},
    {"ENVELOPES 2", Side::Dark, 3, {
        {knob(18, "ATTACK"), knob(19, "DECAY"), knob(20, "SUSTAIN")},
        {knob(21, "RELEASE"), knob(25, "PITCH MG"), knob(26, "PITCH EG1")},
        {knob(17, "EG2 HOLD"), none(), none()}},
     {48, 48, 48}, -1, env0, 64},
    {"PATCH", Side::Dark, 1, {
        {list(52, "MOD VCA IN"), list(53, "INITIAL GAIN"), none()}},
     {90}},
    {"UTILITIES", Side::Dark, 2, {
        {list(54, "S/H INPUT"), list(55, "S/H CLOCK"), list(56, "EG TRIGGER")},
        {list(57, "EG1 TRIGGER"), list(58, "MOD CONTROL"), list(59, "EXT SIGNAL")}},
     {80, 80}},
    {"TRACKING", Side::Dark, 3, {
        {knob(28, "VCO 1 LEVEL"), knob(27, "PULSE WIDTH"), list(30, "WAVE 1")},
        {list(32, "SCALE 1"), knob(29, "VCO 2 LEVEL"), knob(34, "PITCH 2")},
        {list(31, "WAVE 2"), list(33, "SCALE 2"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 10, 60, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

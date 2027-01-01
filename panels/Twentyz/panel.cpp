// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Twentyz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(51, 52, 53), rgb(28, 29, 30), rgb(255, 255, 255), rgb(190, 190, 191), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(51, 52, 53), rgb(28, 29, 30), rgb(255, 255, 255), rgb(190, 190, 191), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(58, 25, 29), rgb(29, 13, 15), rgb(16, 7, 8), rgb(212, 204, 205), rgb(188, 177, 178), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 16, 17, 18, 19, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(1, "LP CUTOFF"), knob(2, "LP PEAK"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PANEL", Side::Dark, 3, {
        {knob(34, "PORTAMENTO"), knob(26, "VCO 1 LEVEL"), knob(27, "VCO 2 LEVEL")},
        {knob(3, "HP CUTOFF"), knob(5, "HP PEAK"), knob(6, "HP MG")},
        {knob(8, "HP EG2/EXT"), knob(7, "LP MG"), knob(9, "LP EG2/EXT")}},
     {66, 66, 66}},
    {"PANEL 2", Side::Dark, 3, {
        {knob(16, "ATTACK"), knob(17, "DECAY"), knob(18, "SUSTAIN")},
        {knob(19, "RELEASE"), list(42, "TOTAL IN"), list(43, "PITCH IN")},
        {list(44, "HP FREQ IN"), list(45, "LP FREQ IN"), none()}},
     {48, 48, 48}, -1, env0, 64},
    {"VCO", Side::Dark, 3, {
        {knob(25, "PULSE WIDTH"), list(28, "WAVE 1"), list(30, "SCALE 1")},
        {knob(32, "PITCH 2"), list(29, "WAVE 2"), list(31, "SCALE 2")},
        {knob(33, "TUNE"), knob(37, "BEND RANGE"), knob(36, "WHEEL")}},
     {66, 66, 66}},
    {"VCO 2", Side::Dark, 2, {
        {knob(4, "DRIVE"), knob(20, "RETURN"), knob(21, "NOISE")},
        {choice(35, "NOISE TYPE", "White", "Pink"), none(), none()}},
     {80, 80}},
    {"FILTER", Side::Dark, 1, {
        {knob(10, "MG RATE"), knob(11, "MG SHAPE"), knob(22, "MOD VCA")}},
     {90}},
    {"ENVELOPES", Side::Dark, 3, {
        {knob(12, "EG1 DELAY"), knob(13, "EG1 ATTACK"), knob(14, "EG1 RELEASE")},
        {knob(23, "PITCH MG"), knob(24, "PITCH EG1"), knob(15, "EG2 HOLD")},
        {knob(40, "VELOCITY"), choice(39, "TRIGGER", "Single", "Multi"), choice(41, "BUTTON", "Up", "Down")}},
     {66, 66, 66}},
    {"PATCH", Side::Dark, 1, {
        {list(46, "MOD VCA IN"), list(47, "INITIAL GAIN"), none()}},
     {90}},
    {"UTILITIES", Side::Dark, 2, {
        {list(48, "S/H INPUT"), list(49, "S/H CLOCK"), list(50, "EG TRIGGER")},
        {list(51, "EG1 TRIGGER"), list(52, "MOD CONTROL"), list(53, "EXT SIGNAL")}},
     {80, 80}},
    {"PLAY", Side::Dark, 1, {
        {choice(38, "PRIORITY", "High", "Low", "Last"), none(), none()}},
     {90}}};
constexpr Spec panel {&theme, pages, 10, 54, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

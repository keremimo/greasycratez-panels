// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// AcidGenez, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(182, 184, 189), rgb(137, 140, 144), rgb(16, 16, 18), rgb(36, 36, 39), rgb(16, 16, 18), rgb(255, 255, 255)},
    {rgb(182, 184, 189), rgb(137, 140, 144), rgb(16, 16, 18), rgb(36, 36, 39), rgb(16, 16, 18), rgb(255, 255, 255)},
    {rgb(105, 73, 79), rgb(53, 37, 40), rgb(29, 20, 22), rgb(222, 215, 216), rgb(204, 193, 195), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
constexpr Steps steps0 {28, 8};

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(1, "CUTOFF"), knob(2, "RESONANCE"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"ACID", Side::Dark, 3, {
        {knob(3, "ENV MOD"), knob(4, "DECAY"), knob(5, "ACCENT")},
        {knob(6, "ACC DECAY"), knob(7, "ACC SWEEP"), knob(8, "SLIDE TIME")},
        {knob(9, "OVERDRIVE"), knob(10, "FILTER FM"), list(11, "CIRCUIT")}},
     {66, 66, 66}},
    {"ACID 2", Side::Dark, 2, {
        {choice(12, "WAVE", "Saw", "Pulse"), knob(13, "TUNING"), knob(14, "AMP DECAY")},
        {choice(15, "PLAY", "Keys", "Hold", "Host"), none(), none()}},
     {80, 80}},
    {"SEQ", Side::Dark, 3, {
        {knob(18, "PITCH"), toggle(21, "HIT"), toggle(20, "SLIDE")},
        {toggle(19, "REST"), list(16, "PATTERN"), knob(22, "GATE")},
        {knob(23, "SWING"), knob(24, "ROTATE"), list(17, "STEP")}},
     {66, 66, 66}},
    {"BREED", Side::Dark, 1, {
        {knob(25, "MUTATE"), knob(26, "PARENT B"), list(27, "SAVE TO")}},
     {90}},
    {"BREED 2", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps0},
    {"BREED 3", Side::Dark, 2, {
        {toggle(39, "CHILD"), toggle(36, "REBREED"), toggle(37, "KEEP")},
        {toggle(38, "KILL"), none(), none()}},
     {60, 60}},
    {"ERODE", Side::Dark, 1, {
        {knob(40, "CORRODE"), none(), none()}},
     {90}},
    {"3HEAD", Side::Dark, 3, {
        {list(41, "A LENGTH"), list(42, "A SPEED"), choice(43, "A WAY", "Fwd", "Back", "Bounce")},
        {knob(44, "A LEVEL"), list(45, "B LENGTH"), list(46, "B SPEED")},
        {choice(47, "B WAY", "Fwd", "Back", "Bounce"), knob(48, "B LEVEL"), list(49, "C LENGTH")}},
     {66, 66, 66}},
    {"3HEAD 2", Side::Dark, 3, {
        {list(50, "C SPEED"), choice(51, "C WAY", "Fwd", "Back", "Bounce"), knob(52, "C LEVEL")},
        {list(53, "RELOCK"), knob(54, "WIDTH"), knob(55, "DUCK")},
        {toggle(56, "3HEAD"), none(), none()}},
     {66, 66, 46}},
    {"BENT", Side::Board, 3, {
        {knob(57, "WARP"), knob(58, "BIAS"), knob(59, "BRIDGE")},
        {knob(60, "BLEED"), knob(61, "SAG"), knob(62, "SPLIT")},
        {choice(63, "RAILS", "Stock", "Half", "Fold"), toggle(64, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 11, 65, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Mimicz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(62, 61, 61), rgb(37, 36, 36), rgb(255, 255, 255), rgb(194, 193, 193), rgb(222, 194, 83), rgb(16, 16, 18)},
    {rgb(55, 56, 58), rgb(31, 32, 34), rgb(255, 255, 255), rgb(191, 192, 192), rgb(222, 194, 83), rgb(16, 16, 18)},
    {rgb(58, 26, 31), rgb(30, 13, 16), rgb(16, 7, 9), rgb(212, 205, 206), rgb(188, 177, 179), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(222, 194, 83)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {list(17, "PHRASE"), toggle(18, "RECORD"), choice(13, "MODE", "Loop", "Step", "Self")},
        {choice(14, "RESOLUTION", "Low", "Mid", "High"), knob(1, "AMOUNT"), foot(16, "ENGAGE", true)}},
     {61, 61}, -1, picture, 78},
    {"PEDAL 2", Side::Dark, 3, {
        {knob(2, "TIMBRE"), knob(3, "ATTACK"), knob(4, "SENSE")},
        {knob(5, "SLICES"), knob(6, "RESONANCE"), knob(7, "REPEATS")},
        {knob(8, "DISTANCE"), knob(9, "TONE"), knob(10, "DAMAGE")}},
     {66, 66, 66}},
    {"PEDAL 3", Side::Dark, 2, {
        {knob(11, "PITCH"), knob(12, "STRETCH"), knob(0, "LEVEL")},
        {knob(15, "MIX"), toggle(20, "CLEAR TAKE"), toggle(19, "AUDITION")}},
     {80, 80}},
    {"BENT", Side::Board, 3, {
        {knob(21, "SHUFFLE"), knob(22, "TORN"), knob(23, "SWAP")},
        {knob(24, "STUCK"), knob(25, "DRAG"), knob(26, "FREEZE")},
        {knob(27, "GRIT"), toggle(28, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 4, 29, 16, {{-1, -1}, {16, -1}}, nullptr, {"", ""}, 1};
} // namespace
KIT_PANEL(panel)

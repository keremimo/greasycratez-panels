// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Minnowz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(30, 42, 52), rgb(10, 20, 29), rgb(255, 255, 255), rgb(184, 188, 190), rgb(115, 159, 176), rgb(16, 16, 18)},
    {rgb(140, 172, 186), rgb(112, 139, 150), rgb(16, 16, 18), rgb(24, 26, 28), rgb(56, 74, 82), rgb(255, 255, 255)},
    {rgb(81, 62, 73), rgb(41, 32, 37), rgb(23, 18, 20), rgb(217, 213, 215), rgb(196, 189, 193), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"MAIN", Side::Face, 2, {
        {knob(2, "VOICES"), knob(3, "LENGTH"), knob(4, "STAGGER")},
        {knob(5, "DECAY"), list(1, "MODE"), foot(20, "ON", true)}},
     {61, 61}, -1, picture, 78},
    {"MAIN 2", Side::Dark, 2, {
        {list(7, "DIRECTION"), toggle(19, "SYNC"), toggle(18, "FREEZE")},
        {knob(6, "OCTAVES"), knob(8, "GLIDE"), knob(9, "REFRESH")}},
     {80, 80}},
    {"MAIN 3", Side::Dark, 2, {
        {knob(11, "REVERB"), knob(26, "WIDTH"), knob(10, "CLARITY")},
        {knob(12, "MIX"), knob(0, "LEVEL"), none()}},
     {80, 80}},
    {"LISTEN", Side::Dark, 2, {
        {toggle(17, "INVERT"), knob(14, "SENSE"), knob(15, "DEPTH")},
        {list(16, "TARGET"), knob(13, "LOOSE"), none()}},
     {80, 80}},
    {"TONE", Side::Dark, 2, {
        {knob(21, "FILTER"), knob(22, "RATE"), knob(23, "PITCH")},
        {knob(24, "WOBBLE"), knob(25, "TREMOLO"), none()}},
     {80, 80}},
    {"BENT", Side::Board, 3, {
        {knob(27, "DEAF"), knob(28, "SHUFFLE"), knob(29, "DRAG")},
        {knob(30, "STUCK"), knob(31, "DUCK FLIP"), knob(32, "HOLES")},
        {knob(33, "SELF"), toggle(34, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 6, 35, 20, {{-1, -1}, {20, -1}}, nullptr, {"", ""}, 1};
} // namespace
KIT_PANEL(panel)

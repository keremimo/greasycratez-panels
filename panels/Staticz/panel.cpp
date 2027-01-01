// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Staticz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(62, 61, 61), rgb(37, 36, 36), rgb(255, 255, 255), rgb(194, 193, 193), rgb(159, 129, 106), rgb(16, 16, 18)},
    {rgb(58, 57, 59), rgb(34, 33, 34), rgb(255, 255, 255), rgb(192, 192, 192), rgb(143, 108, 82), rgb(255, 255, 255)},
    {rgb(60, 26, 32), rgb(30, 13, 16), rgb(16, 7, 9), rgb(212, 205, 206), rgb(189, 177, 179), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"NOISE", Side::Face, 2, {
        {toggle(23, "VERB ON"), toggle(16, "DRIVE ON"), list(4, "TEXTURE")},
        {knob(19, "AMOUNT"), knob(25, "VERB LEVEL"), knob(1, "MIX")}},
     {61, 61}, -1, picture, 78},
    {"NOISE 2", Side::Dark, 3, {
        {knob(0, "OUTPUT"), knob(2, "LOW KEEP"), knob(3, "WIDTH")},
        {knob(5, "STRENGTH"), knob(7, "CHAOS"), knob(6, "SPECTRUM")},
        {knob(9, "HAND"), toggle(8, "FREE RUN"), none()}},
     {66, 66, 66}},
    {"DRIVE", Side::Dark, 2, {
        {list(18, "METHOD"), knob(20, "SUSTAIN"), knob(21, "TIMBRE")},
        {choice(17, "FAMILY", "Wave", "Freq", "Osc"), toggle(22, "FEEDBACK"), none()}},
     {80, 80}},
    {"VERB", Side::Dark, 2, {
        {knob(27, "SHAPE"), knob(26, "SIZE"), knob(28, "DENSITY")},
        {list(24, "TYPE"), toggle(29, "FREEZE"), none()}},
     {80, 80}},
    {"HAND", Side::Dark, 2, {
        {knob(10, "TEXTURE"), knob(11, "CHAOS"), knob(12, "AMOUNT")},
        {knob(13, "TIMBRE"), knob(14, "LEVEL"), knob(15, "SIZE")}},
     {80, 80}},
    {"BENT", Side::Board, 3, {
        {knob(30, "DIODE"), knob(31, "STUCK"), knob(32, "LEAK")},
        {knob(33, "SWAP"), knob(34, "FLIP"), knob(35, "SAG")},
        {knob(36, "JITTER"), toggle(37, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 6, 38, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, 1};
} // namespace
KIT_PANEL(panel)

// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Flintz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(244, 182, 82), rgb(190, 137, 54), rgb(16, 16, 18), rgb(44, 36, 25), rgb(100, 74, 33), rgb(255, 255, 255)},
    {rgb(73, 69, 64), rgb(46, 43, 39), rgb(255, 255, 255), rgb(196, 195, 194), rgb(163, 128, 72), rgb(16, 16, 18)},
    {rgb(65, 31, 33), rgb(33, 16, 17), rgb(18, 9, 9), rgb(213, 206, 206), rgb(190, 179, 180), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(148, 107, 42)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(7, "GAIN"), list(21, "KNOB VIEW"), choice(16, "RANGE", "x1", "x2", "x4")},
        {toggle(20, "LAYER"), toggle(18, "PRESET"), foot(15, "ENGAGE", true)}},
     {61, 61}, -1, picture, 78},
    {"PEDAL 2", Side::Dark, 3, {
        {knob(9, "DRIVE/FOLD"), knob(10, "LOW CUT"), knob(8, "LEVEL")},
        {knob(1, "MODE"), knob(3, "CUTOFF"), knob(5, "RESONANCE")},
        {knob(2, "BLEND"), knob(11, "RATE"), knob(12, "SHAPE")}},
     {66, 66, 66}},
    {"PEDAL 3", Side::Dark, 3, {
        {knob(13, "ATTACK"), knob(14, "SENS"), knob(0, "OUTPUT")},
        {list(19, "SLOT"), knob(31, "LFO MODE"), knob(43, "ENV MODE")},
        {knob(36, "LFO BLEND"), knob(48, "ENV BLEND"), knob(30, "LFO CUTOFF")}},
     {66, 66, 66}},
    {"PEDAL 4", Side::Dark, 2, {
        {knob(42, "ENV CUTOFF"), knob(4, "SPIN"), knob(41, "LFO SPIN")},
        {knob(53, "ENV SPIN"), knob(32, "LFO RESO"), knob(44, "ENV RESO")}},
     {80, 80}},
    {"PEDAL 5", Side::Dark, 3, {
        {knob(6, "GATE"), knob(38, "LFO GATE"), knob(50, "ENV GATE")},
        {knob(33, "LFO GAIN"), knob(45, "ENV GAIN"), knob(34, "LFO LEVEL")},
        {knob(46, "ENV LEVEL"), knob(51, "ENV RATE"), knob(52, "ENV SHAPE")}},
     {66, 66, 66}},
    {"PEDAL 6", Side::Dark, 2, {
        {knob(39, "LFO ATTACK"), knob(40, "LFO SENS"), knob(35, "LFO DRIVE")},
        {knob(47, "ENV DRIVE"), knob(37, "LFO LOWCUT"), knob(49, "ENV LOWCUT")}},
     {80, 80}},
    {"LFO MAP", Side::Dark, 1, {
        {toggle(17, "LFO SYNC"), none(), none()}},
     {90}},
    {"ENV MAP", Side::Dark, 1, {
        {choice(22, "ENV STYLE", "Classic", "Comp", "AR"), knob(28, "LOW KEEP"), none()}},
     {90}},
    {"MORE", Side::Dark, 2, {
        {choice(23, "GATE STYLE", "Smooth", "Choppy"), toggle(24, "GATE DRY"), toggle(29, "AUTO LEVEL")},
        {toggle(25, "RESET"), toggle(26, "CLEAR LFO"), toggle(27, "CLEAR ENV")}},
     {80, 60}},
    {"DRONE", Side::Dark, 2, {
        {knob(58, "NOTE"), knob(64, "DRONE LEVEL"), list(59, "WAVE")},
        {knob(60, "WIDTH"), list(61, "BITS"), list(62, "MOD TO")}},
     {80, 80}},
    {"DRONE 2", Side::Dark, 2, {
        {knob(63, "DEPTH"), toggle(54, "DRONE"), toggle(55, "HOLD")},
        {toggle(56, "HARD SYNC"), toggle(57, "RING"), none()}},
     {80, 60}},
    {"BENT", Side::Board, 3, {
        {knob(65, "FOLD DEAD"), knob(66, "SAG"), knob(67, "CAPS")},
        {knob(68, "LFO LEAK"), knob(69, "ENV FLIP"), knob(70, "LATCH")},
        {knob(71, "CROSS"), toggle(72, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 12, 73, 15, {{-1, -1}, {15, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

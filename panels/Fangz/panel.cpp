// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Fangz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(221, 216, 193), rgb(170, 166, 147), rgb(16, 16, 18), rgb(56, 54, 51), rgb(117, 86, 63), rgb(255, 255, 255)},
    {rgb(188, 185, 165), rgb(143, 140, 123), rgb(16, 16, 18), rgb(37, 36, 36), rgb(91, 68, 52), rgb(255, 255, 255)},
    {rgb(107, 73, 70), rgb(54, 37, 35), rgb(30, 20, 19), rgb(222, 215, 214), rgb(205, 193, 192), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"FANGZ", Side::Face, 2, {
        {knob(25, "CROSSOVER 1"), knob(26, "CROSSOVER 2"), knob(27, "CROSSOVER 3")},
        {knob(1, "B1 LEVEL"), knob(2, "B1 CHARACTER"), knob(4, "B1 AMOUNT")}},
     {61, 61}, -1, picture, 78},
    {"FANGZ 2", Side::Dark, 3, {
        {list(5, "B1 TYPE"), knob(3, "B1 INTENSITY"), knob(6, "B2 LEVEL")},
        {knob(7, "B2 CHARACTER"), knob(9, "B2 AMOUNT"), list(10, "B2 TYPE")},
        {knob(8, "B2 INTENSITY"), knob(11, "B3 LEVEL"), knob(12, "B3 CHARACTER")}},
     {66, 66, 66}},
    {"FANGZ 3", Side::Dark, 3, {
        {knob(14, "B3 AMOUNT"), list(15, "B3 TYPE"), knob(13, "B3 INTENSITY")},
        {knob(16, "B4 LEVEL"), knob(17, "B4 CHARACTER"), knob(19, "B4 AMOUNT")},
        {list(20, "B4 TYPE"), knob(18, "B4 INTENSITY"), knob(0, "MASTER")}},
     {66, 66, 66}},
    {"FANGZ 4", Side::Dark, 3, {
        {knob(30, "TONE FREQ"), knob(31, "TONE SHAPE"), knob(33, "FB FREQ")},
        {knob(34, "FB AMOUNT"), knob(36, "PHASE"), knob(39, "MORPH TIME")},
        {knob(38, "MIX"), list(50, "MEMORY"), toggle(51, "STORE")}},
     {66, 66, 66}},
    {"FANGZ 5", Side::Dark, 3, {
        {toggle(37, "HIGH QUALITY"), toggle(35, "SUPER STEREO"), toggle(29, "TONE")},
        {toggle(32, "FEEDBACK"), toggle(21, "B1 SOLO"), toggle(22, "B2 SOLO")},
        {toggle(23, "B3 SOLO"), toggle(24, "B4 SOLO"), none()}},
     {46, 46, 46}},
    {"GLOBAL", Side::Dark, 1, {
        {knob(40, "RAGE"), knob(41, "PUNCH"), list(28, "BANDS")}},
     {90}},
    {"BENT", Side::Board, 3, {
        {knob(42, "DRIFT"), knob(43, "CROSS TALK"), knob(44, "SAG")},
        {knob(45, "BIT ROT"), knob(46, "LOOSE LEAD"), knob(47, "HISS")},
        {choice(48, "DIODES", "Si", "Ge", "LED"), toggle(49, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 7, 52, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

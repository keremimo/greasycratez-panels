// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Snipz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(67, 66, 70), rgb(41, 41, 44), rgb(255, 255, 255), rgb(195, 195, 196), rgb(154, 117, 90), rgb(16, 16, 18)},
    {rgb(62, 62, 66), rgb(37, 37, 41), rgb(255, 255, 255), rgb(194, 194, 195), rgb(154, 117, 90), rgb(16, 16, 18)},
    {rgb(62, 28, 34), rgb(31, 14, 17), rgb(17, 8, 9), rgb(213, 205, 206), rgb(189, 178, 180), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(24, "T1 START"), knob(25, "T1 END"), knob(34, "T2 START")},
        {knob(35, "T2 END"), knob(44, "T3 START"), foot(9, "ENGAGE", true)}},
     {61, 61}, -1, picture, 78},
    {"PEDAL 2", Side::Dark, 3, {
        {knob(45, "T3 END"), toggle(8, "CAPTURE"), knob(1, "START")},
        {knob(2, "END"), knob(3, "MOD"), knob(4, "LOOP LEVEL")},
        {knob(5, "AGE"), knob(6, "MIX"), list(7, "LAP")}},
     {66, 66, 66}},
    {"PEDAL 3", Side::Dark, 3, {
        {knob(10, "SPEED"), knob(11, "BAND"), knob(12, "RES")},
        {knob(14, "GRAIN"), knob(13, "PAN"), knob(16, "DENSITY")},
        {choice(15, "MODE", "Replica", "Multiply"), toggle(22, "ERASE TRACK"), none()}},
     {66, 66, 66}},
    {"TRACKS", Side::Dark, 3, {
        {knob(26, "T1 MOD"), knob(28, "T1 SPEED"), knob(36, "T2 MOD")},
        {knob(38, "T2 SPEED"), knob(46, "T3 MOD"), knob(48, "T3 SPEED")},
        {knob(27, "T1 LEVEL"), knob(37, "T2 LEVEL"), knob(47, "T3 LEVEL")}},
     {66, 66, 66}},
    {"SHAPE", Side::Dark, 3, {
        {knob(29, "T1 BAND"), knob(30, "T1 RES"), knob(32, "T1 GRAIN")},
        {knob(31, "T1 PAN"), knob(39, "T2 BAND"), knob(40, "T2 RES")},
        {knob(42, "T2 GRAIN"), knob(41, "T2 PAN"), knob(49, "T3 BAND")}},
     {66, 66, 66}},
    {"SHAPE 2", Side::Dark, 2, {
        {knob(50, "T3 RES"), knob(52, "T3 GRAIN"), knob(51, "T3 PAN")},
        {knob(19, "FADE"), knob(20, "LOW CUT"), knob(21, "DUCK")}},
     {80, 80}},
    {"MORE", Side::Dark, 3, {
        {knob(0, "OUTPUT"), choice(33, "T1 MODE", "Replica", "Multiply"), choice(43, "T2 MODE", "Replica", "Multiply")},
        {choice(53, "T3 MODE", "Replica", "Multiply"), toggle(18, "SYNC"), toggle(17, "AUTO")},
        {toggle(23, "ERASE ALL"), none(), none()}},
     {66, 66, 46}},
    {"BENT", Side::Board, 3, {
        {knob(54, "SLIP"), knob(55, "PEEL"), knob(56, "BLEED")},
        {knob(57, "DRAG"), knob(58, "WEAK ERASE"), knob(59, "JAM")},
        {knob(60, "FLIP"), toggle(61, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 8, 62, 9, {{-1, -1}, {9, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Oxidez, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(67, 110, 105), rgb(44, 80, 75), rgb(255, 255, 255), rgb(227, 233, 232), rgb(182, 166, 157), rgb(16, 16, 18)},
    {rgb(52, 67, 68), rgb(29, 41, 42), rgb(255, 255, 255), rgb(190, 195, 195), rgb(156, 134, 122), rgb(16, 16, 18)},
    {rgb(58, 30, 34), rgb(29, 15, 17), rgb(16, 8, 9), rgb(212, 206, 206), rgb(188, 178, 180), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(9, "DROPOUTS"), knob(10, "CRINKLE"), list(17, "PAGE")},
        {toggle(18, "TOUCH"), knob(1, "LOW-PASS"), foot(19, "ENGAGE", true)}},
     {61, 61}, -1, picture, 78},
    {"PEDAL 2", Side::Dark, 3, {
        {knob(5, "WOW"), knob(13, "REVERB"), knob(3, "HIGH-PASS")},
        {knob(7, "WOW RATE"), knob(11, "DROP RATE"), knob(15, "DECAY")},
        {knob(2, "MIX"), knob(6, "FLUTTER"), knob(14, "T1")}},
     {66, 66, 66}},
    {"PEDAL 3", Side::Dark, 3, {
        {knob(4, "COMP"), knob(8, "FLUT RATE"), knob(12, "NOISE")},
        {knob(16, "T2"), list(20, "MODE"), knob(0, "LEVEL")},
        {knob(24, "NOISE LVL"), none(), none()}},
     {66, 66, 66}},
    {"MORE", Side::Dark, 3, {
        {knob(21, "RESO"), knob(22, "TRIM"), knob(25, "DRIFT")},
        {knob(26, "DUCK"), knob(27, "LOW KEEP"), choice(23, "DYNAMICS", "Comp", "Tape")},
        {choice(28, "FIDELITY", "Lo-Fi", "Hi-Fi"), none(), none()}},
     {66, 66, 66}},
    {"LOOPER", Side::Dark, 3, {
        {knob(31, "VOL 1"), knob(32, "SPEED 1"), list(34, "SCALE 1")},
        {knob(37, "VOL 2"), knob(38, "SPEED 2"), list(40, "SCALE 2")},
        {knob(43, "VOL 3"), knob(44, "SPEED 3"), list(46, "SCALE 3")}},
     {66, 66, 66}},
    {"LOOPER 2", Side::Dark, 3, {
        {knob(49, "VOL 4"), knob(50, "SPEED 4"), list(52, "SCALE 4")},
        {toggle(30, "REC 1"), toggle(33, "REV 1"), toggle(35, "ERASE 1")},
        {toggle(36, "REC 2"), toggle(39, "REV 2"), toggle(41, "ERASE 2")}},
     {66, 46, 46}},
    {"LOOPER 3", Side::Dark, 3, {
        {toggle(42, "REC 3"), toggle(45, "REV 3"), toggle(47, "ERASE 3")},
        {toggle(48, "REC 4"), toggle(51, "REV 4"), toggle(53, "ERASE 4")},
        {toggle(29, "LOOP SYNC"), none(), none()}},
     {46, 46, 46}},
    {"BENT", Side::Board, 3, {
        {knob(54, "FLAT"), knob(55, "SPLICE"), knob(56, "HEAD")},
        {knob(57, "BELT"), knob(58, "BIAS"), knob(59, "PRINT")},
        {knob(60, "GHOST"), toggle(61, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 8, 62, 19, {{-1, -1}, {19, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

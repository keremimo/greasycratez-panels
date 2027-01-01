// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Coconutz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(195, 170, 139), rgb(158, 138, 111), rgb(16, 16, 18), rgb(38, 35, 33), rgb(45, 73, 122), rgb(255, 255, 255)},
    {rgb(40, 36, 34), rgb(19, 15, 13), rgb(255, 255, 255), rgb(188, 186, 186), rgb(79, 106, 155), rgb(255, 255, 255)},
    {rgb(53, 19, 22), rgb(27, 10, 11), rgb(15, 6, 6), rgb(211, 203, 204), rgb(186, 175, 176), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"LOOPERS", Side::Face, 2, {
        {choice(27, "RANGE 1", "Slow", "Low", "Fast"), choice(28, "RANGE 2", "Slow", "Low", "Fast"), choice(29, "RANGE 3", "Slow", "Low", "Fast")},
        {choice(30, "RANGE 4", "Slow", "Low", "Fast"), choice(31, "RANGE 5", "Slow", "Low", "Fast"), knob(1, "SPEED A")}},
     {61, 61}, -1, picture, 78},
    {"LOOPERS 2", Side::Dark, 3, {
        {knob(2, "PITCH AMT A"), knob(3, "INPUT A"), knob(4, "LOOP A")},
        {knob(9, "MIX"), knob(10, "CHAOS"), knob(11, "BRAIN SPEED")},
        {knob(0, "LEVEL"), knob(5, "SPEED B"), knob(6, "PITCH AMT B")}},
     {66, 66, 66}},
    {"LOOPERS 3", Side::Dark, 3, {
        {knob(7, "INPUT B"), knob(8, "LOOP B"), toggle(15, "LOOP BTN A")},
        {toggle(16, "FLIP A"), toggle(21, "LOOP BTN B"), toggle(22, "FLIP B")},
        {toggle(17, "SKIP A"), toggle(40, "CLEAR"), toggle(23, "SKIP B")}},
     {66, 46, 46}},
    {"PATCH A", Side::Dark, 3, {
        {list(42, "PITCH A FROM"), list(43, "FLIP A FROM"), knob(44, "FLIP A AMT")},
        {list(45, "SKIP A FROM"), knob(46, "SKIP A AMT"), list(47, "LOOP A FROM")},
        {knob(48, "LOOP A AMT"), list(49, "INPUT A FROM"), knob(50, "INPUT A AMT")}},
     {66, 66, 66}},
    {"PATCH A 2", Side::Dark, 2, {
        {list(51, "LOOP LVL A FROM"), knob(52, "LOOP LVL A AMT"), list(53, "AUDIO IN A FROM")},
        {knob(54, "AUDIO IN A AMT"), list(68, "FM FROM"), knob(69, "FM AMT")}},
     {80, 80}},
    {"PATCH B", Side::Dark, 3, {
        {list(55, "PITCH B FROM"), list(56, "FLIP B FROM"), knob(57, "FLIP B AMT")},
        {list(58, "SKIP B FROM"), knob(59, "SKIP B AMT"), list(60, "LOOP B FROM")},
        {knob(61, "LOOP B AMT"), list(62, "INPUT B FROM"), knob(63, "INPUT B AMT")}},
     {66, 66, 66}},
    {"PATCH B 2", Side::Dark, 2, {
        {list(64, "LOOP LVL B FROM"), knob(65, "LOOP LVL B AMT"), list(66, "AUDIO IN B FROM")},
        {knob(67, "AUDIO IN B AMT"), list(70, "GLITCH FROM"), knob(71, "GLITCH AMT")}},
     {80, 80}},
    {"BRAIN", Side::Dark, 1, {
        {toggle(32, "BRAIN SYNC"), toggle(41, "RESEED"), none()}},
     {90}},
    {"MORE", Side::Dark, 3, {
        {list(20, "SIZE A"), list(26, "SIZE B"), choice(34, "SKIP TO", "Start", "Random")},
        {choice(18, "IN SW A", "NR", "Off", "Gate"), choice(19, "LOOP SW A", "NR", "Off", "Gate"), choice(24, "IN SW B", "NR", "Off", "Gate")},
        {choice(25, "LOOP SW B", "NR", "Off", "Gate"), knob(37, "WIDTH"), knob(38, "TONE")}},
     {66, 66, 66}},
    {"MORE 2", Side::Dark, 3, {
        {knob(39, "DUCK"), choice(36, "INPUTS", "Stereo", "Mono Sum"), knob(12, "SPEED")},
        {knob(13, "LOOP"), toggle(33, "LOOP SYNC"), toggle(35, "SOFT")},
        {toggle(14, "HOLD"), none(), none()}},
     {66, 66, 46}},
    {"BENT", Side::Board, 3, {
        {knob(72, "ADDRESS"), knob(73, "STARVE"), knob(74, "PETAL")},
        {knob(75, "BIT LOSS"), knob(76, "BATTERY"), knob(77, "LEAK")},
        {choice(78, "BANKS", "Own", "Swap", "Mix"), toggle(79, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 11, 80, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

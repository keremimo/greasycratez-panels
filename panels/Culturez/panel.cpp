// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Culturez, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(49, 52, 52), rgb(26, 29, 29), rgb(255, 255, 255), rgb(190, 190, 190), rgb(124, 244, 165), rgb(16, 16, 18)},
    {rgb(49, 52, 52), rgb(26, 29, 29), rgb(255, 255, 255), rgb(190, 190, 190), rgb(124, 244, 165), rgb(16, 16, 18)},
    {rgb(56, 25, 29), rgb(28, 13, 15), rgb(15, 7, 8), rgb(211, 204, 205), rgb(187, 177, 178), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(124, 244, 165)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 47, 48, 49, 50, at); }
void env1(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 51, 52, 53, 54, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(36, "F1 CUTOFF"), knob(83, "REVERB"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"CULTURE", Side::Dark, 3, {
        {toggle(96, "MUTATE"), knob(97, "MUTATION"), list(1, "HAMMER SHAPE")},
        {knob(2, "HAMMER POS"), knob(3, "HAMMER WIDTH"), knob(4, "HAMMER FORCE")},
        {knob(5, "SPEED"), knob(6, "TENSION"), knob(7, "DECAY")}},
     {66, 66, 66}},
    {"CULTURE 2", Side::Dark, 2, {
        {knob(8, "HOLD"), list(9, "SCAN PATH"), knob(10, "PATH MIX")},
        {knob(11, "PICKUP"), knob(12, "TILT"), none()}},
     {80, 80}},
    {"MODEL", Side::Dark, 3, {
        {list(13, "CELLS"), list(14, "LINKS"), list(15, "MASS SHAPE")},
        {knob(16, "MASS AMOUNT"), knob(17, "CENTER"), knob(18, "SOFTEN")},
        {knob(19, "WILD"), knob(20, "SPEED KEY"), knob(21, "STIR")}},
     {66, 66, 66}},
    {"MODEL 2", Side::Dark, 2, {
        {knob(22, "STIR RATE"), knob(23, "STIR TRAVEL"), choice(24, "HAMMER MODE", "Strike", "Add", "Push")},
        {knob(25, "SPIN"), knob(26, "VEL FORCE"), none()}},
     {80, 80}},
    {"SCAN", Side::Dark, 3, {
        {knob(27, "SCANNERS"), list(28, "SCANNER MODE"), knob(29, "DETUNE")},
        {knob(30, "SPREAD"), knob(31, "FM AMOUNT"), list(32, "FM RATIO")},
        {knob(33, "FM ENV"), choice(34, "SCAN MODE", "Clean", "Raw"), none()}},
     {66, 66, 66}},
    {"FILTER", Side::Dark, 2, {
        {list(35, "F1 TYPE"), knob(37, "F1 RESO"), knob(38, "F1 ENV")},
        {list(39, "F2 TYPE"), knob(40, "F2 CUTOFF"), knob(41, "F2 RESO")}},
     {80, 80}},
    {"FILTER 2", Side::Dark, 2, {
        {knob(42, "F2 ENV"), choice(43, "FILTER ROUTE", "Serial", "Parallel"), knob(44, "FILTER KEY")},
        {knob(45, "FILTER DRIVE"), knob(46, "FILTER VEL"), none()}},
     {80, 80}},
    {"ENV", Side::Dark, 2, {
        {knob(47, "ATTACK"), knob(48, "DECAY"), knob(49, "SUSTAIN")},
        {knob(50, "RELEASE"), none(), none()}},
     {66, 66}, -1, env0, 64},
    {"ENV 2", Side::Dark, 2, {
        {knob(51, "ATTACK"), knob(52, "DECAY"), knob(53, "SUSTAIN")},
        {knob(54, "RELEASE"), none(), none()}},
     {66, 66}, -1, env1, 64},
    {"ENV 3", Side::Dark, 3, {
        {knob(55, "1 RATE"), list(56, "1 SHAPE"), list(57, "1 SYNC")},
        {knob(58, "1 FADE"), knob(59, "2 RATE"), list(60, "2 SHAPE")},
        {list(61, "2 SYNC"), knob(62, "2 FADE"), none()}},
     {66, 66, 66}},
    {"MATRIX", Side::Dark, 2, {
        {list(63, "1 SOURCE"), list(64, "1 TARGET"), knob(65, "1 AMOUNT")},
        {list(66, "2 SOURCE"), list(67, "2 TARGET"), knob(68, "2 AMOUNT")}},
     {80, 80}},
    {"MATRIX 2", Side::Dark, 2, {
        {list(69, "3 SOURCE"), list(70, "3 TARGET"), knob(71, "3 AMOUNT")},
        {list(72, "4 SOURCE"), list(73, "4 TARGET"), knob(74, "4 AMOUNT")}},
     {80, 80}},
    {"FX", Side::Dark, 3, {
        {knob(75, "CHORUS"), knob(76, "CHORUS RATE"), knob(77, "CHORUS DEPTH")},
        {knob(78, "WIDTH"), knob(79, "DELAY"), list(80, "DELAY TIME")},
        {knob(81, "DELAY REPEAT"), knob(82, "DELAY TONE"), knob(84, "REVERB SIZE")}},
     {66, 66, 66}},
    {"FX 2", Side::Dark, 2, {
        {knob(85, "REVERB DAMP"), knob(86, "REVERB MOD"), knob(87, "DRIVE")},
        {knob(88, "LOW"), knob(89, "HIGH"), none()}},
     {80, 80}},
    {"PLAY", Side::Dark, 2, {
        {list(90, "VOICES"), knob(91, "GLIDE"), list(92, "BEND")},
        {knob(93, "FINE TUNE"), knob(94, "VEL LEVEL"), knob(95, "DRIFT")}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 16, 98, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

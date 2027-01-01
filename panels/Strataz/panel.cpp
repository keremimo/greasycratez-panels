// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Strataz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(49, 47, 47), rgb(26, 24, 24), rgb(255, 255, 255), rgb(190, 189, 189), rgb(183, 131, 72), rgb(16, 16, 18)},
    {rgb(49, 47, 47), rgb(26, 24, 24), rgb(255, 255, 255), rgb(190, 189, 189), rgb(183, 131, 72), rgb(16, 16, 18)},
    {rgb(56, 22, 27), rgb(28, 11, 14), rgb(15, 6, 8), rgb(211, 204, 205), rgb(187, 176, 177), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(183, 131, 72)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
constexpr Files files {155, 147, 7, 154, 143, 144, 145, 146, 3};
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 93, 94, 95, 96, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(78, "CUTOFF"), knob(125, "REVERB"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"FILES", Side::Files, 1, {
        {knob(162, "BANK"), none(), choice(3, "LOAD TO", "Sample", "Motion")}},
     {62}, -1, nullptr, 138, nullptr, false, -1, 0, &files},
    {"STRATA", Side::Dark, 3, {
        {toggle(141, "SAMPLE PREV"), toggle(142, "SAMPLE NEXT"), toggle(137, "QUAKE")},
        {toggle(138, "SETTLE"), knob(139, "QUAKE AMOUNT"), knob(65, "SPEED")},
        {knob(57, "SIZE"), knob(58, "DENSITY"), knob(55, "SMOOTH")}},
     {46, 66, 66}},
    {"STRATA 2", Side::Dark, 2, {
        {knob(53, "GLASS/DUST"), knob(54, "SYNTH/SOFT"), knob(73, "CRYSTAL")},
        {knob(89, "AMP ATTACK"), knob(92, "AMP RELEASE"), none()}},
     {80, 80}},
    {"SAMPLE", Side::Dark, 3, {
        {toggle(140, "LOCK SAMPLE"), knob(1, "SAMPLE"), knob(2, "MOTION")},
        {knob(4, "BROWSE"), knob(5, "CUT IN"), knob(6, "CUT LENGTH")},
        {list(7, "SPLIT"), knob(8, "ROOT"), none()}},
     {66, 66, 66}},
    {"TIMBRE", Side::Dark, 3, {
        {knob(41, "L1 GLASS/DUST"), knob(42, "L1 SYNTH/SOFT"), knob(43, "L2 GLASS/DUST")},
        {knob(44, "L2 SYNTH/SOFT"), knob(45, "L3 GLASS/DUST"), knob(46, "L3 SYNTH/SOFT")},
        {knob(47, "L4 GLASS/DUST"), knob(48, "L4 SYNTH/SOFT"), knob(49, "L5 GLASS/DUST")}},
     {66, 66, 66}},
    {"TIMBRE 2", Side::Dark, 2, {
        {knob(50, "L5 SYNTH/SOFT"), knob(51, "L6 GLASS/DUST"), knob(52, "L6 SYNTH/SOFT")},
        {knob(56, "TILT"), none(), none()}},
     {80, 80}},
    {"LOWER", Side::Dark, 3, {
        {knob(9, "L1 LEVEL"), knob(10, "L1 PAN"), knob(11, "L1 TUNE")},
        {knob(12, "L1 TIME"), knob(13, "L2 LEVEL"), knob(14, "L2 PAN")},
        {knob(15, "L2 TUNE"), knob(16, "L2 TIME"), knob(17, "L3 LEVEL")}},
     {66, 66, 66}},
    {"LOWER 2", Side::Dark, 3, {
        {knob(18, "L3 PAN"), knob(19, "L3 TUNE"), knob(20, "L3 TIME")},
        {knob(21, "TIDE"), knob(22, "TIDE RATE"), list(23, "TIDE SYNC")},
        {list(24, "TIDE SHAPE"), none(), none()}},
     {66, 66, 66}},
    {"UPPER", Side::Dark, 3, {
        {knob(25, "L4 LEVEL"), knob(26, "L4 PAN"), knob(27, "L4 TUNE")},
        {knob(28, "L4 TIME"), knob(29, "L5 LEVEL"), knob(30, "L5 PAN")},
        {knob(31, "L5 TUNE"), knob(32, "L5 TIME"), knob(33, "L6 LEVEL")}},
     {66, 66, 66}},
    {"UPPER 2", Side::Dark, 3, {
        {knob(34, "L6 PAN"), knob(35, "L6 TUNE"), knob(36, "L6 TIME")},
        {list(37, "FAULT"), list(38, "SOLO"), knob(39, "RELIEF")},
        {knob(40, "SPREAD"), none(), none()}},
     {66, 66, 66}},
    {"GRAIN", Side::Dark, 3, {
        {knob(59, "SHAPE"), list(60, "GRAIN SYNC"), knob(61, "SCATTER POSITION")},
        {knob(62, "SCATTER TIME"), knob(63, "SCATTER PITCH"), knob(64, "SCATTER PAN")},
        {list(66, "SPEED SYNC"), list(67, "LOOP MODE"), list(68, "START MODE")}},
     {66, 66, 66}},
    {"GRAIN 2", Side::Dark, 2, {
        {knob(69, "START"), knob(70, "LOOP IN"), knob(71, "LOOP OUT")},
        {knob(72, "KEY SPEED"), none(), none()}},
     {80, 80}},
    {"FILTER", Side::Dark, 3, {
        {list(74, "CRYSTAL MODE"), knob(75, "CRYSTAL RING"), knob(76, "CRYSTAL TONE")},
        {list(77, "FILTER TYPE"), knob(79, "RESO"), knob(80, "DIRT")},
        {knob(81, "FILTER ENV"), knob(82, "FILTER KEY"), knob(83, "FILTER VEL")}},
     {66, 66, 66}},
    {"FILTER 2", Side::Dark, 2, {
        {knob(84, "DRIVE"), knob(85, "COMB"), knob(86, "COMB TUNE")},
        {knob(87, "COMB RING"), knob(88, "COMB DAMP"), none()}},
     {80, 80}},
    {"ENV", Side::Dark, 1, {
        {knob(90, "AMP DECAY"), knob(91, "AMP SUSTAIN"), none()}},
     {90}},
    {"ENV 2", Side::Dark, 2, {
        {knob(93, "ATTACK"), knob(94, "DECAY"), knob(95, "SUSTAIN")},
        {knob(96, "RELEASE"), none(), none()}},
     {66, 66}, -1, env0, 64},
    {"ENV 3", Side::Dark, 3, {
        {knob(97, "1 RATE"), list(98, "1 SHAPE"), list(99, "1 SYNC")},
        {knob(100, "1 FADE"), knob(101, "2 RATE"), list(102, "2 SHAPE")},
        {list(103, "2 SYNC"), knob(104, "2 FADE"), none()}},
     {66, 66, 66}},
    {"MOD", Side::Dark, 2, {
        {list(105, "1 SOURCE"), list(106, "1 TARGET"), knob(107, "1 AMOUNT")},
        {list(108, "2 SOURCE"), list(109, "2 TARGET"), knob(110, "2 AMOUNT")}},
     {80, 80}},
    {"MOD 2", Side::Dark, 2, {
        {list(111, "3 SOURCE"), list(112, "3 TARGET"), knob(113, "3 AMOUNT")},
        {list(114, "4 SOURCE"), list(115, "4 TARGET"), knob(116, "4 AMOUNT")}},
     {80, 80}},
    {"FX", Side::Dark, 2, {
        {knob(117, "CHORUS"), knob(118, "CHORUS RATE"), knob(119, "LOW")},
        {knob(120, "HIGH"), knob(121, "ECHO"), list(122, "ECHO TIME")}},
     {80, 80}},
    {"FX 2", Side::Dark, 2, {
        {knob(123, "ECHO REPEATS"), knob(124, "ECHO TONE"), knob(126, "REVERB SIZE")},
        {knob(127, "REVERB DAMP"), knob(128, "SHIMMER"), none()}},
     {80, 80}},
    {"PLAY", Side::Dark, 3, {
        {list(129, "VOICES"), knob(130, "GLIDE"), list(131, "BEND")},
        {knob(132, "FINE TUNE"), knob(133, "VEL LEVEL"), knob(134, "TRANSPOSE")},
        {knob(135, "DRIFT"), knob(136, "WIDTH"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 23, 163, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

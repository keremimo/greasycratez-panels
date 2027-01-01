// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Covenz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(59, 59, 64), rgb(34, 34, 39), rgb(255, 255, 255), rgb(192, 192, 194), rgb(155, 128, 108), rgb(16, 16, 18)},
    {rgb(59, 59, 64), rgb(34, 34, 39), rgb(255, 255, 255), rgb(192, 192, 194), rgb(155, 128, 108), rgb(16, 16, 18)},
    {rgb(60, 27, 33), rgb(30, 14, 17), rgb(16, 8, 9), rgb(212, 205, 206), rgb(189, 177, 180), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(21, "STRENGTH"), knob(22, "EXTERNAL"), knob(0, "LEVEL")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PANEL", Side::Dark, 3, {
        {toggle(24, "DRONE"), toggle(45, "GATE TONIC"), toggle(46, "GATE TIME")},
        {toggle(47, "GATE WARBLE"), toggle(48, "GATE FILTER"), toggle(49, "GATE MOUTH")},
        {toggle(50, "GATE WAKE"), toggle(40, "BRIDGE SUB"), toggle(41, "BRIDGE CORE")}},
     {46, 46, 46}},
    {"PANEL 2", Side::Dark, 3, {
        {toggle(42, "BRIDGE ECHO"), toggle(43, "BRIDGE SMEAR"), toggle(44, "BRIDGE STIR")},
        {knob(8, "WARP"), knob(5, "INTERFERE"), knob(4, "ACTIVATION")},
        {knob(3, "TONES"), knob(6, "WAKE CV"), knob(7, "TONES CV")}},
     {46, 66, 66}},
    {"PANEL 3", Side::Dark, 3, {
        {knob(1, "TONIC"), knob(2, "FINE"), knob(10, "TIME FINE")},
        {knob(11, "FLUTTER"), knob(9, "TIME"), knob(13, "DECAY")},
        {knob(12, "TIME CV"), knob(14, "DECAY CV"), knob(17, "ABSORB")}},
     {66, 66, 66}},
    {"PANEL 4", Side::Dark, 2, {
        {knob(18, "BLEND"), knob(15, "FILTER"), knob(19, "SPEED")},
        {knob(20, "ANGLE"), knob(16, "FILTER CV"), none()}},
     {80, 80}},
    {"TOUCH", Side::Dark, 2, {
        {knob(35, "PRESSURE"), knob(34, "DRIFT"), toggle(36, "LATCH")},
        {toggle(38, "CLEAR"), none(), none()}},
     {80, 60}},
    {"OUTSIDE", Side::Dark, 3, {
        {toggle(51, "OUTSIDE IN"), toggle(52, "TONIC MOD"), toggle(53, "TIME MOD")},
        {toggle(54, "TIME CV"), toggle(55, "TIME FULL"), toggle(56, "DECAY CV")},
        {toggle(57, "ABSORB CV"), toggle(58, "BLEND CV"), toggle(59, "WAKE CV")}},
     {46, 46, 46}},
    {"OUTSIDE 2", Side::Dark, 2, {
        {toggle(60, "TONES CV"), toggle(61, "STIR SPEED"), toggle(62, "STIR GATE")},
        {toggle(63, "FILTER CV"), none(), none()}},
     {60, 60}},
    {"FOLLOW", Side::Dark, 3, {
        {toggle(64, "OUTSIDE IN"), toggle(65, "TONIC MOD"), toggle(66, "TIME MOD")},
        {toggle(67, "TIME CV"), toggle(68, "TIME FULL"), toggle(69, "DECAY CV")},
        {toggle(70, "ABSORB CV"), toggle(71, "BLEND CV"), toggle(72, "WAKE CV")}},
     {46, 46, 46}},
    {"FOLLOW 2", Side::Dark, 2, {
        {toggle(73, "TONES CV"), toggle(74, "STIR SPEED"), toggle(75, "STIR GATE")},
        {toggle(76, "FILTER CV"), none(), none()}},
     {60, 60}},
    {"LOOP", Side::Dark, 3, {
        {toggle(77, "OUTSIDE IN"), toggle(78, "TONIC MOD"), toggle(79, "TIME MOD")},
        {toggle(80, "TIME CV"), toggle(81, "TIME FULL"), toggle(82, "DECAY CV")},
        {toggle(83, "ABSORB CV"), toggle(84, "BLEND CV"), toggle(85, "WAKE CV")}},
     {46, 46, 46}},
    {"LOOP 2", Side::Dark, 2, {
        {toggle(86, "TONES CV"), toggle(87, "STIR SPEED"), toggle(88, "STIR GATE")},
        {toggle(89, "FILTER CV"), none(), none()}},
     {60, 60}},
    {"CORE", Side::Dark, 3, {
        {toggle(90, "OUTSIDE IN"), toggle(91, "TONIC MOD"), toggle(92, "TIME MOD")},
        {toggle(93, "TIME CV"), toggle(94, "TIME FULL"), toggle(95, "DECAY CV")},
        {toggle(96, "ABSORB CV"), toggle(97, "BLEND CV"), toggle(98, "WAKE CV")}},
     {46, 46, 46}},
    {"CORE 2", Side::Dark, 2, {
        {toggle(99, "TONES CV"), toggle(100, "STIR SPEED"), toggle(101, "STIR GATE")},
        {toggle(102, "FILTER CV"), none(), none()}},
     {60, 60}},
    {"SUB", Side::Dark, 3, {
        {toggle(103, "OUTSIDE IN"), toggle(104, "TONIC MOD"), toggle(105, "TIME MOD")},
        {toggle(106, "TIME CV"), toggle(107, "TIME FULL"), toggle(108, "DECAY CV")},
        {toggle(109, "ABSORB CV"), toggle(110, "BLEND CV"), toggle(111, "WAKE CV")}},
     {46, 46, 46}},
    {"SUB 2", Side::Dark, 2, {
        {toggle(112, "TONES CV"), toggle(113, "STIR SPEED"), toggle(114, "STIR GATE")},
        {toggle(115, "FILTER CV"), none(), none()}},
     {60, 60}},
    {"STIR", Side::Dark, 3, {
        {toggle(116, "OUTSIDE IN"), toggle(117, "TONIC MOD"), toggle(118, "TIME MOD")},
        {toggle(119, "TIME CV"), toggle(120, "TIME FULL"), toggle(121, "DECAY CV")},
        {toggle(122, "ABSORB CV"), toggle(123, "BLEND CV"), toggle(124, "WAKE CV")}},
     {46, 46, 46}},
    {"STIR 2", Side::Dark, 2, {
        {toggle(125, "TONES CV"), toggle(126, "STIR SPEED"), toggle(127, "STIR GATE")},
        {toggle(128, "FILTER CV"), none(), none()}},
     {60, 60}},
    {"RESULT", Side::Dark, 3, {
        {toggle(129, "OUTSIDE IN"), toggle(130, "TONIC MOD"), toggle(131, "TIME MOD")},
        {toggle(132, "TIME CV"), toggle(133, "TIME FULL"), toggle(134, "DECAY CV")},
        {toggle(135, "ABSORB CV"), toggle(136, "BLEND CV"), toggle(137, "WAKE CV")}},
     {46, 46, 46}},
    {"RESULT 2", Side::Dark, 2, {
        {toggle(138, "TONES CV"), toggle(139, "STIR SPEED"), toggle(140, "STIR GATE")},
        {toggle(141, "FILTER CV"), none(), none()}},
     {60, 60}},
    {"VOICE", Side::Dark, 2, {
        {list(23, "OUTSIDE"), knob(33, "GRIT"), knob(29, "GLIDE")},
        {knob(25, "ATTACK"), knob(26, "RELEASE"), knob(27, "VELOCITY")}},
     {80, 80}},
    {"VOICE 2", Side::Dark, 2, {
        {list(28, "OCTAVE"), knob(37, "TOUCH TIME"), knob(31, "BEND")},
        {toggle(30, "KEY TRACK"), toggle(32, "KEY SYNC"), toggle(39, "UNPATCH")}},
     {80, 60}}};
constexpr Spec panel {&theme, pages, 22, 142, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

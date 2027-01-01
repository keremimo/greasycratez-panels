// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Murmur, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(44, 38, 66), rgb(22, 17, 41), rgb(255, 255, 255), rgb(188, 187, 195), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(44, 38, 66), rgb(22, 17, 41), rgb(255, 255, 255), rgb(188, 187, 195), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(55, 20, 34), rgb(28, 10, 17), rgb(15, 6, 9), rgb(211, 203, 206), rgb(187, 175, 180), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
constexpr Files files {94, 101, 7, 109, 108, -1, -1, -1, 3};
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 52, 53, 54, 55, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(75, "CUTOFF"), knob(90, "REVERB MIX"), knob(0, "LEVEL")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"FILES", Side::Files, 1, {
        {none(), none(), none()}},
     {4}, -1, nullptr, 196, nullptr, false, -1, 0, &files},
    {"CLOUD", Side::Dark, 3, {
        {list(114, "STRIP TO"), list(128, "OPEN LIST"), knob(1, "POSITION")},
        {knob(111, "STRIP"), toggle(124, "TOUCH STRIP"), knob(5, "SPRAY")},
        {knob(4, "DENSITY"), toggle(126, "CLOUD PAD"), choice(92, "EDIT SOURCE", "A", "B")}},
     {66, 66, 66}},
    {"CLOUD 2", Side::Dark, 3, {
        {toggle(13, "SYNC"), toggle(123, "TOUCH PLAY"), knob(3, "SIZE")},
        {knob(9, "PITCH"), knob(10, "PITCH SPRAY"), list(11, "SPRAY SCALE")},
        {knob(12, "REVERSE"), knob(2, "SCAN"), knob(6, "TIME JITTER")}},
     {66, 66, 66}},
    {"CLOUD 3", Side::Dark, 2, {
        {knob(7, "PAN SPRAY"), knob(8, "GAIN SPRAY"), knob(16, "BLEND")},
        {knob(36, "ATTACK"), knob(39, "RELEASE"), none()}},
     {80, 80}},
    {"TOUCH", Side::Dark, 2, {
        {toggle(127, "LIVE MARKERS"), list(122, "PITCH SNAP"), toggle(116, "STRIP SPRING")},
        {knob(115, "STRIP DEPTH"), knob(117, "FLOCK LAG"), knob(112, "RIBBON")}},
     {80, 80}},
    {"TOUCH 2", Side::Dark, 2, {
        {list(119, "RIBBON TO"), knob(120, "RIBBON DEPTH"), toggle(121, "RIBBON SPRING")},
        {toggle(125, "RIBBON STRIP"), choice(113, "PAD MODE", "Steer", "Bow"), knob(118, "BOW RELEASE")}},
     {80, 80}},
    {"SOURCE", Side::Dark, 2, {
        {toggle(110, "RESCAN"), knob(14, "SAMPLE A"), knob(18, "TUNE A")},
        {knob(15, "SAMPLE B"), knob(19, "TUNE B"), knob(17, "ROOT KEY")}},
     {80, 80}},
    {"SOURCE 2", Side::Dark, 2, {
        {knob(24, "SPLIT LO"), knob(25, "SPLIT HI"), knob(20, "LOW")},
        {knob(21, "BODY"), knob(22, "AIR"), knob(23, "LAYER SPRAY")}},
     {80, 80}},
    {"LOAD", Side::Dark, 1, {
        {knob(93, "BROWSE"), none(), none()}},
     {90}},
    {"SHAPE", Side::Dark, 2, {
        {knob(26, "SIDES"), knob(27, "TILT"), knob(28, "CURVE")},
        {knob(37, "DECAY"), knob(38, "SUSTAIN"), list(29, "VOICE MODE")}},
     {80, 80}},
    {"SHAPE 2", Side::Dark, 2, {
        {knob(30, "GLIDE"), knob(31, "BEND RANGE"), knob(34, "VELOCITY")},
        {knob(32, "KEY TRACK"), knob(33, "KEY POS"), knob(35, "FINE")}},
     {80, 80}},
    {"LFO", Side::Dark, 2, {
        {list(41, "1 SHAPE"), toggle(44, "1 SYNC"), toggle(45, "1 RETRIG")},
        {knob(40, "1 RATE"), knob(42, "1 FADE"), knob(43, "1 PHASE")}},
     {80, 80}},
    {"LFO 2", Side::Dark, 2, {
        {list(47, "2 SHAPE"), toggle(50, "2 SYNC"), toggle(51, "2 RETRIG")},
        {knob(46, "2 RATE"), knob(48, "2 FADE"), knob(49, "2 PHASE")}},
     {80, 80}},
    {"LFO 3", Side::Dark, 2, {
        {knob(52, "ATTACK"), knob(53, "DECAY"), knob(54, "SUSTAIN")},
        {knob(55, "RELEASE"), none(), none()}},
     {66, 66}, -1, env0, 64},
    {"MATRIX", Side::Dark, 3, {
        {list(56, "1 SRC"), list(57, "1 DEST"), knob(58, "1 AMT")},
        {list(59, "2 SRC"), list(60, "2 DEST"), knob(61, "2 AMT")},
        {list(62, "3 SRC"), list(63, "3 DEST"), knob(64, "3 AMT")}},
     {66, 66, 66}},
    {"MATRIX 2", Side::Dark, 3, {
        {list(65, "4 SRC"), list(66, "4 DEST"), knob(67, "4 AMT")},
        {list(68, "5 SRC"), list(69, "5 DEST"), knob(70, "5 AMT")},
        {list(71, "6 SRC"), list(72, "6 DEST"), knob(73, "6 AMT")}},
     {66, 66, 66}},
    {"FX", Side::Dark, 3, {
        {list(74, "FILTER TYPE"), knob(76, "RESONANCE"), knob(77, "FILTER ENV")},
        {knob(78, "FILTER KEY"), knob(79, "DRIFT"), knob(80, "WIDTH")},
        {knob(91, "PRE-DELAY"), toggle(82, "DELAY SYNC"), toggle(86, "PING PONG")}},
     {66, 66, 66}},
    {"FX 2", Side::Dark, 3, {
        {knob(81, "DELAY TIME"), knob(83, "DELAY FDBK"), knob(84, "DELAY TONE")},
        {knob(85, "DELAY MIX"), knob(87, "ROOM SIZE"), knob(88, "REVERB DECAY")},
        {knob(89, "DAMPING"), none(), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 19, 129, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Morsez, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(42, 39, 38), rgb(20, 18, 17), rgb(255, 255, 255), rgb(188, 187, 187), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(42, 39, 38), rgb(20, 18, 17), rgb(255, 255, 255), rgb(188, 187, 187), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(54, 20, 24), rgb(27, 10, 12), rgb(15, 6, 7), rgb(211, 203, 204), rgb(187, 175, 176), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 33, 34, 35, 36, at); }
void env1(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 85, 86, 87, 88, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(16, "REVERB LEVEL"), knob(1, "CROSSFADE"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PLAY", Side::Dark, 3, {
        {toggle(19, "1 LAYER"), toggle(45, "1 FLUX"), toggle(52, "1 ROLL")},
        {toggle(6, "REALIGN"), toggle(71, "2 LAYER"), toggle(97, "2 FLUX")},
        {toggle(104, "2 ROLL"), toggle(2, "LATCH"), list(20, "1 SOURCE")}},
     {46, 46, 66}},
    {"PLAY 2", Side::Dark, 3, {
        {list(26, "1 RATE"), knob(37, "1 LEVEL"), knob(39, "1 FILTER")},
        {list(72, "2 SOURCE"), list(78, "2 RATE"), knob(89, "2 LEVEL")},
        {knob(91, "2 FILTER"), knob(17, "COMPRESS"), none()}},
     {66, 66, 66}},
    {"LINE 1", Side::Dark, 2, {
        {list(61, "EDIT BLOCK"), toggle(21, "SEQUENCE"), toggle(51, "LOCK")},
        {toggle(47, "FLUX B1"), toggle(48, "FLUX B2"), toggle(49, "FLUX B3")}},
     {80, 60}},
    {"LINE 1B", Side::Dark, 2, {
        {toggle(50, "FLUX B4"), toggle(40, "VEL LANE"), toggle(41, "PITCH LANE")},
        {toggle(42, "LENGTH LANE"), toggle(43, "PAN LANE"), toggle(44, "FILTER LANE")}},
     {60, 60}},
    {"LINE 1C", Side::Dark, 3, {
        {knob(63, "STEP 1"), knob(64, "STEP 2"), knob(65, "STEP 3")},
        {knob(66, "STEP 4"), knob(67, "STEP 5"), knob(68, "STEP 6")},
        {knob(69, "STEP 7"), knob(70, "STEP 8"), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 63, 8},
    {"LINE 1D", Side::Dark, 2, {
        {list(62, "EDIT LANE"), knob(46, "FLUX AMT"), list(22, "BLOCK 1")},
        {list(23, "BLOCK 2"), list(24, "BLOCK 3"), list(25, "BLOCK 4")}},
     {80, 80}},
    {"LINE 2", Side::Dark, 2, {
        {list(113, "EDIT BLOCK"), toggle(73, "SEQUENCE"), toggle(103, "LOCK")},
        {toggle(99, "FLUX B1"), toggle(100, "FLUX B2"), toggle(101, "FLUX B3")}},
     {80, 60}},
    {"LINE 2B", Side::Dark, 2, {
        {toggle(102, "FLUX B4"), toggle(92, "VEL LANE"), toggle(93, "PITCH LANE")},
        {toggle(94, "LENGTH LANE"), toggle(95, "PAN LANE"), toggle(96, "FILTER LANE")}},
     {60, 60}},
    {"LINE 2C", Side::Dark, 3, {
        {knob(115, "STEP 1"), knob(116, "STEP 2"), knob(117, "STEP 3")},
        {knob(118, "STEP 4"), knob(119, "STEP 5"), knob(120, "STEP 6")},
        {knob(121, "STEP 7"), knob(122, "STEP 8"), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 115, 8},
    {"LINE 2D", Side::Dark, 2, {
        {list(114, "EDIT LANE"), knob(98, "FLUX AMT"), list(74, "BLOCK 1")},
        {list(75, "BLOCK 2"), list(76, "BLOCK 3"), list(77, "BLOCK 4")}},
     {80, 80}},
    {"SOUND", Side::Dark, 1, {
        {knob(29, "TUNE"), list(28, "OCTAVE"), knob(30, "VARY")}},
     {90}},
    {"SOUND 2", Side::Dark, 2, {
        {knob(33, "ATTACK"), knob(34, "DECAY"), knob(35, "SUSTAIN")},
        {knob(36, "RELEASE"), none(), none()}},
     {66, 66}, -1, env0, 64},
    {"SOUND 3", Side::Dark, 3, {
        {knob(85, "ATTACK"), knob(86, "DECAY"), knob(87, "SUSTAIN")},
        {knob(88, "RELEASE"), knob(81, "TUNE"), list(80, "OCTAVE")},
        {knob(82, "VARY"), none(), none()}},
     {48, 48, 48}, -1, env1, 64},
    {"FEEL", Side::Dark, 2, {
        {list(27, "1 DIRECTION"), knob(31, "1 HUMANISE"), knob(32, "1 DYNAMICS")},
        {knob(38, "1 PAN"), list(79, "2 DIRECTION"), knob(83, "2 HUMANISE")}},
     {80, 80}},
    {"FEEL 2", Side::Dark, 2, {
        {knob(84, "2 DYNAMICS"), knob(90, "2 PAN"), list(3, "ARP ORDER")},
        {knob(4, "ROOT KEY"), list(5, "BEND RANGE"), none()}},
     {80, 80}},
    {"FX", Side::Dark, 3, {
        {toggle(59, "1 PING PONG"), toggle(111, "2 PING PONG"), knob(53, "1 DRIVE")},
        {knob(54, "1 LO-FI"), knob(55, "1 DELAY MIX"), knob(60, "1 REVERB SEND")},
        {list(56, "1 DELAY TIME"), knob(57, "1 DELAY FDBK"), knob(58, "1 DELAY TONE")}},
     {66, 66, 66}},
    {"FX 2", Side::Dark, 3, {
        {list(108, "DELAY TIME"), knob(109, "DELAY FDBK"), knob(110, "DELAY TONE")},
        {knob(105, "DRIVE"), knob(106, "LO-FI"), knob(107, "DELAY MIX")},
        {knob(112, "REVERB SEND"), none(), none()}},
     {66, 66, 66}},
    {"MASTER", Side::Dark, 2, {
        {list(7, "LFO SHAPE"), knob(12, "CHORUS"), knob(13, "CHORUS RATE")},
        {knob(14, "REVERB SIZE"), knob(15, "REVERB TONE"), knob(18, "WIDTH")}},
     {80, 80}},
    {"MASTER 2", Side::Dark, 2, {
        {list(8, "SYNC"), knob(9, "FREE"), knob(10, "DEPTH")},
        {list(11, "TARGET"), none(), none()}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 20, 123, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

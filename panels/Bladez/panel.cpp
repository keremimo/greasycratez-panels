// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Bladez, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(75, 75, 68), rgb(48, 48, 42), rgb(255, 255, 255), rgb(197, 197, 195), rgb(179, 130, 60), rgb(16, 16, 18)},
    {rgb(75, 75, 68), rgb(48, 48, 42), rgb(255, 255, 255), rgb(197, 197, 195), rgb(179, 130, 60), rgb(16, 16, 18)},
    {rgb(66, 33, 34), rgb(33, 17, 17), rgb(18, 9, 9), rgb(213, 206, 206), rgb(191, 180, 180), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(179, 130, 60)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
void env0(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 19, 20, 21, 22, at); }
void env1(Canvas& g, const Shown& s, const Area& at) { draw_env(g, s, theme.dark, 46, 47, 48, 49, at); }

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(58, "RESONANCE"), knob(55, "DETUNE II"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PLAY", Side::Dark, 3, {
        {list(1, "I FEET"), list(28, "II FEET"), knob(56, "MIX I-II")},
        {knob(57, "BRILLIANCE"), knob(76, "RING MOD"), knob(65, "SUB PITCH")},
        {knob(92, "CHORUS DEPTH"), knob(93, "ECHO"), knob(97, "HALL")}},
     {66, 66, 66}},
    {"PLAY 2", Side::Dark, 3, {
        {knob(98, "HALL TIME"), knob(78, "SUSTAIN"), knob(80, "GLIDE TIME")},
        {knob(81, "DRIFT"), list(107, "TONE I"), list(108, "TONE II")},
        {toggle(113, "MPE ON"), knob(89, "RIBBON"), none()}},
     {66, 66, 66}},
    {"MPE", Side::Dark, 2, {
        {toggle(112, "PARAMETER LOCK"), list(114, "ZONE"), list(115, "CHANNELS")},
        {knob(116, "BEND RANGE"), toggle(117, "PERF PARAM LOCK"), toggle(118, "PRESS ON")}},
     {80, 80}},
    {"MPE 2", Side::Dark, 2, {
        {list(119, "PRESS DEST"), knob(120, "PRESS DEPTH"), toggle(121, "SLIDE ON")},
        {list(122, "SLIDE DEST"), knob(123, "SLIDE DEPTH"), none()}},
     {80, 80}},
    {"LAYER I", Side::Dark, 2, {
        {knob(2, "PWM SPEED"), knob(3, "PWM"), knob(4, "PULSE WIDTH")},
        {knob(8, "HPF"), knob(9, "RES H"), knob(10, "LPF")}},
     {80, 80}},
    {"LAYER I 2", Side::Dark, 2, {
        {knob(11, "I RES L"), knob(7, "I NOISE"), toggle(6, "I SAW")},
        {toggle(5, "I SQUARE"), toggle(109, "COPY I TO II"), toggle(111, "SWAP LAYERS")}},
     {80, 60}},
    {"I ENV", Side::Dark, 3, {
        {knob(12, "INIT LEVEL"), knob(13, "ATK LEVEL"), knob(14, "VCF ATTACK")},
        {knob(15, "VCF DECAY"), knob(16, "VCF RELEASE"), knob(17, "VCF MIX")},
        {knob(18, "SINE"), knob(23, "LEVEL"), none()}},
     {66, 66, 66}},
    {"I ENV 2", Side::Dark, 2, {
        {knob(19, "VCA ATTACK"), knob(20, "VCA DECAY"), knob(21, "VCA SUSTAIN")},
        {knob(22, "VCA RELEASE"), none(), none()}},
     {66, 66}, -1, env0, 64},
    {"I ENV 3", Side::Dark, 2, {
        {knob(24, "INIT BRIL"), knob(25, "INIT LEV"), knob(26, "AFTER BRIL")},
        {knob(27, "AFTER LEV"), none(), none()}},
     {80, 80}},
    {"LAYER II", Side::Dark, 2, {
        {knob(29, "PWM SPEED"), knob(30, "PWM"), knob(31, "PULSE WIDTH")},
        {knob(35, "HPF"), knob(36, "RES H"), knob(37, "LPF")}},
     {80, 80}},
    {"LAYER II 2", Side::Dark, 2, {
        {knob(38, "II RES L"), knob(34, "II NOISE"), toggle(33, "II SAW")},
        {toggle(32, "II SQUARE"), toggle(110, "COPY II TO I"), none()}},
     {80, 60}},
    {"II ENV", Side::Dark, 3, {
        {knob(39, "INIT LEVEL"), knob(40, "ATK LEVEL"), knob(41, "VCF ATTACK")},
        {knob(42, "VCF DECAY"), knob(43, "VCF RELEASE"), knob(44, "VCF MIX")},
        {knob(45, "SINE"), knob(50, "LEVEL"), none()}},
     {66, 66, 66}},
    {"II ENV 2", Side::Dark, 2, {
        {knob(46, "VCA ATTACK"), knob(47, "VCA DECAY"), knob(48, "VCA SUSTAIN")},
        {knob(49, "VCA RELEASE"), none(), none()}},
     {66, 66}, -1, env1, 64},
    {"II ENV 3", Side::Dark, 2, {
        {knob(51, "INIT BRIL"), knob(52, "INIT LEV"), knob(53, "AFTER BRIL")},
        {knob(54, "AFTER LEV"), none(), none()}},
     {80, 80}},
    {"MOD", Side::Dark, 3, {
        {knob(64, "SUB SPEED"), knob(66, "SUB FILTER"), knob(67, "SUB LEVEL")},
        {knob(69, "AFTER SPEED"), knob(70, "AFTER PITCH"), knob(71, "AFTER FILTER")},
        {knob(72, "RING ATTACK"), knob(73, "RING DECAY"), knob(74, "RING DEPTH")}},
     {66, 66, 66}},
    {"MOD 2", Side::Dark, 2, {
        {knob(75, "RING SPEED"), knob(68, "TOUCH BEND"), list(63, "SUB FUNCTION")},
        {list(106, "VELOCITY"), list(103, "PRESSURE TO"), none()}},
     {80, 80}},
    {"KEYS", Side::Dark, 3, {
        {knob(59, "BRIL LOW"), knob(60, "BRIL HIGH"), knob(61, "LEVEL LOW")},
        {knob(62, "LEVEL HIGH"), knob(84, "UNISON DET"), knob(82, "SPREAD")},
        {list(87, "BEND RANGE"), list(88, "RIBBON RANGE"), list(77, "SUSTAIN MODE")}},
     {66, 66, 66}},
    {"KEYS 2", Side::Dark, 2, {
        {list(79, "GLIDE MODE"), list(85, "VOICE MODE"), list(104, "WHEEL TO")},
        {choice(105, "PEDAL TO", "Volume", "Vol + Wah"), none(), none()}},
     {80, 80}},
    {"FX", Side::Dark, 2, {
        {list(94, "ECHO TIME"), knob(95, "ECHO REPEATS"), knob(96, "ECHO TONE")},
        {knob(99, "HALL TONE"), knob(100, "HALL PRE"), knob(91, "CHORUS SPEED")}},
     {80, 80}},
    {"FX 2", Side::Dark, 2, {
        {knob(102, "WIDTH"), knob(83, "LAYER PAN"), knob(101, "DRIVE")},
        {knob(86, "TUNE"), list(90, "CHORUS MODE"), none()}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 21, 124, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

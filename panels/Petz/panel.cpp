// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Petz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(250, 169, 174), rgb(195, 126, 131), rgb(16, 16, 18), rgb(45, 34, 37), rgb(145, 38, 46), rgb(255, 255, 255)},
    {rgb(239, 158, 165), rgb(186, 118, 123), rgb(16, 16, 18), rgb(30, 25, 27), rgb(127, 35, 42), rgb(255, 255, 255)},
    {rgb(126, 63, 70), rgb(64, 32, 35), rgb(35, 18, 19), rgb(227, 213, 214), rgb(211, 190, 192), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"PET", Side::Face, 2, {
        {knob(1, "POSITION"), list(32, "LFO 1 TO"), list(36, "LFO 2 TO")},
        {list(40, "LFO 3 TO"), list(64, "LFO SELECT"), foot(16, "EFFECT", true)}},
     {61, 61}, -1, picture, 78},
    {"PET 2", Side::Dark, 3, {
        {knob(17, "SPREAD"), knob(2, "SIZE"), knob(18, "CLOUD")},
        {knob(3, "PITCH"), knob(19, "DETUNE"), knob(4, "GRAINS")},
        {knob(20, "SHAPE"), knob(9, "SATURATOR"), knob(25, "DIFFUSE")}},
     {66, 66, 66}},
    {"PET 3", Side::Dark, 3, {
        {knob(12, "MIX"), knob(0, "VOLUME"), knob(5, "ATTACK")},
        {knob(21, "SUSTAIN"), knob(6, "RELEASE"), knob(22, "DECAY")},
        {knob(7, "FILTER"), knob(23, "RESO"), knob(10, "REVERB")}},
     {66, 66, 66}},
    {"PET 4", Side::Dark, 3, {
        {knob(26, "SHIMMER"), knob(11, "TAIL"), knob(27, "TONE")},
        {knob(8, "LFO 1 SPEED"), knob(34, "LFO 2 SPEED"), knob(38, "LFO 3 SPEED")},
        {list(24, "LFO 1 TYPE"), list(35, "LFO 2 TYPE"), list(39, "LFO 3 TYPE")}},
     {66, 66, 66}},
    {"PET 5", Side::Dark, 3, {
        {knob(33, "LFO 1 DEPTH"), knob(37, "LFO 2 DEPTH"), knob(41, "LFO 3 DEPTH")},
        {toggle(13, "RECORD"), toggle(63, "SHIFT"), toggle(14, "PLAY")},
        {toggle(31, "CLEAR"), toggle(15, "RANDOM"), toggle(65, "LFO ASSIGN")}},
     {66, 46, 46}},
    {"SHIFT", Side::Dark, 2, {
        {list(28, "SAT TYPE"), list(29, "FILTER TYPE"), list(30, "REVERB TYPE")},
        {choice(61, "REVERB ON", "Grains", "All"), none(), none()}},
     {80, 80}},
    {"LFO", Side::Dark, 2, {
        {knob(48, "ENV RELEASE"), knob(46, "ENV GAIN"), knob(47, "ENV ATTACK")},
        {toggle(45, "LFO SYNC"), none(), none()}},
     {80, 60}},
    {"SETUP", Side::Dark, 3, {
        {knob(50, "LENGTH"), list(54, "QUANTISE"), knob(56, "SCAN")},
        {list(57, "OVERTONE"), knob(58, "OVERTONE VOL"), knob(59, "OVERTONE TUNE")},
        {knob(60, "OVERTONE FINE"), knob(62, "RANDOM AMOUNT"), choice(49, "MEMORY", "Live", "Takes")}},
     {66, 66, 66}},
    {"SETUP 2", Side::Dark, 3, {
        {choice(52, "TRIGGER", "Input", "Play key"), toggle(51, "ARM"), list(53, "PITCH RANGE")},
        {toggle(55, "GRAIN SYNC"), choice(42, "LFO 1 RETRIG", "Off", "On", "One"), choice(43, "LFO 2 RETRIG", "Off", "On", "One")},
        {choice(44, "LFO 3 RETRIG", "Off", "On", "One"), none(), none()}},
     {66, 66, 66}},
    {"BENT", Side::Board, 3, {
        {knob(66, "CRYSTAL"), knob(67, "STUCK ROW"), knob(68, "BIT FLIP")},
        {knob(69, "JAM"), knob(70, "SAG"), knob(71, "LEAK")},
        {knob(72, "SWAP"), toggle(73, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 10, 74, 16, {{-1, -1}, {16, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

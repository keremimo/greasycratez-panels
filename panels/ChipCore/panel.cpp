// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// ChipCore, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(206, 201, 187), rgb(158, 154, 142), rgb(16, 16, 18), rgb(39, 39, 38), rgb(105, 78, 50), rgb(255, 255, 255)},
    {rgb(206, 201, 187), rgb(158, 154, 142), rgb(16, 16, 18), rgb(39, 39, 38), rgb(105, 78, 50), rgb(255, 255, 255)},
    {rgb(113, 79, 78), rgb(57, 40, 40), rgb(31, 22, 22), rgb(224, 216, 216), rgb(207, 195, 195), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(52, "CUTOFF"), knob(53, "RESONANCE"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PLAY", Side::Dark, 2, {
        {list(1, "CHIP"), list(2, "LANE"), list(3, "SHAPE")},
        {list(5, "LEVEL"), list(7, "DECAY"), list(6, "NOISE RATE")}},
     {80, 80}},
    {"PLAY 2", Side::Dark, 2, {
        {choice(4, "STACK", "Single", "Dual"), toggle(32, "VELOCITY"), toggle(33, "MONO")},
        {toggle(34, "GLIDE"), toggle(35, "BOUNCE"), none()}},
     {80, 60}},
    {"CHIP", Side::Dark, 2, {
        {list(40, "A"), list(41, "B"), list(42, "C")},
        {list(43, "D"), list(44, "E"), list(45, "F")}},
     {80, 80}},
    {"CHIP 2", Side::Dark, 2, {
        {list(46, "CHIP G"), list(47, "CHIP H"), knob(24, "SERIAL")},
        {knob(25, "PWM DEPTH"), knob(26, "FILTER SWEEP"), knob(27, "SWEEP TIME")}},
     {80, 80}},
    {"ARP", Side::Dark, 2, {
        {knob(8, "STEP 1"), knob(9, "STEP 2"), knob(10, "STEP 3")},
        {knob(11, "STEP 4"), list(12, "LENGTH"), list(13, "TICKS")}},
     {80, 80}},
    {"ARP 2", Side::Dark, 2, {
        {list(14, "CLOCK"), list(54, "ARP MODE"), list(55, "ARP ORDER")},
        {list(28, "VIBRATO"), list(29, "VIB SPEED"), toggle(15, "RUN")}},
     {80, 80}},
    {"MACRO", Side::Dark, 3, {
        {list(60, "STEP 1"), list(61, "STEP 2"), list(62, "STEP 3")},
        {list(63, "STEP 4"), list(64, "STEP 5"), list(65, "STEP 6")},
        {list(66, "STEP 7"), list(67, "STEP 8"), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 60, 8},
    {"MACRO 2", Side::Dark, 1, {
        {list(57, "VOL MACRO"), none(), none()}},
     {90}},
    {"MACRO 3", Side::Dark, 3, {
        {knob(68, "STEP 1"), knob(69, "STEP 2"), knob(70, "STEP 3")},
        {knob(71, "STEP 4"), knob(72, "STEP 5"), knob(73, "STEP 6")},
        {knob(74, "STEP 7"), knob(75, "STEP 8"), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 68, 8},
    {"MACRO 4", Side::Dark, 1, {
        {list(58, "PITCH MACRO"), none(), none()}},
     {90}},
    {"MACRO 2", Side::Dark, 3, {
        {list(76, "STEP 1"), list(77, "STEP 2"), list(78, "STEP 3")},
        {list(79, "STEP 4"), list(80, "STEP 5"), list(81, "STEP 6")},
        {list(82, "STEP 7"), list(83, "STEP 8"), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 76, 8},
    {"MACRO 2B", Side::Dark, 1, {
        {list(59, "SHAPE MACRO"), list(56, "MACRO SPEED"), none()}},
     {90}},
    {"FX", Side::Dark, 2, {
        {knob(30, "ECHO"), list(31, "ECHO TICKS"), knob(48, "ECHO FDBK")},
        {knob(49, "ECHO DAMP"), list(50, "CRUSH"), list(51, "DOWNSAMPLE")}},
     {80, 80}},
    {"FX 2", Side::Dark, 2, {
        {toggle(36, "KEY SYNC"), toggle(37, "LED FILTER"), toggle(38, "WIDE")},
        {toggle(39, "ECHO PONG"), none(), none()}},
     {60, 60}},
    {"BENT", Side::Board, 3, {
        {knob(16, "CLOCK LIFT"), knob(17, "DATA LINE"), knob(18, "ROW SHORT")},
        {knob(19, "TICK DRAG"), knob(20, "GATE TEAR"), knob(21, "BUS BLEED")},
        {choice(22, "PINS", "Low", "Mid", "High"), toggle(23, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 16, 84, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

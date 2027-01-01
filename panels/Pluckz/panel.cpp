// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Pluckz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(67, 64, 62), rgb(41, 39, 37), rgb(255, 255, 255), rgb(195, 194, 194), rgb(201, 148, 102), rgb(16, 16, 18)},
    {rgb(67, 64, 62), rgb(41, 39, 37), rgb(255, 255, 255), rgb(195, 194, 194), rgb(201, 148, 102), rgb(16, 16, 18)},
    {rgb(63, 29, 32), rgb(32, 15, 16), rgb(18, 8, 9), rgb(213, 205, 206), rgb(190, 178, 179), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(201, 148, 102)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
constexpr Steps steps0 {88, 8};

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(77, "RESO DAMP"), knob(21, "JAWARI BUZZ"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PLAY", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps0},
    {"PLAY 2", Side::Dark, 1, {
        {list(4, "PLAY MODE"), list(2, "SCALE"), toggle(97, "MPE ON")}},
     {90}},
    {"KNOBS", Side::Dark, 2, {
        {list(1, "INSTRUMENT"), list(3, "KEY"), knob(25, "SKIN SLAP")},
        {knob(37, "SYMPATHY"), knob(43, "DRONE LEVEL"), knob(13, "PICK EDGE")}},
     {80, 80}},
    {"KNOBS 2", Side::Dark, 2, {
        {knob(14, "PICK PLACE"), knob(55, "TREM DEPTH"), knob(30, "MEEND GLIDE")},
        {knob(70, "BODY MIX"), knob(78, "ECHO MIX"), knob(84, "ROOM MIX")}},
     {80, 80}},
    {"MPE", Side::Dark, 3, {
        {toggle(96, "PARAMETER LOCK"), list(98, "ZONE"), list(99, "CHANNELS")},
        {knob(100, "BEND RANGE"), toggle(101, "PERF PARAM LOCK"), toggle(102, "PRESS ON")},
        {toggle(103, "SLIDE ON"), none(), none()}},
     {66, 66, 46}},
    {"INSTR", Side::Dark, 1, {
        {list(5, "STRINGS"), list(9, "COURSES"), list(66, "PICK STYLE")}},
     {90}},
    {"STRINGS", Side::Dark, 2, {
        {knob(6, "SUSTAIN"), knob(7, "STIFFNESS"), knob(8, "AGE")},
        {knob(10, "COURSE DET"), knob(11, "OCTAVE MIX"), knob(12, "SPREAD")}},
     {80, 80}},
    {"STRINGS 2", Side::Dark, 2, {
        {knob(15, "PICK NOISE"), knob(16, "VELOCITY"), knob(17, "BLOOM")},
        {knob(18, "PALM MUTE"), knob(19, "REL DAMP"), knob(20, "FINE TUNE")}},
     {80, 80}},
    {"BRIDGE", Side::Dark, 3, {
        {knob(22, "BRIDGE CURVE"), knob(23, "BUZZ TONE"), knob(24, "BUZZ DECAY")},
        {knob(26, "SKIN PITCH"), knob(27, "SKIN RING"), knob(28, "NAIL CLICK")},
        {list(29, "MEEND RANGE"), knob(31, "SCOOP AMT"), knob(32, "MICROTONE")}},
     {66, 66, 66}},
    {"BRIDGE 2", Side::Dark, 2, {
        {knob(33, "VIBRATO"), knob(34, "VIB RATE"), knob(35, "VIB DELAY")},
        {knob(36, "PRESS SENS"), none(), none()}},
     {80, 80}},
    {"TARAF", Side::Dark, 2, {
        {knob(38, "TARAF DECAY"), knob(39, "TARAF TONE"), knob(40, "TARAF BUZZ")},
        {choice(41, "TARAF OCT", "Low", "Mid", "High"), knob(42, "TARAF DRIFT"), list(44, "DRONE MODE")}},
     {80, 80}},
    {"TARAF 2", Side::Dark, 2, {
        {knob(45, "CHIKARI AMT"), knob(46, "DRONE TONE"), knob(47, "TARAF WIDTH")},
        {knob(48, "SYMP PREDLY"), knob(49, "TANPURA MOD"), toggle(50, "DRONE HOLD")}},
     {80, 80}},
    {"PLAYING", Side::Dark, 3, {
        {list(51, "TREM MODE"), list(52, "TREM STYLE"), list(53, "TREM SYNC")},
        {knob(54, "TREM RATE"), knob(56, "TREM SWELL"), knob(57, "TREM LOOSE")},
        {knob(58, "TREM ACCENT"), knob(59, "GLISS SPEED"), list(60, "GLISS DIR")}},
     {66, 66, 66}},
    {"PLAYING 2", Side::Dark, 2, {
        {list(61, "GLISS SPAN"), knob(62, "GLISS VEL"), knob(63, "HUMANIZE")},
        {knob(64, "TRANSPOSE"), list(65, "MOD WHEEL"), none()}},
     {80, 80}},
    {"BODY", Side::Dark, 3, {
        {list(67, "BODY MODEL"), knob(68, "BODY SIZE"), knob(69, "BODY RING")},
        {knob(71, "MIC PLACE"), knob(72, "LOW"), knob(73, "HIGH")},
        {knob(74, "WIDTH"), knob(75, "WARMTH"), knob(76, "AIR")}},
     {66, 66, 66}},
    {"SPACE", Side::Dark, 3, {
        {list(79, "ECHO SYNC"), knob(80, "ECHO TIME"), knob(81, "ECHO FDBK")},
        {knob(82, "ECHO TONE"), knob(83, "ECHO SPREAD"), knob(85, "ROOM SIZE")},
        {knob(86, "ROOM TONE"), knob(87, "HALL GLOW"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 17, 104, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

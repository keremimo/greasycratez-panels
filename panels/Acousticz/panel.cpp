// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Acousticz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(82, 62, 57), rgb(54, 37, 33), rgb(255, 255, 255), rgb(199, 194, 192), rgb(219, 164, 97), rgb(16, 16, 18)},
    {rgb(82, 62, 57), rgb(54, 37, 33), rgb(255, 255, 255), rgb(199, 194, 192), rgb(219, 164, 97), rgb(16, 16, 18)},
    {rgb(69, 28, 31), rgb(35, 14, 16), rgb(19, 8, 9), rgb(214, 205, 206), rgb(192, 178, 179), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(219, 164, 97)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
constexpr Steps steps0 {38, 16};
constexpr Steps steps1 {54, 32};
constexpr Steps steps2 {86, 32};
constexpr Steps steps3 {118, 32};

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(198, "ROOM"), knob(182, "PALM MUTE"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PLAY", Side::Dark, 3, {
        {toggle(5, "PAD 1"), list(158, "1"), list(159, "1 TYPE")},
        {toggle(6, "PAD 2"), list(160, "2"), list(161, "2 TYPE")},
        {toggle(7, "PAD 3"), list(162, "3"), list(163, "3 TYPE")}},
     {66, 66, 66}},
    {"PLAY 2", Side::Dark, 3, {
        {toggle(8, "PAD 4"), list(164, "4"), list(165, "4 TYPE")},
        {toggle(9, "PAD 5"), list(166, "5"), list(167, "5 TYPE")},
        {toggle(10, "PAD 6"), list(168, "6"), list(169, "6 TYPE")}},
     {66, 66, 66}},
    {"PLAY 3", Side::Dark, 3, {
        {toggle(11, "CHORD PAD 7"), list(170, "CHORD 7"), list(171, "CHORD 7 TYPE")},
        {toggle(12, "CHORD PAD 8"), list(172, "CHORD 8"), list(173, "CHORD 8 TYPE")},
        {list(216, "KEYBOARD"), list(217, "KEY CHORD"), none()}},
     {66, 66, 66}},
    {"KNOBS", Side::Dark, 3, {
        {list(1, "PLAY"), list(2, "STRUMMING"), list(3, "PICKING")},
        {list(4, "SONG"), list(190, "BODY"), knob(209, "STRUM SPEED")},
        {knob(179, "PICK PLACE"), knob(178, "PICK EDGE"), knob(175, "SUSTAIN")}},
     {66, 66, 66}},
    {"KNOBS 2", Side::Dark, 2, {
        {list(202, "KEY"), list(205, "VOICING"), knob(15, "SWING")},
        {knob(210, "HUMAN"), none(), none()}},
     {80, 80}},
    {"STRUM", Side::Dark, 3, {
        {list(22, "1"), list(23, "2"), list(24, "3")},
        {list(25, "4"), list(26, "5"), list(27, "6")},
        {list(28, "7"), list(29, "8"), list(30, "9")}},
     {66, 66, 66}},
    {"STRUM 2", Side::Dark, 3, {
        {list(31, "10"), list(32, "11"), list(33, "12")},
        {list(34, "13"), list(35, "14"), list(36, "15")},
        {list(37, "16"), none(), none()}},
     {66, 66, 66}},
    {"STRUM 3", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps0},
    {"STRUM 4", Side::Dark, 1, {
        {list(13, "STRUM RATE"), list(14, "STRUM STEPS"), none()}},
     {90}},
    {"PICK", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps1},
    {"PICK 2", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps2},
    {"PICK 3", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps3},
    {"PICK 4", Side::Dark, 1, {
        {list(16, "PICK RATE"), list(17, "PICK STEPS"), knob(18, "THUMB")}},
     {90}},
    {"SONG", Side::Dark, 2, {
        {list(150, "STEP 1"), list(151, "STEP 2"), list(152, "STEP 3")},
        {list(153, "STEP 4"), list(154, "STEP 5"), list(155, "STEP 6")}},
     {80, 80}},
    {"SONG 2", Side::Dark, 2, {
        {list(156, "SONG STEP 7"), list(157, "SONG STEP 8"), list(19, "CHANGES")},
        {list(20, "CHORD LENGTH"), list(21, "SONG STEPS"), none()}},
     {80, 80}},
    {"STRINGS", Side::Dark, 2, {
        {list(174, "STRINGS"), knob(176, "STRING AGE"), list(177, "COURSES")},
        {knob(180, "PICK NOISE"), knob(181, "VELOCITY"), knob(183, "FINGER NOISE")}},
     {80, 80}},
    {"STRINGS 2", Side::Dark, 2, {
        {knob(184, "SYMPATHY"), knob(185, "FINE TUNE"), knob(186, "BUZZ")},
        {knob(187, "METAL"), knob(188, "BOW"), knob(189, "SLIDE BAR")}},
     {80, 80}},
    {"BODY", Side::Dark, 3, {
        {knob(191, "BODY SIZE"), knob(192, "BODY RING"), knob(193, "BODY AMOUNT")},
        {knob(194, "MIC PLACE"), knob(195, "LOW"), knob(196, "HIGH")},
        {knob(197, "WIDTH"), knob(199, "ROOM SIZE"), knob(200, "ROOM TONE")}},
     {66, 66, 66}},
    {"HAND", Side::Dark, 2, {
        {choice(201, "KEYS", "Pads", "Scale", "Held"), list(203, "SCALE"), toggle(204, "HOLD")},
        {list(206, "POSITION"), list(207, "TUNING"), list(208, "CAPO")}},
     {80, 80}},
    {"HAND 2", Side::Dark, 2, {
        {knob(211, "UP STROKES"), knob(212, "RELEASE"), list(213, "BEND RANGE")},
        {knob(214, "VIBRATO"), knob(215, "VIBRATO RATE"), none()}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 21, 218, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Spurz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(139, 87, 53), rgb(101, 58, 30), rgb(255, 255, 255), rgb(236, 229, 225), rgb(248, 187, 88), rgb(16, 16, 18)},
    {rgb(139, 87, 53), rgb(101, 58, 30), rgb(255, 255, 255), rgb(236, 229, 225), rgb(248, 187, 88), rgb(16, 16, 18)},
    {rgb(89, 38, 29), rgb(45, 19, 15), rgb(25, 10, 8), rgb(218, 207, 205), rgb(199, 181, 178), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(248, 187, 88)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(43, "TONE"), knob(22, "SPACE"), knob(0, "OUTPUT")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"SCENE", Side::Dark, 3, {
        {list(1, "SCENE"), knob(2, "TENSION"), list(3, "KEY")},
        {knob(4, "RHYTHM"), knob(5, "GUITAR"), knob(6, "LEAD")},
        {knob(7, "CHOIR"), knob(8, "LOW"), knob(9, "SCENERY")}},
     {66, 66, 66}},
    {"SCENE 2", Side::Dark, 2, {
        {knob(23, "DUST"), list(25, "TEMPO FEEL"), list(26, "MELODY VOICE")},
        {knob(24, "HEAT"), toggle(27, "ENDING"), none()}},
     {80, 80}},
    {"PARTS", Side::Dark, 2, {
        {choice(16, "RHYTHM VAR", "A", "B", "C"), choice(17, "GUITAR VAR", "A", "B", "C"), choice(18, "LEAD VAR", "A", "B", "C")},
        {choice(19, "CHOIR VAR", "A", "B", "C"), toggle(10, "RHYTHM MUTE"), toggle(11, "GUITAR MUTE")}},
     {80, 80}},
    {"PARTS 2", Side::Dark, 2, {
        {toggle(12, "LEAD MUTE"), toggle(13, "CHOIR MUTE"), choice(20, "LOW VAR", "A", "B", "C")},
        {choice(21, "SCENERY VAR", "A", "B", "C"), toggle(14, "LOW MUTE"), toggle(15, "SCENERY MUTE")}},
     {80, 80}},
    {"PLAY", Side::Dark, 3, {
        {choice(28, "PLAY MODE", "Scenes", "Instrument"), list(29, "INSTRUMENT"), toggle(30, "KEEP IN SCALE")},
        {toggle(31, "HOLD"), toggle(32, "AUTOPLAY"), toggle(33, "STOP ALL")},
        {knob(34, "VELOCITY"), list(35, "BEND RANGE"), knob(36, "GLIDE")}},
     {66, 46, 66}},
    {"SPACE", Side::Dark, 3, {
        {knob(45, "REVERB"), knob(37, "SPRING"), knob(38, "CANYON ECHO")},
        {list(39, "ECHO TIME"), knob(40, "REPEATS"), knob(44, "WIDTH")},
        {knob(41, "TREMOLO"), list(42, "TREM SPEED"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 7, 46, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

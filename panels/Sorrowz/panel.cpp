// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Sorrowz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(251, 248, 237), rgb(196, 193, 184), rgb(16, 16, 18), rgb(78, 77, 76), rgb(135, 103, 78), rgb(255, 255, 255)},
    {rgb(251, 248, 237), rgb(196, 193, 184), rgb(16, 16, 18), rgb(78, 77, 76), rgb(135, 103, 78), rgb(255, 255, 255)},
    {rgb(130, 96, 96), rgb(66, 49, 49), rgb(36, 27, 27), rgb(228, 220, 220), rgb(212, 201, 201), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(1, "DUSK"), knob(2, "WEATHER"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PLAY", Side::Dark, 3, {
        {knob(3, "ARRIVE"), knob(4, "REMAIN"), knob(5, "FOG")},
        {knob(6, "ACHE"), knob(7, "THIN"), knob(8, "GLINT")},
        {knob(9, "TIDE"), list(10, "HEIGHT"), knob(11, "WEAR")}},
     {66, 66, 66}},
    {"PLAY 2", Side::Dark, 3, {
        {list(12, "CHAPTER"), list(13, "PAGE"), toggle(14, "MONO")},
        {toggle(15, "TOUCH"), toggle(29, "LOWER"), toggle(30, "HIGHER")},
        {toggle(31, "TURN"), none(), none()}},
     {66, 46, 46}},
    {"TAPE", Side::Dark, 3, {
        {knob(16, "HISS"), knob(17, "WOW"), knob(18, "FLUTTER")},
        {knob(19, "DROPOUTS"), knob(20, "HEAT"), knob(21, "AGE")},
        {knob(23, "GAP"), knob(22, "MOTOR"), none()}},
     {66, 66, 66}},
    {"KEYS", Side::Dark, 2, {
        {knob(28, "GLIDE"), knob(25, "BEND"), knob(24, "TUNE")},
        {knob(26, "SPREAD"), knob(27, "STATIC"), none()}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 5, 32, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, 1};
} // namespace
KIT_PANEL(panel)

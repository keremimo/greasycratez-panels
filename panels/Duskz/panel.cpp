// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Duskz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(25, 36, 50), rgb(6, 15, 27), rgb(255, 255, 255), rgb(183, 186, 190), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(25, 36, 50), rgb(6, 15, 27), rgb(255, 255, 255), rgb(183, 186, 190), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(48, 19, 28), rgb(24, 10, 14), rgb(13, 6, 8), rgb(209, 203, 205), rgb(185, 175, 178), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
constexpr Steps steps0 {46, 8};

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(1, "EDGE"), knob(2, "ORBIT"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PLAY", Side::Dark, 3, {
        {toggle(5, "SWELL"), toggle(6, "STAC"), toggle(7, "DRIVE")},
        {toggle(8, "INVERT"), knob(3, "FLUX"), knob(21, "ECHO TIME")},
        {knob(22, "REPEAT"), knob(23, "ECHO MIX"), knob(28, "SPACE MIX")}},
     {46, 66, 66}},
    {"PLAY 2", Side::Dark, 2, {
        {knob(39, "BLEND"), toggle(29, "RECORD"), toggle(30, "OVERDUB")},
        {toggle(31, "LOOP PLAY"), none(), none()}},
     {80, 60}},
    {"PLAY 3", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps0},
    {"VOICE", Side::Dark, 3, {
        {choice(4, "ORBIT MODE", "Ratio", "Free Hz"), knob(9, "ATTACK"), knob(10, "RELEASE")},
        {knob(13, "CYCLE"), list(44, "BEND RANGE"), knob(11, "STAC RATE")},
        {list(12, "STAC SYNC"), knob(14, "STAC BLEND"), knob(15, "DRIVE AMT")}},
     {66, 66, 66}},
    {"VOICE 2", Side::Dark, 2, {
        {knob(16, "DRIFT WIDTH"), knob(41, "VELOCITY"), list(42, "PRESS TO")},
        {list(43, "WHEEL TO"), none(), none()}},
     {80, 80}},
    {"SPACE", Side::Dark, 2, {
        {list(24, "ECHO SYNC"), knob(26, "FORM"), knob(25, "SUSTAIN")},
        {knob(27, "WALLS"), list(40, "ROUTING"), knob(45, "WIDTH")}},
     {80, 80}},
    {"LOOP", Side::Dark, 2, {
        {toggle(32, "CLEAR SPLICE"), toggle(33, "CLEAR ALL"), list(34, "SCROLL")},
        {knob(35, "START"), knob(36, "END"), knob(37, "SPEED")}},
     {80, 80}},
    {"LOOP 2", Side::Dark, 2, {
        {knob(38, "TRAVEL"), list(17, "ROOT"), list(18, "SCALE")},
        {knob(19, "INDEX"), knob(20, "GLIDE"), none()}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 9, 54, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Doppelz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(211, 217, 219), rgb(162, 167, 168), rgb(16, 16, 18), rgb(53, 55, 57), rgb(16, 16, 18), rgb(255, 255, 255)},
    {rgb(203, 209, 213), rgb(155, 161, 164), rgb(16, 16, 18), rgb(52, 53, 55), rgb(16, 16, 18), rgb(255, 255, 255)},
    {rgb(112, 82, 87), rgb(57, 41, 44), rgb(31, 23, 24), rgb(224, 217, 218), rgb(206, 196, 198), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(3, "VOLUME"), list(7, "MODE A"), list(8, "MODE B")},
        {knob(29, "DRY"), knob(0, "MASTER"), choice(5, "BANK A", "1", "2")}},
     {61, 61}, -1, picture, 78},
    {"PEDAL 2", Side::Dark, 1, {
        {choice(6, "BANK B", "3", "4"), choice(30, "BLEND", "Cut", "Layer"), toggle(31, "LOOP SYNC")}},
     {90}},
    {"BANKS", Side::Dark, 3, {
        {list(9, "SOUND 1"), list(13, "MODE 1"), knob(17, "SPEED 1")},
        {knob(21, "LEVEL 1"), list(10, "SOUND 2"), list(14, "MODE 2")},
        {knob(18, "SPEED 2"), knob(22, "LEVEL 2"), list(11, "SOUND 3")}},
     {66, 66, 66}},
    {"BANKS 2", Side::Dark, 3, {
        {list(15, "MODE 3"), knob(19, "SPEED 3"), knob(23, "LEVEL 3")},
        {list(12, "SOUND 4"), list(16, "MODE 4"), knob(20, "SPEED 4")},
        {knob(24, "LEVEL 4"), none(), none()}},
     {66, 66, 66}},
    {"GRAB", Side::Dark, 2, {
        {list(35, "GRAB BANK"), knob(33, "FADE OUT"), toggle(34, "GRAB")},
        {toggle(25, "REVERSE 1"), toggle(26, "REVERSE 2"), toggle(27, "REVERSE 3")}},
     {80, 60}},
    {"GRAB 2", Side::Dark, 2, {
        {toggle(28, "REVERSE 4"), toggle(32, "MONO"), toggle(4, "STOP ALL")},
        {toggle(36, "CLEAR GRABS"), toggle(1, "TRIGGER A"), toggle(2, "TRIGGER B")}},
     {60, 60}},
    {"BENT", Side::Board, 3, {
        {knob(37, "CLOCK"), knob(38, "BITS"), knob(39, "STUCK")},
        {knob(40, "JUMP"), knob(41, "SAG"), knob(42, "FLIP")},
        {knob(43, "ECHO"), toggle(44, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 7, 45, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

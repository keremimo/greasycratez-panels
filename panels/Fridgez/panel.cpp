// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Fridgez, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(97, 86, 73), rgb(66, 57, 46), rgb(255, 255, 255), rgb(217, 215, 212), rgb(196, 152, 104), rgb(16, 16, 18)},
    {rgb(190, 193, 198), rgb(144, 147, 151), rgb(16, 16, 18), rgb(37, 38, 40), rgb(96, 72, 47), rgb(255, 255, 255)},
    {rgb(108, 76, 82), rgb(55, 38, 41), rgb(30, 21, 23), rgb(223, 216, 217), rgb(205, 194, 196), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(186, 135, 80)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"AMP", Side::Face, 2, {
        {toggle(7, "ULTRA HI"), list(5, "MID FREQ"), list(6, "ULTRA LO")},
        {choice(8, "RIG", "Arena", "Studio"), knob(1, "VOLUME"), foot(15, "ENGAGE", true)}},
     {61, 61}, -1, picture, 78},
    {"AMP 2", Side::Dark, 2, {
        {knob(4, "TREBLE"), knob(3, "MIDRANGE"), knob(2, "BASS")},
        {knob(9, "DRIVE"), knob(10, "SAG"), knob(12, "MIC")}},
     {80, 80}},
    {"AMP 3", Side::Dark, 2, {
        {list(11, "CABINET"), knob(0, "MASTER"), knob(13, "CLEAN BLEND")},
        {knob(14, "DI / CAB"), none(), none()}},
     {80, 80}},
    {"CAB", Side::Dark, 1, {
        {toggle(16, "BRIGHT"), toggle(17, "PAD"), choice(18, "BIAS", "1964", "1966")}},
     {90}},
    {"BENT", Side::Board, 3, {
        {knob(19, "TORN CONE"), knob(20, "COLD BIAS"), knob(21, "BROWNOUT")},
        {knob(22, "LOOSE TUBE"), knob(23, "FRIDGE HUM"), knob(24, "MOTORBOAT")},
        {knob(25, "MICROPHONIC"), toggle(26, "BENT"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 5, 27, 15, {{-1, -1}, {15, -1}}, nullptr, {"", ""}, 1};
} // namespace
KIT_PANEL(panel)

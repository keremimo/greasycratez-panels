// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Fieldz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(176, 176, 119), rgb(142, 142, 95), rgb(16, 16, 18), rgb(36, 36, 30), rgb(82, 77, 62), rgb(255, 255, 255)},
    {rgb(59, 76, 70), rgb(34, 48, 44), rgb(255, 255, 255), rgb(192, 197, 196), rgb(237, 217, 165), rgb(16, 16, 18)},
    {rgb(60, 33, 35), rgb(30, 17, 18), rgb(16, 9, 10), rgb(212, 206, 207), rgb(189, 180, 180), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"FIELD", Side::Face, 2, {
        {knob(5, "LEFT X"), knob(6, "LEFT Y"), knob(7, "RIGHT X")},
        {knob(8, "RIGHT Y"), toggle(9, "L IN"), foot(17, "ENGAGE", true)}},
     {61, 61}, -1, picture, 78},
    {"FIELD 2", Side::Dark, 3, {
        {toggle(10, "L MOD"), toggle(11, "L ENV"), toggle(12, "L CROSS")},
        {toggle(13, "R IN"), toggle(14, "R MOD"), toggle(15, "R ENV")},
        {toggle(16, "R CROSS"), knob(1, "VOL L"), knob(2, "GAIN L")}},
     {46, 46, 66}},
    {"FIELD 3", Side::Dark, 2, {
        {knob(3, "GAIN R"), knob(4, "VOL R"), knob(18, "TOUCH L")},
        {knob(19, "TOUCH R"), knob(20, "LINK"), knob(0, "VOLUME")}},
     {80, 80}},
    {"FIELD 4", Side::Dark, 2, {
        {knob(22, "INPUT"), knob(23, "MIX"), toggle(21, "HOLD")},
        {toggle(24, "BREATH"), none(), none()}},
     {80, 60}},
    {"PATCH", Side::Dark, 2, {
        {knob(27, "DRIFT"), knob(28, "TONE"), knob(29, "WIDTH")},
        {choice(25, "RANGE", "Low", "Mid", "High"), choice(26, "CLIP", "Soft", "Hard", "Fold"), none()}},
     {80, 80}},
    {"BENT", Side::Board, 3, {
        {knob(30, "DIODE"), knob(31, "STUCK"), knob(32, "LEAK")},
        {knob(33, "SWAP"), knob(34, "FLIP"), knob(35, "SAG")},
        {knob(36, "JITTER"), toggle(37, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 6, 38, 17, {{-1, -1}, {17, -1}}, nullptr, {"", ""}, 1};
} // namespace
KIT_PANEL(panel)

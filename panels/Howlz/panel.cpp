// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Howlz, GreasyCratez's effect: a feedback generator. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Gain, Onset, Type, Dry, Momentary, Engage, Track, Root, Scale, Octave, Sync, Hang, Drive, Tone,
             Sway, Width, Sens, Slip, Leak, Xtal, BitRot, Starve, Finger, Cone, Bend, Params };

const Theme theme {
    {rgb(216, 216, 218), rgb(184, 184, 188), rgb(18, 18, 20), rgb(76, 76, 79), rgb(176, 32, 32), rgb(255, 255, 255)},
    {rgb(40, 40, 40), rgb(20, 20, 20), rgb(246, 244, 240), rgb(177, 176, 173), rgb(240, 64, 64), rgb(20, 18, 22)},
    {rgb(146, 100, 50), rgb(60, 38, 16), rgb(30, 19, 9), rgb(248, 236, 214), rgb(244, 228, 198), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(56, 56, 58), rgb(30, 30, 32), rgb(8, 8, 10), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 64, 48),
    &wordmark, rgb(18, 18, 20), rgb(18, 18, 20)};

const Page pages[] {
    {"PEDAL", Side::Face, 3, {
        {knob(Gain, "GAIN"), knob(Onset, "ONSET"), list(Type, "TYPE")},
        {toggle(Momentary, "HOLD"), toggle(Dry, "DRY"), none()},
        {none(), wordmark_of("HOWLZ"), foot(Engage, "ENGAGE", true)}},
     {60, 38, 42}},
    {"TRACK", Side::Dark, 2, {
        {choice(Track, "TRACK", "TRACK", "SCALE", "KEY"), list(Root, "ROOT"), list(Scale, "SCALE")},
        {knob(Octave, "OCTAVE"), list(Sync, "SYNC"), knob(Level, "LEVEL")}},
     {44, 60}},
    {"OUTBOARD", Side::Dark, 2, {
        {knob(Drive, "DRIVE"), knob(Tone, "TONE"), knob(Hang, "HANG")},
        {knob(Sway, "SWAY"), knob(Width, "WIDTH"), knob(Sens, "SENS")}},
     {60, 60}},
    {"BENT", Side::Board, 3, {
        {knob(Slip, "Slip"), knob(Leak, "Leak"), knob(Xtal, "Xtal")},
        {knob(BitRot, "Bit Rot"), knob(Starve, "Starve"), knob(Finger, "Finger")},
        {choice(Cone, "Cone", "Stock", "Torn", "Blown"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec howlz {&theme, pages, 4, Params, Engage, {{-1, Gain}, {Engage, -1}}};
KIT_PANEL(howlz)

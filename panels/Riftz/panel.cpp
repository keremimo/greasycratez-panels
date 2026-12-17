// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Riftz, GreasyCratez's effect: a two-second capture read back by eight grains. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Size, Halo, Destroy, Nutrients, TubeX, TubeY, Freeze, Mix, Spread, Tone, Tube, Xtal, Finger,
             Wormhole, Mirror, Runaway, Splice, Rail, Bend, Engage, Patch, Params };

const Theme theme {
    {rgb(240, 232, 208), rgb(212, 204, 176), rgb(28, 36, 32), rgb(91, 94, 83), rgb(184, 36, 32), rgb(255, 255, 255)},
    {rgb(16, 60, 52), rgb(8, 36, 32), rgb(246, 244, 240), rgb(171, 181, 177), rgb(240, 176, 48), rgb(20, 18, 22)},
    {rgb(44, 42, 50), rgb(24, 23, 28), rgb(16, 16, 20), rgb(240, 160, 48), rgb(200, 196, 204), rgb(96, 216, 176), rgb(64, 192, 152)},
    {Cap::Smooth, rgb(240, 88, 80), rgb(200, 40, 36), rgb(96, 12, 12), rgb(255, 255, 255), rgb(42, 8, 8)},
    rgb(255, 64, 48),
    &wordmark, rgb(16, 44, 36), rgb(16, 44, 36), Art::Band, rgb(96, 208, 176), rgb(28, 36, 32)};

const Page pages[] {
    {"PEDAL", Side::Face, 3, {
        {knob(Size, "SIZE"), knob(Destroy, "DESTROY"), knob(Nutrients, "NUTRIENTS")},
        {knob(Halo, "HALO"), knob(Mix, "MIX"), knob(Tone, "TONE")},
        {foot(Freeze, "FREEZE", true), wordmark_of("RIFTZ"), foot(Engage, "ENGAGE", true)}},
     {60, 60, 42}},
    {"TUBE", Side::Dark, 2, {
        {knob(TubeX, "TUBE X"), knob(TubeY, "TUBE Y"), knob(Spread, "SPREAD")},
        {knob(Level, "LEVEL"), toggle(Tube, "TUBE"), none()}},
     {60, 60}},
    {"BENT", Side::Board, 3, {
        {knob(Xtal, "Xtal"), knob(Finger, "Finger"), knob(Wormhole, "Wormhole")},
        {knob(Mirror, "Mirror"), knob(Runaway, "Runaway"), knob(Splice, "Splice")},
        {choice(Rail, "Rail", "15V", "9V", "Starve"), choice(Patch, "Patch", "Norm", "Pre", "Cross"), toggle(Bend, "BEND")}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec riftz {&theme, pages, 3, Params, Engage, {{-1, Size}, {Engage, -1}}};
KIT_PANEL(riftz)

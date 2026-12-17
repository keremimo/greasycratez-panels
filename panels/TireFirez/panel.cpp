// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Tire Firez, GreasyCratez's effect: a pitch shifter gone wrong. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Shift, Nightmare, Smolder, Stink, Mix, Tone, Step, Drift, Rot, Smoke, Hell, Melt, Stick, Rail,
             Bend, Engage, Patch, Params };

const Theme theme {
    {rgb(60, 56, 52), rgb(36, 33, 30), rgb(255, 240, 220), rgb(189, 177, 163), rgb(248, 128, 48), rgb(20, 18, 22)},
    {rgb(48, 40, 36), rgb(26, 21, 18), rgb(246, 244, 240), rgb(179, 176, 172), rgb(248, 128, 48), rgb(20, 18, 22)},
    {rgb(44, 42, 50), rgb(24, 23, 28), rgb(16, 16, 20), rgb(240, 160, 48), rgb(200, 196, 204), rgb(248, 128, 48), rgb(240, 112, 32)},
    {Cap::Smooth, rgb(248, 144, 72), rgb(224, 96, 16), rgb(108, 40, 4), rgb(255, 255, 255), rgb(42, 16, 4)},
    rgb(255, 112, 32),
    &wordmark, rgb(28, 20, 16), rgb(28, 20, 16), Art::Band, rgb(232, 104, 24), rgb(248, 176, 64)};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Shift, "SHIFT"), knob(Nightmare, "NIGHTMARE"), knob(Mix, "MIX")},
        {knob(Smolder, "SMOLDER"), knob(Stink, "STINK"), knob(Tone, "TONE")},
        {knob(Step, "STEP"), knob(Level, "LEVEL"), none()},
        {none(), wordmark_of("TIRE FIREZ"), foot(Engage, "ENGAGE", true)}},
     {54, 54, 54, 38}},
    {"BENT", Side::Board, 3, {
        {knob(Drift, "Drift"), knob(Rot, "Rot"), knob(Smoke, "Smoke")},
        {knob(Hell, "Hell"), knob(Melt, "Melt"), knob(Stick, "Stick")},
        {choice(Rail, "Rail", "15V", "9V", "Starve"), choice(Patch, "Patch", "Norm", "Crush", "Cross"), toggle(Bend, "BEND")}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec tirefirez {&theme, pages, 2, Params, Engage, {{-1, Shift}, {Engage, -1}}};
KIT_PANEL(tirefirez)

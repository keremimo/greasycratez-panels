// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Tapewormz, GreasyCratez's effect: a tape machine with six faults. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Face, Abuse, Speed, Age, Saturate, Collar, Mix, Slither, Gnaw, Spool, Slime, Burrow, Hatch, Diet,
             Bend, Engage, Patch, Params };

const Theme theme {
    {rgb(240, 168, 56), rgb(208, 136, 24), rgb(44, 24, 12), rgb(69, 42, 16), rgb(140, 32, 72), rgb(255, 255, 255)},
    {rgb(76, 44, 24), rgb(44, 24, 12), rgb(246, 244, 240), rgb(186, 177, 169), rgb(248, 128, 168), rgb(20, 18, 22)},
    {rgb(44, 42, 50), rgb(24, 23, 28), rgb(16, 16, 20), rgb(240, 160, 48), rgb(200, 196, 204), rgb(240, 160, 64), rgb(240, 144, 48)},
    {Cap::Smooth, rgb(248, 144, 176), rgb(208, 80, 120), rgb(112, 28, 56), rgb(255, 255, 255), rgb(60, 12, 28)},
    rgb(255, 112, 80),
    &wordmark, rgb(60, 28, 12), rgb(60, 28, 12)};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Abuse, "ABUSE"), knob(Speed, "SPEED"), list(Face, "FACE")},
        {knob(Age, "AGE"), knob(Saturate, "SATURATE"), knob(Collar, "COLLAR")},
        {knob(Mix, "MIX"), knob(Level, "LEVEL"), none()},
        {none(), wordmark_of("TAPEWORMZ"), foot(Engage, "ENGAGE", true)}},
     {54, 54, 54, 38}},
    {"BENT", Side::Board, 3, {
        {knob(Slither, "Slither"), knob(Gnaw, "Gnaw"), knob(Spool, "Spool")},
        {knob(Slime, "Slime"), knob(Burrow, "Burrow"), knob(Hatch, "Hatch")},
        {choice(Diet, "Diet", "Highs", "Lows", "Mids"), choice(Patch, "Patch", "Norm", "Echo", "Post"), toggle(Bend, "BEND")}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec tapewormz {&theme, pages, 2, Params, Engage, {{-1, Face}, {Engage, -1}}};
KIT_PANEL(tapewormz)

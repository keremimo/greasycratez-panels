// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Skullcrushz, GreasyCratez's effect: a distortion with three ways to clip. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Smash, Body, Tone, Gate, Mix, Weapon, Bias, LiveMeter, Meter, Rectify, Chatter, Block, Caw, Finger,
             Mud, Rails, Bend, Engage, Patch, Params };

const Theme theme {
    {rgb(196, 48, 32), rgb(148, 28, 18), rgb(255, 248, 236), rgb(243, 219, 206), rgb(44, 12, 12), rgb(255, 255, 255)},
    {rgb(76, 20, 18), rgb(42, 10, 10), rgb(246, 244, 240), rgb(186, 171, 168), rgb(248, 104, 72), rgb(20, 18, 22)},
    {rgb(44, 42, 50), rgb(24, 23, 28), rgb(16, 16, 20), rgb(240, 160, 48), rgb(200, 196, 204), rgb(240, 80, 64), rgb(232, 60, 48)},
    {Cap::Smooth, rgb(244, 236, 216), rgb(212, 200, 168), rgb(140, 128, 100), rgb(24, 16, 16), rgb(64, 20, 16)},
    rgb(255, 80, 48),
    &wordmark, rgb(255, 248, 236), rgb(72, 12, 12)};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Smash, "SMASH"), knob(Tone, "TONE"), knob(Mix, "MIX")},
        {knob(Body, "BODY"), knob(Gate, "GATE"), knob(Level, "LEVEL")},
        {knob(Bias, "BIAS"), choice(Weapon, "WEAPON", "CLUB", "BLADE", "HAMMER"), none()},
        {none(), wordmark_of("SKULLCRUSHZ"), foot(Engage, "ENGAGE", true)}},
     {54, 54, 54, 38}},
    {"BENT", Side::Board, 3, {
        {knob(Rectify, "Rectify"), knob(Chatter, "Chatter"), knob(Block, "Block")},
        {knob(Caw, "Caw"), knob(Finger, "Finger"), knob(Mud, "Mud")},
        {choice(Rails, "Rails", "15V", "9V", "4V"), choice(Patch, "Patch", "Norm", "Pre", "Cross"), toggle(Bend, "BEND")}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec skullcrushz {&theme, pages, 2, Params, Engage, {{-1, Smash}, {Engage, -1}}};
KIT_PANEL(skullcrushz)

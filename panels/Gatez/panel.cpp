// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Gatez, GreasyCratez's effect: a 1980s digital reverb with a gate. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, ELevel, PreEQ, Time, Mode, EffectOn, Shape, Hold, Threshold, Snap, PreDelay, Width, LoCut, Crush,
             Drift, Feed, Leak, Chatter, Tilt, Chip, Bend, Params };

const Theme theme {
    {rgb(92, 92, 102), rgb(66, 66, 74), rgb(244, 240, 230), rgb(211, 208, 202), rgb(240, 96, 192), rgb(20, 18, 22)},
    {rgb(36, 36, 42), rgb(18, 18, 22), rgb(246, 244, 240), rgb(176, 175, 173), rgb(240, 96, 192), rgb(20, 18, 22)},
    {rgb(140, 22, 104), rgb(54, 8, 40), rgb(34, 6, 26), rgb(250, 226, 244), rgb(226, 190, 216), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Smooth, rgb(246, 239, 216), rgb(220, 207, 170), rgb(154, 140, 104), rgb(24, 24, 24), rgb(58, 58, 64)},
    rgb(255, 64, 64),
    &wordmark, rgb(244, 240, 230), rgb(244, 240, 230), Art::Band, rgb(44, 44, 50), rgb(24, 24, 28)};

const Page pages[] {
    {"PEDAL", Side::Face, 3, {
        {knob(ELevel, "E.LEVEL"), knob(PreEQ, "PRE EQ"), knob(Time, "TIME")},
        {list(Mode, "MODE"), list(Shape, "SHAPE"), knob(PreDelay, "PRE-DELAY")},
        {none(), wordmark_of("GATEZ"), foot(EffectOn, "EFFECT", true)}},
     {60, 60, 42}},
    {"DECK", Side::Dark, 2, {
        {knob(Hold, "HOLD"), knob(Threshold, "THRESHOLD"), knob(Snap, "SNAP")},
        {knob(Width, "WIDTH"), knob(LoCut, "LO CUT"), knob(Level, "LEVEL")}},
     {60, 60}},
    {"BENT", Side::Board, 3, {
        {knob(Crush, "Crush"), knob(Drift, "Drift"), knob(Feed, "Feed")},
        {knob(Leak, "Leak"), knob(Chatter, "Chatter"), knob(Tilt, "Tilt")},
        {choice(Chip, "Chip", "Stock", "Flip", "Dice"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec gatez {&theme, pages, 3, Params, EffectOn, {{-1, Mode}, {EffectOn, -1}}};
KIT_PANEL(gatez)

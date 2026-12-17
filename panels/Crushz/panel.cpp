// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Crushz, GreasyCratez's effect: tube and mech distortion, a low-pass and a compressor. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Tube, Mech, DistOn, Cutoff, Res, FilterOn, Amount, Phat, CompOn, Volume, Mix, MasterOn, Input,
             LowKeep, Width, Patch, PatchPrev, PatchNext, Randomize, Fold, Sputter, Squeal, Rattle, Gravel, Hum, Order,
             Bend, Params };

const Theme theme {
    {rgb(52, 52, 60), rgb(32, 32, 38), rgb(244, 228, 180), rgb(179, 168, 138), rgb(216, 168, 56), rgb(20, 18, 22)},
    {rgb(38, 38, 44), rgb(20, 20, 24), rgb(246, 244, 240), rgb(177, 175, 174), rgb(180, 180, 248), rgb(20, 18, 22)},
    {rgb(128, 120, 84), rgb(58, 54, 34), rgb(27, 25, 16), rgb(242, 238, 218), rgb(222, 214, 184), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(74, 74, 80), rgb(44, 44, 50), rgb(14, 14, 18), rgb(240, 200, 80), rgb(216, 168, 56)},
    rgb(180, 180, 255),
    &wordmark, rgb(240, 200, 80), rgb(240, 200, 80), Art::Frame, rgb(240, 200, 80), rgb(140, 104, 32)};

const Page pages[] {
    {"PANEL", Side::Face, 3, {
        {knob(Tube, "TUBE"), knob(Mech, "MECH"), knob(Cutoff, "CUTOFF")},
        {knob(Res, "RES"), knob(Amount, "AMOUNT"), knob(Volume, "VOLUME")},
        {knob(Mix, "MIX"), knob(Level, "LEVEL"), toggle(Phat, "PHAT")}},
     {60, 60, 60}},
    {"PATCH", Side::Dark, 4, {
        {toggle(PatchPrev, "PREVIOUS"), list(Patch, "PATCH"), toggle(PatchNext, "NEXT")},
        {knob(Input, "INPUT"), knob(LowKeep, "LOW KEEP"), knob(Width, "WIDTH")},
        {toggle(DistOn, "DISTORTION"), toggle(FilterOn, "FILTER"), toggle(CompOn, "COMP")},
        {toggle(Randomize, "RANDOMIZE"), none(), toggle(MasterOn, "MASTER")}},
     {44, 60, 38, 38}},
    {"BENT", Side::Board, 3, {
        {knob(Fold, "Fold"), knob(Sputter, "Sputter"), knob(Squeal, "Squeal")},
        {knob(Rattle, "Rattle"), knob(Gravel, "Gravel"), knob(Hum, "Hum")},
        {choice(Order, "Order", "Stock", "Comp 1st", "Filt 1st"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec crushz {&theme, pages, 3, Params, MasterOn, {{-1, Patch}, {MasterOn, -1}}};
KIT_PANEL(crushz)

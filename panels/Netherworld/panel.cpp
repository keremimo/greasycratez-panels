// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Netherworld, GreasyCratez's effect: a dual reverb, dark and world. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Decay, Mix, Dwell, Modify, Tone, PreDelay, DarkProg, Routing, WorldProg, DarkOn, WorldOn, Preset,
             ExpMix, ExpDwell, ExpModify, ExpTone, ExpPD, Bounce, MoTBD, MoTBW, RiseMix, RiseDwell, RiseModify,
             RiseTone, RisePD, Buffer, Trails, Sweep, RampTime, Expression, ExpActive, Width, WetTrim, DryTrim,
             DarkHold, WorldHold, SaveLeft, SaveRight, Alias, BitDrop, Glitch, Starve, Crosstalk, Howl, Chip, Bend,
             Params };

const Theme theme {
    {rgb(196, 200, 204), rgb(164, 168, 174), rgb(28, 34, 40), rgb(58, 64, 70), rgb(24, 112, 160), rgb(255, 255, 255)},
    {rgb(38, 44, 52), rgb(20, 24, 30), rgb(246, 244, 240), rgb(177, 177, 176), rgb(88, 184, 232), rgb(20, 18, 22)},
    {rgb(16, 98, 134), rgb(4, 34, 48), rgb(6, 20, 28), rgb(206, 232, 242), rgb(178, 214, 230), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Smooth, rgb(248, 248, 248), rgb(212, 214, 218), rgb(152, 156, 162), rgb(20, 24, 32), rgb(80, 86, 94)},
    rgb(255, 64, 64),
    &wordmark, rgb(16, 24, 30), rgb(16, 24, 30), Art::Band, rgb(72, 168, 216), rgb(28, 34, 40)};

const Dip dips[16] {
    {ExpMix, "MIX", "Ramp and expression move MIX"},
    {ExpDwell, "DWELL", "Ramp and expression move DWELL"},
    {ExpModify, "MODIFY", "Ramp and expression move MODIFY"},
    {ExpTone, "TONE", "Ramp and expression move TONE"},
    {ExpPD, "PD", "Ramp and expression move PD"},
    {Bounce, "BOUNCE", "On: back and forth. Off: one ramp each time"},
    {MoTBD, "MOTB D", "The DARK switch works while it is held"},
    {MoTBW, "MOTB W", "The WORLD switch works while it is held"},
    {RiseMix, "MIX", "Which way the ramp moves MIX", "FALL", "RISE"},
    {RiseDwell, "DWELL", "Which way the ramp moves DWELL", "FALL", "RISE"},
    {RiseModify, "MODIFY", "Which way the ramp moves MODIFY", "FALL", "RISE"},
    {RiseTone, "TONE", "Which way the ramp moves TONE", "FALL", "RISE"},
    {RisePD, "PD", "Which way the ramp moves PD", "FALL", "RISE"},
    {Buffer, "BUFFER", "The footswitches fade in and out with no click"},
    {Trails, "TRAILS", "The tails go on after bypass"},
    {Sweep, "SWEEP", "Bottom: 0 to the knob. Top: the knob to full", "BOTTOM", "TOP"}};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Decay, "DECAY"), knob(Mix, "MIX"), knob(Dwell, "DWELL")},
        {knob(Modify, "MODIFY"), knob(Tone, "TONE"), knob(PreDelay, "PRE-DELAY")},
        {choice(DarkProg, "DARK PROG", "MOD", "SHIM", "BLACK"), choice(Routing, "ROUTING", "PARA", "D>W", "W>D"), choice(WorldProg, "WORLD PROG", "HALL", "PLATE", "SPRING")},
        {foot(DarkOn, "DARK", true), wordmark_of("NETHERWORLD"), foot(WorldOn, "WORLD", true)}},
     {60, 60, 38, 42}},
    {"HIDDEN", Side::Dark, 4, {
        {knob(RampTime, "RAMP TIME"), knob(Expression, "EXPRESSION"), knob(Width, "WIDTH")},
        {knob(WetTrim, "WET TRIM"), knob(DryTrim, "DRY TRIM"), knob(Level, "LEVEL")},
        {toggle(ExpActive, "EXP ON"), toggle(SaveLeft, "SAVE L"), toggle(SaveRight, "SAVE R")},
        {toggle(DarkHold, "DARK HOLD"), choice(Preset, "PRESET", "L", "LIVE", "R"), toggle(WorldHold, "WORLD HOLD")}},
     {60, 60, 38, 38}},
    {"DIPS", Side::Dips, 0, {}, {}},
    {"BENT", Side::Board, 3, {
        {knob(Alias, "Alias"), knob(BitDrop, "Bit Drop"), knob(Glitch, "Glitch")},
        {knob(Starve, "Starve"), knob(Crosstalk, "Crosstalk"), knob(Howl, "Howl")},
        {choice(Chip, "Chip", "D", "Both", "W"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec netherworld {&theme, pages, 4, Params, DarkOn, {{-1, Decay}, {DarkOn, -1}}, dips, {"EXPRESSION", "CUSTOMIZE"}};
KIT_PANEL(netherworld)

// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Relapse, GreasyCratez's effect: a bucket-brigade delay. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Tone, Mix, Rate, Ramp, Time, Regen, Depth, Expression, Division, Chips, Wave, Sync, Tap, Preset,
             On, Hold, Control, Model, DipMix, DipRate, DipTime, DipRegen, DipDepth, Bounce, Trails, MoToByp, DirMix,
             DirRate, DirTime, DirRegen, DirDepth, TapCtl, TapDiv, Sweep, SaveLeft, SaveRight, ClkDrop, Finger, Leak,
             Pump, Whine, Scream, Bias, Bend, Params };

const Theme theme {
    {rgb(228, 228, 234), rgb(200, 200, 208), rgb(28, 32, 72), rgb(88, 90, 120), rgb(192, 28, 36), rgb(255, 255, 255)},
    {rgb(38, 46, 100), rgb(22, 28, 66), rgb(246, 244, 240), rgb(177, 178, 190), rgb(240, 80, 88), rgb(20, 18, 22)},
    {rgb(124, 50, 18), rgb(44, 16, 6), rgb(28, 10, 4), rgb(240, 216, 200), rgb(236, 204, 186), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 92, 88), rgb(204, 36, 40), rgb(104, 16, 20), rgb(255, 255, 255), rgb(42, 6, 8)},
    rgb(255, 48, 48),
    &wordmark, rgb(244, 244, 248), rgb(244, 244, 248), Art::Band, rgb(40, 48, 104), rgb(192, 28, 36)};

const Dip dips[16] {
    {Sweep, "SWEEP", "Bottom: 0 to the knob. Top: the knob to full", "BOTTOM", "TOP"},
    {TapDiv, "DIVISION", "TAP divisions: 1/4, 1/8., 1/8 or 1/8T, 1/8S, 1/16", "1", "3"},
    {TapCtl, "CONTROL", "What TAP sets: the delay or the ramp time", "DELAY", "RAMP"},
    {DirDepth, "DEPTH", "Which way the ramp moves DEPTH", "RISE", "FALL"},
    {DirRegen, "REGEN", "Which way the ramp moves REGEN", "RISE", "FALL"},
    {DirTime, "TIME", "Which way the ramp moves TIME", "RISE", "FALL"},
    {DirRate, "RATE", "Which way the ramp moves RATE", "RISE", "FALL"},
    {DirMix, "MIX", "Which way the ramp moves MIX", "RISE", "FALL"},
    {MoToByp, "MOTOBYP", "Momentary on the pedal; here the switch latches"},
    {Trails, "TRAILS", "The repeats go on after BYPASS"},
    {Bounce, "BOUNCE", "On: back and forth. Off: one ramp each time"},
    {DipDepth, "DEPTH", "Ramp and expression move DEPTH"},
    {DipRegen, "REGEN", "Ramp and expression move REGEN"},
    {DipTime, "TIME", "Ramp and expression move TIME"},
    {DipRate, "RATE", "Ramp and expression move RATE"},
    {DipMix, "MIX", "Ramp and expression move MIX"}};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Tone, "TONE"), knob(Mix, "MIX"), knob(Rate, "RATE")},
        {knob(Time, "TIME"), knob(Regen, "REGEN"), knob(Depth, "DEPTH")},
        {choice(Division, "DIVISION", "1/4", "1/8.", "1/8"), choice(Chips, "CHIPS", "S", "L", "B"), choice(Wave, "WAVE", "TRI", "SINE", "SQUARE")},
        {foot(Tap, "TAP", false), wordmark_of("RELAPSE"), foot(On, "ON", true)}},
     {60, 60, 38, 42}},
    {"HIDDEN", Side::Dark, 4, {
        {knob(Level, "LEVEL"), knob(Ramp, "RAMP"), knob(Expression, "EXPRESSION")},
        {choice(Model, "MODEL", "BLUE", "RED"), choice(Control, "CONTROL", "RAMP", "EXP"), choice(Sync, "SYNC", "FREE", "MPC")},
        {toggle(Hold, "HOLD"), choice(Preset, "PRESET", "L", "LIVE", "R"), none()},
        {toggle(SaveLeft, "SAVE L"), toggle(SaveRight, "SAVE R"), none()}},
     {60, 38, 38, 38}},
    {"DIPS", Side::Dips, 0, {}, {}},
    {"BENT", Side::Board, 3, {
        {knob(ClkDrop, "Clk Drop"), knob(Finger, "Finger"), knob(Leak, "Leak")},
        {knob(Pump, "Pump"), knob(Whine, "Whine"), knob(Scream, "Scream")},
        {choice(Bias, "Bias", "Low", "Trim", "High"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec relapse {&theme, pages, 4, Params, Tap, {{-1, Time}, {On, -1}}, dips, {"DIRECTION", "ASSIGN"}};
KIT_PANEL(relapse)

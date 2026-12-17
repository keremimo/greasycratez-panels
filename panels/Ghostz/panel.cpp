// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Ghostz, GreasyCratez's effect: a through-zero flanger. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Mix, Zero, Regen, Rate, Width, Shift, TapDiv, ShapeA, ShapeB, Tap, Preset, Engage, Ramp, Spread,
             Damp, Expression, ExpActive, MIDIClock, RampZero, RampRegen, RampRate, RampWidth, RampShift, Bounce,
             Polarity, MoToByp, DirZero, DirRegen, DirRate, DirWidth, DirShift, TapCtl, TapDiv3, Sweep, ClockDiv,
             MIDICh, SaveLeft, SaveRight, Clock, Thumb, Howl, Drift, Whine, DAC, LFOCap, Bend, Params };

const Theme theme {
    {rgb(40, 40, 46), rgb(20, 20, 24), rgb(244, 244, 248), rgb(176, 176, 180), rgb(120, 208, 240), rgb(20, 18, 22)},
    {rgb(44, 40, 56), rgb(26, 23, 34), rgb(246, 244, 240), rgb(178, 176, 178), rgb(120, 208, 240), rgb(20, 18, 22)},
    {rgb(74, 32, 92), rgb(26, 10, 36), rgb(18, 7, 26), rgb(232, 220, 240), rgb(212, 194, 226), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(200, 104, 224), rgb(138, 44, 176), rgb(60, 12, 84), rgb(255, 255, 255), rgb(26, 8, 38)},
    rgb(255, 64, 64),
    &wordmark, rgb(220, 232, 244), rgb(220, 232, 244)};

const Dip dips[16] {
    {RampZero, "ZERO", "Ramp and expression move ZERO"},
    {RampRegen, "REGEN", "Ramp and expression move REGEN"},
    {RampRate, "RATE", "Ramp and expression move RATE"},
    {RampWidth, "WIDTH", "Ramp and expression move WIDTH"},
    {RampShift, "SHIFT", "Ramp and expression move SHIFT"},
    {Bounce, "BOUNCE", "On: back and forth. Off: one ramp each time"},
    {Polarity, "POLARITY", "On: positive, deep. Off: negative, hollow", "NEGATIVE", "POSITIVE"},
    {MoToByp, "MOTOBYP", "Momentary on the pedal; here the switch latches"},
    {DirZero, "ZERO", "Which way the ramp moves ZERO", "RISE", "FALL"},
    {DirRegen, "REGEN", "Which way the ramp moves REGEN", "RISE", "FALL"},
    {DirRate, "RATE", "Which way the ramp moves RATE", "RISE", "FALL"},
    {DirWidth, "WIDTH", "Which way the ramp moves WIDTH", "RISE", "FALL"},
    {DirShift, "SHIFT", "Which way the ramp moves SHIFT", "RISE", "FALL"},
    {TapCtl, "CONTROL", "What TAP sets: the rate or the ramp time", "RATE", "RAMP"},
    {TapDiv3, "DIVISION", "What the TAP DIVIDE switch counts", "1 2 4", "3 6 8"},
    {Sweep, "SWEEP", "Bottom: 0 to the knob. Top: the knob to full", "BOTTOM", "TOP"}};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Mix, "MIX"), knob(Zero, "ZERO"), knob(Regen, "REGEN")},
        {knob(Rate, "RATE"), knob(Width, "WIDTH"), knob(Shift, "SHIFT")},
        {choice(TapDiv, "TAP DIV", "1 / 3", "2 / 6", "4 / 8"), choice(ShapeA, "SHAPE A", "SINE", "TRI", "SQUARE"), choice(ShapeB, "SHAPE B", "SQUARE", "TRI", "SINE")},
        {foot(Tap, "TAP", false), wordmark_of("GHOSTZ"), foot(Engage, "BYPASS", true)}},
     {60, 60, 38, 42}},
    {"HIDDEN", Side::Dark, 4, {
        {knob(Level, "LEVEL"), knob(Ramp, "RAMP"), knob(Spread, "SPREAD")},
        {knob(Damp, "DAMP"), knob(Expression, "EXPRESSION"), list(ClockDiv, "CLOCK DIV")},
        {toggle(ExpActive, "EXP ON"), choice(MIDIClock, "MIDI CLOCK", "IGNORE", "FOLLOW"), choice(Preset, "PRESET", "L", "LIVE", "R")},
        {toggle(SaveLeft, "SAVE L"), toggle(SaveRight, "SAVE R"), knob(MIDICh, "MIDI CH")}},
     {54, 54, 38, 54}},
    {"DIPS", Side::Dips, 0, {}, {}},
    {"BENT", Side::Board, 3, {
        {knob(Clock, "Clock"), knob(Thumb, "Thumb"), knob(Howl, "Howl")},
        {knob(Drift, "Drift"), knob(Whine, "Whine"), knob(DAC, "DAC")},
        {choice(LFOCap, "LFO Cap", "Stock", "Slow", "Audio"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec ghostz {&theme, pages, 4, Params, Tap, {{-1, Rate}, {Engage, -1}}, dips, {"ASSIGN", "DIRECTION"}};
KIT_PANEL(ghostz)

// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Numbat, GreasyCratez's effect: an analog-style phaser. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Volume, Feed, Mix, Rate, Depth, Form, TapDiv, ShapeA, ShapeB, Tap, Preset, Engage, Ramp, Spread, Tone,
             Centre, Expression, ExpActive, Stages, MIDIClock, ClockDiv, RampVolume, RampMix, RampRate, RampDepth,
             RampForm, Bounce, StagesDip, MoToByp, DirVolume, DirMix, DirRate, DirDepth, DirForm, TapCtl, TapDiv3,
             Sweep, MIDICh, SaveLeft, SaveRight, Bias, Drift, Whine, Step, Sag, Crackle, BrainClk, Bend, Params };

const Theme theme {
    {rgb(140, 28, 36), rgb(104, 15, 24), rgb(251, 240, 224), rgb(210, 170, 162), rgb(232, 184, 136), rgb(20, 18, 22)},
    {rgb(52, 40, 42), rgb(30, 22, 24), rgb(246, 244, 240), rgb(180, 176, 174), rgb(240, 160, 80), rgb(20, 18, 22)},
    {rgb(118, 74, 14), rgb(54, 34, 6), rgb(32, 20, 4), rgb(246, 230, 196), rgb(234, 212, 170), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 80, 88), rgb(192, 28, 40), rgb(96, 8, 16), rgb(255, 255, 255), rgb(32, 4, 8)},
    rgb(255, 80, 64),
    &wordmark, rgb(232, 184, 136), rgb(76, 10, 16)};

const Dip dips[16] {
    {RampVolume, "VOLUME", "Ramp and expression move VOLUME"},
    {RampMix, "MIX", "Ramp and expression move MIX"},
    {RampRate, "RATE", "Ramp and expression move RATE"},
    {RampDepth, "DEPTH", "Ramp and expression move DEPTH"},
    {RampForm, "FORM", "Ramp and expression move FORM"},
    {Bounce, "BOUNCE", "On: back and forth. Off: one ramp each time"},
    {StagesDip, "STAGES", "The 1 2 4 switch picks 2, 4 or 6 stages"},
    {MoToByp, "MOTOBYP", "Momentary on the pedal; here the switch latches"},
    {DirVolume, "VOLUME", "Which way the ramp moves VOLUME", "RISE", "FALL"},
    {DirMix, "MIX", "Which way the ramp moves MIX", "RISE", "FALL"},
    {DirRate, "RATE", "Which way the ramp moves RATE", "RISE", "FALL"},
    {DirDepth, "DEPTH", "Which way the ramp moves DEPTH", "RISE", "FALL"},
    {DirForm, "FORM", "Which way the ramp moves FORM", "RISE", "FALL"},
    {TapCtl, "CONTROL", "What TAP sets: the rate or the ramp time", "RATE", "RAMP"},
    {TapDiv3, "DIVISION", "What the TAP DIVIDE switch counts", "1 2 4", "3 6 8"},
    {Sweep, "SWEEP", "Bottom: 0 to the knob. Top: the knob to full", "BOTTOM", "TOP"}};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Feed, "FEED"), knob(Volume, "VOLUME"), knob(Mix, "MIX")},
        {knob(Rate, "RATE"), knob(Depth, "DEPTH"), knob(Form, "FORM")},
        {choice(TapDiv, "TAP DIV", "1 / 3", "2 / 6", "4 / 8"), choice(ShapeA, "SHAPE A", "SINE", "TRI", "SQUARE"), choice(ShapeB, "SHAPE B", "SQUARE", "TRI", "SINE")},
        {foot(Tap, "TAP", false), wordmark_of("NUMBAT"), foot(Engage, "BYPASS", true)}},
     {60, 60, 38, 42}},
    {"HIDDEN", Side::Dark, 2, {
        {knob(Ramp, "RAMP"), knob(Spread, "SPREAD"), knob(Tone, "TONE")},
        {knob(Centre, "CENTRE"), choice(Stages, "STAGES", "2", "4", "6"), none()}},
     {60, 60}},
    {"HOLD", Side::Dark, 3, {
        {knob(Expression, "EXPRESSION"), list(ClockDiv, "CLOCK DIV"), knob(MIDICh, "MIDI CH")},
        {toggle(ExpActive, "EXP ON"), choice(MIDIClock, "MIDI CLOCK", "IGNORE", "FOLLOW"), choice(Preset, "PRESET", "L", "LIVE", "R")},
        {toggle(SaveLeft, "SAVE L"), toggle(SaveRight, "SAVE R"), none()}},
     {60, 38, 38}},
    {"DIPS", Side::Dips, 0, {}, {}},
    {"BENT", Side::Board, 3, {
        {knob(Bias, "Bias"), knob(Drift, "Drift"), knob(Whine, "Whine")},
        {knob(Step, "Step"), knob(Sag, "Sag"), knob(Crackle, "Crackle")},
        {choice(BrainClk, "Brain Clk", "Stock", "Slow", "Audio"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec numbat {&theme, pages, 5, Params, Tap, {{-1, Rate}, {Engage, -1}}, dips, {"ASSIGN", "DIRECTION"}};
KIT_PANEL(numbat)

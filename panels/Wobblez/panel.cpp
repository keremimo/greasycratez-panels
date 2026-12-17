// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Wobblez, GreasyCratez's effect: a standard and harmonic tremolo. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Volume, Drive, Tone, Rate, Depth, Sway, TapDiv, ShapeA, ShapeB, Tap, Preset, Engage, Ramp, Pan, Steps,
             Smooth, Expression, ExpActive, MIDIClock, RampVolume, RampTone, RampRate, RampDepth, RampSway, Bounce,
             Mode, MoToByp, DirVolume, DirTone, DirRate, DirDepth, DirSway, TapCtl, TapDiv3, Sweep, ClockDiv, MIDICh,
             SaveLeft, SaveRight, Lamp, Bias, Bleed, Touch, Tick, Throw, Cap, Bend, Params };

const Theme theme {
    {rgb(76, 68, 60), rgb(50, 44, 38), rgb(244, 240, 228), rgb(186, 181, 171), rgb(208, 224, 152), rgb(20, 18, 22)},
    {rgb(48, 48, 40), rgb(28, 28, 22), rgb(246, 244, 240), rgb(179, 178, 173), rgb(208, 224, 152), rgb(20, 18, 22)},
    {rgb(70, 56, 46), rgb(30, 24, 20), rgb(18, 14, 12), rgb(228, 218, 204), rgb(208, 196, 180), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(200, 200, 204), rgb(140, 140, 146), rgb(56, 56, 60), rgb(255, 255, 255), rgb(16, 16, 16)},
    rgb(255, 64, 64),
    &wordmark, rgb(232, 240, 192), rgb(232, 240, 192)};

const Dip dips[16] {
    {Sweep, "SWEEP", "Bottom: 0 to the knob. Top: the knob to full", "BOTTOM", "TOP"},
    {TapDiv3, "DIVISION", "What the TAP DIVIDE switch counts", "1 2 4", "3 6 8"},
    {TapCtl, "CONTROL", "What TAP sets: the rate or the ramp time", "RATE", "RAMP"},
    {DirSway, "SWAY", "Which way the ramp moves SWAY", "RISE", "FALL"},
    {DirDepth, "DEPTH", "Which way the ramp moves DEPTH", "RISE", "FALL"},
    {DirRate, "RATE", "Which way the ramp moves RATE", "RISE", "FALL"},
    {DirTone, "TONE", "Which way the ramp moves TONE", "RISE", "FALL"},
    {DirVolume, "VOLUME", "Which way the ramp moves VOLUME", "RISE", "FALL"},
    {MoToByp, "MOTOBYP", "Momentary on the pedal; here the switch latches"},
    {Mode, "MODE", "The 1 2 4 switch picks standard, both or harmonic"},
    {Bounce, "BOUNCE", "On: back and forth. Off: one ramp each time"},
    {RampSway, "SWAY", "Ramp and expression move SWAY"},
    {RampDepth, "DEPTH", "Ramp and expression move DEPTH"},
    {RampRate, "RATE", "Ramp and expression move RATE"},
    {RampTone, "TONE", "Ramp and expression move TONE"},
    {RampVolume, "VOLUME", "Ramp and expression move VOLUME"}};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Drive, "DRIVE"), knob(Volume, "VOLUME"), knob(Tone, "TONE")},
        {knob(Rate, "RATE"), knob(Depth, "DEPTH"), knob(Sway, "SWAY")},
        {choice(TapDiv, "TAP DIV", "1 S", "2 B", "4 H"), choice(ShapeA, "SHAPE A", "SINE", "TRI", "SQUARE"), choice(ShapeB, "SHAPE B", "SQUARE", "TRI", "SINE")},
        {foot(Tap, "TAP", false), wordmark_of("WOBBLEZ"), foot(Engage, "BYPASS", true)}},
     {60, 60, 38, 42}},
    {"MOVE", Side::Dark, 4, {
        {knob(Pan, "PAN"), knob(Smooth, "SMOOTH"), knob(Ramp, "RAMP")},
        {list(Steps, "STEPS"), list(ClockDiv, "CLOCK DIV"), knob(Expression, "EXPRESSION")},
        {choice(MIDIClock, "MIDI CLOCK", "IGNORE", "FOLLOW"), toggle(ExpActive, "EXP ON"), choice(Preset, "PRESET", "L", "LIVE", "R")},
        {toggle(SaveLeft, "SAVE L"), toggle(SaveRight, "SAVE R"), knob(MIDICh, "MIDI CH")}},
     {54, 54, 38, 54}},
    {"DIPS", Side::Dips, 0, {}, {}},
    {"BENT", Side::Board, 3, {
        {knob(Lamp, "Lamp"), knob(Bias, "Bias"), knob(Bleed, "Bleed")},
        {knob(Touch, "Touch"), knob(Tick, "Tick"), knob(Throw, "Throw")},
        {choice(Cap, "Cap", "Stock", "Slow", "Audio"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec wobblez {&theme, pages, 4, Params, Tap, {{-1, Rate}, {Engage, -1}}, dips, {"DIRECTION", "ASSIGN"}};
KIT_PANEL(wobblez)

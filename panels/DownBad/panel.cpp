// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// DownBad, GreasyCratez's effect: a wet channel and a micro-looper on one stepped clock. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Volume, Time, ModifyWet, WetMode, WetOn, Mix, Clock, Routing, Preset, Length, ModifyLoop, LoopMode,
             LoopOn, Cross, EQ, Sync, Freeze, Balance, Glue, SpreadSolo, RampSpeed, Fade, Blend, CrossInput, Overdub,
             RampTime, RampModW, RampClock, RampModL, RampLength, Bounce, Sweep, Polarity, Miso, Spread, DryKill,
             Trails, Latch, Half, Smooth, DryGlue, MIDIClock, Ramping, ClkDivWet, ClkDivLoop, Tap, Expression,
             ExpActive, MIDICh, SaveLeft, SaveRight, EQTarget, Hop, Warble, Howl, Bleed, Fry, Hiccup, HopMode, Bend,
             StepRate, Params };

const Theme theme {
    {rgb(224, 48, 76), rgb(184, 28, 56), rgb(255, 255, 255), rgb(255, 255, 255), rgb(76, 10, 28), rgb(255, 255, 255)},
    {rgb(68, 66, 74), rgb(42, 40, 46), rgb(246, 244, 240), rgb(185, 183, 182), rgb(240, 128, 72), rgb(20, 18, 22)},
    {rgb(150, 30, 84), rgb(52, 8, 30), rgb(30, 5, 17), rgb(246, 214, 228), rgb(240, 196, 216), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(74, 72, 78), rgb(44, 42, 48), rgb(14, 12, 16), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 128, 96),
    &wordmark, rgb(255, 255, 255), rgb(140, 20, 40), Art::Dome, rgb(240, 128, 64), rgb(216, 92, 52)};

const Dip dips[16] {
    {RampTime, "TIME", "Ramp and expression move TIME"},
    {RampModW, "MOD W", "Ramp and expression move MOD W"},
    {RampClock, "CLOCK", "Ramp and expression move CLOCK"},
    {RampModL, "MOD L", "Ramp and expression move MOD L"},
    {RampLength, "LENGTH", "Ramp and expression move LENGTH"},
    {Bounce, "BOUNCE", "On: back and forth. Off: one ramp at each switch-on"},
    {Sweep, "SWEEP", "Bottom: 0 to the knob. Top: the knob to full", "BOTTOM", "TOP"},
    {Polarity, "POLARITY", "The ramp's direction", "FWD", "REV"},
    {Miso, "MISO", "Mono in, stereo out"},
    {Spread, "SPREAD", "Stereo: wide spectra, ping-pong, panned notes"},
    {DryKill, "DRY KILL", "No dry signal"},
    {Trails, "TRAILS", "The tails go on after bypass"},
    {Latch, "LATCH", "Saved only: FREEZE and OVERDUB always latch here"},
    {Half, "HALF", "Half the loop buffer"},
    {Smooth, "SMOOTH", "CLOCK moves smoothly, not in steps"},
    {DryGlue, "DRY GLUE", "GLUE works on the dry signal too"}};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Time, "TIME"), knob(Mix, "MIX"), knob(Length, "LENGTH")},
        {knob(ModifyWet, "MODIFY WET"), knob(Clock, "CLOCK"), knob(ModifyLoop, "MODIFY LOOP")},
        {choice(WetMode, "WET MODE", "SOUP", "RELAY", "FLIP"), choice(Routing, "ROUTING", "IN", "IN+LOOP", "LOOP"), choice(LoopMode, "LOOP MODE", "BURST", "RADIO", "MASK")},
        {foot(WetOn, "WET", true), wordmark_of("DOWNBAD"), foot(LoopOn, "LOOP", true)}},
     {60, 60, 38, 42}},
    {"HIDDEN", Side::Dark, 4, {
        {knob(Cross, "CROSS"), knob(Balance, "BALANCE"), knob(Fade, "FADE")},
        {knob(EQ, "EQ"), knob(Glue, "GLUE"), knob(Blend, "BLEND")},
        {choice(Sync, "SYNC", "LOOP>WET", "OFF", "WET>LOOP"), choice(SpreadSolo, "SPREAD SOLO", "WET", "BOTH", "LOOP"), choice(CrossInput, "CROSS INPUT", "WET>LOOP", "INPUT", "LOOP>WET")},
        {knob(Volume, "VOLUME"), knob(RampSpeed, "RAMP SPEED"), none()}},
     {54, 54, 38, 54}},
    {"HOLD", Side::Dark, 3, {
        {toggle(Freeze, "FREEZE"), choice(Preset, "PRESET", "L", "LIVE", "R"), toggle(Overdub, "OVERDUB")},
        {toggle(Tap, "TAP"), toggle(ExpActive, "EXP ON"), choice(Ramping, "RAMPING", "STOP", "RUN")},
        {toggle(SaveLeft, "SAVE L"), toggle(SaveRight, "SAVE R"), none()}},
     {38, 38, 38}},
    {"MIDI", Side::Dark, 3, {
        {knob(Expression, "EXPRESSION"), knob(StepRate, "STEP RATE"), knob(MIDICh, "MIDI CH")},
        {list(ClkDivWet, "CLK DIV WET"), list(ClkDivLoop, "CLK DIV LOOP"), none()},
        {choice(MIDIClock, "MIDI CLOCK", "IGNORE", "FOLLOW"), choice(EQTarget, "EQ TARGET", "WET", "BOTH", "LOOP"), none()}},
     {60, 44, 38}},
    {"DIPS", Side::Dips, 0, {}, {}},
    {"BENT", Side::Board, 3, {
        {knob(Hop, "Hop"), knob(Warble, "Warble"), knob(Howl, "Howl")},
        {knob(Bleed, "Bleed"), knob(Fry, "Fry"), knob(Hiccup, "Hiccup")},
        {choice(HopMode, "Hop Mode", "5ths", "Oct", "Chaos"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec downbad {&theme, pages, 6, Params, WetOn, {{-1, Clock}, {WetOn, -1}}, dips, {"CONTROL", "CUSTOMIZE"}};
KIT_PANEL(downbad)

// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Backspinz, GreasyCratez's effect: a delay with forward, reverse and octave echoes. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Time, Mix, Feedback, Offset, Balance, Filter, ModCtrl, ModType, Sequence, Tap, Engage, Freeze,
             HalfSpeed, Preset, RampWave, ModDepth, SeqRate, ModRate, OctType, SeqSpace, DryKill, Ramp, Expression,
             ExpActive, MPCSync, ClockDiv, RampTime, RampOffset, RampBalance, RampFilter, RampFeed, Bounce, Sweep,
             Polarity, Swap, Miso, Spread, Trails, Latch, FeedType, FadeType, ModTypeAlt, MIDICh, SaveLeft, SaveRight,
             Clock, Rot, Slip, Warp, Sag, Crush, Patch, Bend, Params };

const Theme theme {
    {rgb(246, 242, 234), rgb(230, 224, 212), rgb(28, 26, 28), rgb(95, 92, 90), rgb(200, 47, 56), rgb(255, 255, 255)},
    {rgb(62, 62, 66), rgb(40, 40, 44), rgb(246, 244, 240), rgb(184, 182, 181), rgb(220, 170, 60), rgb(20, 18, 22)},
    {rgb(16, 52, 84), rgb(6, 18, 34), rgb(5, 11, 22), rgb(214, 226, 238), rgb(186, 204, 222), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Smooth, rgb(252, 252, 248), rgb(220, 216, 208), rgb(166, 162, 152), rgb(24, 24, 24), rgb(110, 106, 98)},
    rgb(255, 58, 48),
    &wordmark, rgb(28, 26, 28), rgb(28, 26, 28), Art::Band, rgb(216, 169, 60), rgb(200, 47, 56)};

const Dip dips[16] {
    {RampTime, "TIME", "Ramp and expression move TIME"},
    {RampOffset, "OFFSET", "Ramp and expression move OFFSET"},
    {RampBalance, "BALANCE", "Ramp and expression move BALANCE"},
    {RampFilter, "FILTER", "Ramp and expression move FILTER"},
    {RampFeed, "FEED", "Ramp and expression move FEED"},
    {Bounce, "BOUNCE", "On: back and forth. Off: one ramp each time"},
    {Sweep, "SWEEP", "Bottom: 0 to the knob. Top: the knob to full", "BOTTOM", "TOP"},
    {Polarity, "POLARITY", "The ramp's direction", "FORWARD", "REVERSE"},
    {Swap, "SWAP", "Saved with the preset; does nothing in this plug-in"},
    {Miso, "MISO", "Mono in, stereo out"},
    {Spread, "SPREAD", "A wider stereo picture"},
    {Trails, "TRAILS", "The tails go on after bypass"},
    {Latch, "LATCH", "Saved with the preset; does nothing in this plug-in"},
    {FeedType, "FEED", "On: the octave is added after the loop. Off: inside it"},
    {FadeType, "FADE", "On: the steps switch at once. Off: they fade"},
    {ModTypeAlt, "MOD TYPE", "Other vibrato and tremolo shapes"}};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Time, "TIME"), knob(Mix, "MIX"), knob(Feedback, "FEEDBACK")},
        {knob(Offset, "OFFSET"), knob(Balance, "BALANCE"), knob(Filter, "FILTER")},
        {choice(ModCtrl, "MOD CTRL", "SYNC", "OFF", "FREE"), choice(ModType, "MOD TYPE", "VIB", "TREM", "FREQ"), choice(Sequence, "SEQUENCE", "RUN", "OFF", "ENV")},
        {foot(Tap, "TAP", false), wordmark_of("BACKSPINZ"), foot(Engage, "BYPASS", true)}},
     {60, 60, 38, 42}},
    {"HIDDEN", Side::Dark, 3, {
        {knob(SeqRate, "SEQ RATE"), knob(RampWave, "RAMP WAVE"), knob(Level, "LEVEL")},
        {knob(ModDepth, "MOD DEPTH"), knob(ModRate, "MOD RATE"), knob(Ramp, "RAMP")},
        {choice(OctType, "OCT TYPE", "DOWN", "BOTH", "UP"), choice(SeqSpace, "SEQ SPACE", "REST", "SKIP"), toggle(DryKill, "DRY KILL")}},
     {60, 60, 38}},
    {"HOLD", Side::Dark, 4, {
        {knob(Expression, "EXPRESSION"), list(ClockDiv, "CLOCK DIV"), knob(MIDICh, "MIDI CH")},
        {toggle(ExpActive, "EXP ON"), choice(MPCSync, "SYNC", "FREE", "MPC"), choice(Preset, "PRESET", "L", "LIVE", "R")},
        {toggle(Freeze, "FREEZE"), toggle(HalfSpeed, "HALF SPEED"), none()},
        {toggle(SaveLeft, "SAVE L"), toggle(SaveRight, "SAVE R"), none()}},
     {60, 38, 38, 38}},
    {"DIPS", Side::Dips, 0, {}, {}},
    {"BENT", Side::Board, 3, {
        {knob(Clock, "Clock"), knob(Rot, "Rot"), knob(Slip, "Slip")},
        {knob(Warp, "Warp"), knob(Sag, "Sag"), knob(Crush, "Crush")},
        {choice(Patch, "Patch", "Stock", "Cross", "Invert"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec backspinz {&theme, pages, 5, Params, Tap, {{-1, Time}, {Engage, -1}}, dips, {"RAMP TARGETS", "CUSTOMIZE"}};
KIT_PANEL(backspinz)

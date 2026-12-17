// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Stutterz, GreasyCratez's effect: a glitch and freeze sampler that listens to your playing. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Size, Error, Type, Glitch, Mix, Sustain, Fade, Preset, Octave, Texture, Animate, Freeze,
             GlitchLock, FreezeLock, Sensitivity, ErrorBlend, ErrorRoute, DryKill, Balance, UserFade, SustainRoute,
             DuckDepth, EQ, FxRoute, Trails, RampSize, RampError, RampSustain, RampTexture, RampOctave, Bounce, Sweep,
             Polarity, Miso, Spread, Latch, Sidechain, Duck, Reverse, HalfSpeed, Manual, RampSpeed, Ramping,
             Expression, ExpActive, MIDICh, Sync, Tap, RetrigG, RetrigF, SaveLeft, SaveRight, BitFlip, AddrSkip, Drift,
             Starve, Leak, Hum, RAM, Bend, Params };

const Theme theme {
    {rgb(224, 218, 200), rgb(196, 190, 172), rgb(42, 38, 36), rgb(86, 81, 75), rgb(160, 64, 32), rgb(255, 255, 255)},
    {rgb(90, 82, 78), rgb(58, 52, 50), rgb(246, 244, 240), rgb(191, 187, 184), rgb(240, 176, 144), rgb(20, 18, 22)},
    {rgb(196, 104, 74), rgb(84, 40, 28), rgb(46, 22, 16), rgb(252, 240, 232), rgb(246, 220, 204), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(124, 116, 112), rgb(84, 78, 74), rgb(36, 32, 30), rgb(255, 255, 255), rgb(26, 22, 20)},
    rgb(255, 96, 64),
    &wordmark, rgb(255, 255, 255), rgb(255, 255, 255), Art::Dome, rgb(60, 54, 52), rgb(108, 98, 92)};

const Dip dips[16] {
    {RampSize, "SIZE", "Ramp and expression move SIZE"},
    {RampError, "ERROR", "Ramp and expression move ERROR"},
    {RampSustain, "SUSTAIN", "Ramp and expression move SUSTAIN"},
    {RampTexture, "TEXTURE", "Ramp and expression move TEXTURE"},
    {RampOctave, "OCTAVE", "Ramp and expression move OCTAVE"},
    {Bounce, "BOUNCE", "On: back and forth. Off: one ramp each time"},
    {Sweep, "SWEEP", "Bottom: 0 to the knob. Top: the knob to full", "BOTTOM", "TOP"},
    {Polarity, "POLARITY", "The ramp's direction", "FWD", "REV"},
    {Miso, "MISO", "Mono in, stereo out"},
    {Spread, "SPREAD", "Errors land on one side or the other, and wider"},
    {Latch, "LATCH", "Saved only: the switches always latch here"},
    {Sidechain, "SIDECHAIN", "FREEZE dips whenever GLITCH resets"},
    {Duck, "DUCK", "Both channels dip while you play"},
    {Reverse, "REVERSE", "GLITCH plays backwards"},
    {HalfSpeed, "1/2 SPEED", "GLITCH records at half rate: twice the SIZE"},
    {Manual, "MANUAL", "No dynamics: a footswitch takes the sample"}};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Size, "SIZE"), knob(Mix, "MIX"), knob(Octave, "OCTAVE")},
        {knob(Error, "ERROR"), knob(Sustain, "SUSTAIN"), knob(Texture, "TEXTURE")},
        {choice(Type, "TYPE", "TIME", "COND", "PLAY"), choice(Fade, "FADE", "SLOW", "USER", "FAST"), choice(Animate, "ANIMATE", "VIBRATO", "NONE", "CHORUS")},
        {foot(Glitch, "GLITCH", true), wordmark_of("STUTTERZ"), foot(Freeze, "FREEZE", true)}},
     {60, 60, 38, 42}},
    {"HIDDEN", Side::Dark, 4, {
        {knob(Sensitivity, "SENSITIVITY"), knob(Balance, "BALANCE"), knob(DuckDepth, "DUCK DEPTH")},
        {knob(ErrorBlend, "ERROR BLEND"), knob(UserFade, "USER FADE"), knob(EQ, "EQ")},
        {choice(ErrorRoute, "ERROR ROUTE", "GLITCH", "BOTH", "FREEZE"), choice(SustainRoute, "SUSTAIN ROUTE", "GLITCH", "BOTH", "FREEZE"), choice(FxRoute, "FX ROUTE", "GLITCH", "BOTH", "FREEZE")},
        {knob(Level, "LEVEL"), toggle(DryKill, "DRY KILL"), toggle(Trails, "TRAILS")}},
     {54, 54, 38, 54}},
    {"HOLD", Side::Dark, 4, {
        {toggle(GlitchLock, "GLITCH LOCK"), choice(Preset, "PRESET", "L", "LIVE", "R"), toggle(FreezeLock, "FREEZE LOCK")},
        {toggle(Sync, "SYNC"), toggle(Tap, "TAP"), toggle(ExpActive, "EXP ON")},
        {toggle(RetrigG, "RETRIG G"), toggle(RetrigF, "RETRIG F"), choice(Ramping, "RAMPING", "STOP", "RUN")},
        {toggle(SaveLeft, "SAVE L"), toggle(SaveRight, "SAVE R"), none()}},
     {38, 38, 38, 38}},
    {"MIDI", Side::Dark, 1, {
        {knob(Expression, "EXPRESSION"), knob(RampSpeed, "RAMP SPEED"), knob(MIDICh, "MIDI CH")}},
     {60}},
    {"DIPS", Side::Dips, 0, {}, {}},
    {"BENT", Side::Board, 3, {
        {knob(BitFlip, "Bit Flip"), knob(AddrSkip, "Addr Skip"), knob(Drift, "Drift")},
        {knob(Starve, "Starve"), knob(Leak, "Leak"), knob(Hum, "Hum")},
        {choice(RAM, "RAM", "16 bit", "12 bit", "8 bit"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec stutterz {&theme, pages, 6, Params, Glitch, {{-1, Size}, {Glitch, -1}}, dips, {"CONTROL", "CUSTOMIZE"}};
KIT_PANEL(stutterz)

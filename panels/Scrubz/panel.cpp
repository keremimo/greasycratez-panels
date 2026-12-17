// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Scrubz, GreasyCratez's effect: a two-stage compressor with a moving EQ. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Dynamics, Sensitivity, Wet, Attack, EQ, Dry, Release, Mode, Physics, Aux, Preset, Engage, SagMax,
             GateRelease, GateThresh, SwellIn, UserRelease, EnvBalance, SwellOut, EnvType, ShiftyMode, SpreadRoute,
             Ramp, Expression, ExpActive, SCBus, RampDynamics, RampAttack, RampEQ, RampDry, RampWet, Bounce, Sweep,
             Polarity, MISO, Spread, Latch, Sidechain, NoiseGate, Motion, SwellAux, Dusty, MIDICh, SaveLeft, SaveRight,
             Pump, Bleed, Ripple, Upside, Starve, Hiss, Emphasis, Bend, Params };

const Theme theme {
    {rgb(236, 230, 214), rgb(208, 202, 184), rgb(28, 44, 40), rgb(78, 89, 81), rgb(28, 124, 72), rgb(255, 255, 255)},
    {rgb(46, 48, 52), rgb(26, 28, 30), rgb(246, 244, 240), rgb(179, 178, 176), rgb(80, 208, 128), rgb(20, 18, 22)},
    {rgb(98, 168, 150), rgb(34, 82, 76), rgb(14, 38, 36), rgb(226, 242, 234), rgb(200, 226, 214), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(112, 224, 144), rgb(40, 168, 80), rgb(12, 80, 36), rgb(255, 255, 255), rgb(10, 40, 20)},
    rgb(255, 80, 64),
    &wordmark, rgb(224, 72, 48), rgb(28, 96, 168)};

const Dip dips[16] {
    {Dusty, "DUSTY", "The limiter distorts; SENSITIVITY sets how hard"},
    {SwellAux, "SWELL AUX", "AUX starts one swell for each press"},
    {Motion, "MOTION", "Compression swings: DYNAMICS depth, ATTACK rate"},
    {NoiseGate, "GATE", "A gate on the input; set it on HIDDEN"},
    {Sidechain, "SIDECHAIN", "The compressor listens to the SC BUS"},
    {Latch, "LATCH", "Saved only: the switches always latch here"},
    {Spread, "SPREAD", "Left and right move on their own"},
    {MISO, "MISO", "Mono in, stereo out"},
    {Polarity, "POLARITY", "The ramp's direction", "FORWARD", "REVERSE"},
    {Sweep, "SWEEP", "Bottom: 0 to the knob. Top: the knob to full", "BOTTOM", "TOP"},
    {Bounce, "BOUNCE", "On: back and forth. Off: one ramp each time"},
    {RampWet, "WET", "Ramp and expression move WET"},
    {RampDry, "DRY", "Ramp and expression move DRY"},
    {RampEQ, "EQ", "Ramp and expression move EQ"},
    {RampAttack, "ATTACK", "Ramp and expression move ATTACK"},
    {RampDynamics, "DYNAMICS", "Ramp and expression move DYNAMICS"}};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Dynamics, "DYNAMICS"), knob(Sensitivity, "SENSITIVITY"), knob(Wet, "WET")},
        {knob(Attack, "ATTACK"), knob(EQ, "EQ"), knob(Dry, "DRY")},
        {choice(Release, "RELEASE", "FAST", "USER", "SLOW"), choice(Mode, "MODE", "SHIFTY", "MANUAL", "MOD"), choice(Physics, "PHYSICS", "WOBBLY", "STABLE", "TWITCHY")},
        {foot(Aux, "AUX", true), wordmark_of("SCRUBZ"), foot(Engage, "BYPASS", true)}},
     {60, 60, 38, 42}},
    {"HIDDEN", Side::Dark, 3, {
        {knob(GateRelease, "GATE RELEASE"), knob(GateThresh, "GATE THRESH"), knob(SwellIn, "SWELL IN")},
        {knob(UserRelease, "USER RELEASE"), knob(EnvBalance, "ENV BALANCE"), knob(SwellOut, "SWELL OUT")},
        {choice(EnvType, "ENV TYPE", "ANALOG", "COMBO", "ADAPTIVE"), choice(ShiftyMode, "SHIFTY MODE", "ASR", "ENVELOPE"), choice(SpreadRoute, "SPREAD ROUTE", "EQ", "BOTH", "VOLUME")}},
     {60, 60, 38}},
    {"HOLD", Side::Dark, 4, {
        {knob(Level, "LEVEL"), knob(Ramp, "RAMP"), knob(Expression, "EXPRESSION")},
        {knob(MIDICh, "MIDI CH"), list(SCBus, "SC BUS"), choice(Preset, "PRESET", "L", "LIVE", "R")},
        {toggle(SagMax, "SAG MAX"), toggle(ExpActive, "EXP ON"), none()},
        {toggle(SaveLeft, "SAVE L"), toggle(SaveRight, "SAVE R"), none()}},
     {60, 60, 38, 38}},
    {"DIPS", Side::Dips, 0, {}, {}},
    {"BENT", Side::Board, 3, {
        {knob(Pump, "Pump"), knob(Bleed, "Bleed"), knob(Ripple, "Ripple")},
        {knob(Upside, "Upside"), knob(Starve, "Starve"), knob(Hiss, "Hiss")},
        {choice(Emphasis, "Emphasis", "Stock", "Raw", "Swapped"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec scrubz {&theme, pages, 5, Params, Engage, {{-1, Dynamics}, {Engage, -1}}, dips, {"CUSTOMIZE", "CONTROL"}};
KIT_PANEL(scrubz)

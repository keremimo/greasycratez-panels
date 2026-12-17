// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Murmur FX, GreasyCratez's effect: a granular effect on the last ten seconds. Colours and order from its own skin.
#include "../../kit/panel.h"
using namespace kit;
namespace {
enum : int { Level, Mix, Feedback, Position, Size, Density, Spray, Scan, TimeJitter, Pitch, PitchSpray, SprayScale,
             Reverse, PanSpray, GainSpray, Freeze, Sync, Duck, Width, Sides, Tilt, Curve, FilterType, Cutoff,
             Resonance, Drift, DelayTime, DelaySync, DelayFdbk, DelayTone, DelayMix, PingPong, RoomSize, ReverbDecay,
             Damping, ReverbMix, PreDelay, KillDry, Strip, Ribbon, RibbonY, PadMode, StripTo, StripDepth, StripSpring,
             FlockLag, BowRelease, RibbonTo, RibbonDepth, RibbonSpring, PitchSnap, TouchStrip, RibbonStrip, CloudPad,
             OpenList, Params };

const Theme theme {
    {rgb(34, 28, 72), rgb(18, 15, 42), rgb(236, 235, 250), rgb(169, 167, 188), rgb(120, 224, 208), rgb(20, 18, 22)},
    {rgb(28, 24, 56), rgb(14, 12, 32), rgb(246, 244, 240), rgb(174, 172, 177), rgb(120, 224, 208), rgb(20, 18, 22)},
    {},
    {Cap::Smooth, rgb(58, 52, 104), rgb(34, 30, 68), rgb(12, 10, 28), rgb(120, 224, 208), rgb(80, 72, 160)},
    rgb(120, 224, 208)};

const Page pages[] {
    {"GRAINS", Side::Face, 3, {
        {knob(Position, "POSITION"), knob(Size, "SIZE"), knob(Density, "DENSITY")},
        {knob(Spray, "SPRAY"), knob(Scan, "SCAN"), knob(TimeJitter, "TIME JITTER")},
        {toggle(Freeze, "FREEZE"), toggle(Sync, "SYNC"), none()}},
     {60, 60, 38}},
    {"PITCH", Side::Face, 2, {
        {knob(Pitch, "PITCH"), knob(PitchSpray, "PITCH SPRAY"), list(SprayScale, "SPRAY SCALE")},
        {knob(Reverse, "REVERSE"), knob(PanSpray, "PAN SPRAY"), knob(GainSpray, "GAIN SPRAY")}},
     {60, 60}},
    {"MIX", Side::Face, 2, {
        {knob(Mix, "MIX"), knob(Feedback, "FEEDBACK"), knob(Level, "LEVEL")},
        {knob(Duck, "DUCK"), knob(Width, "WIDTH"), toggle(KillDry, "KILL DRY")}},
     {60, 60}},
    {"SHAPE", Side::Dark, 3, {
        {knob(Sides, "SIDES"), knob(Tilt, "TILT"), knob(Curve, "CURVE")},
        {knob(Cutoff, "CUTOFF"), knob(Resonance, "RESONANCE"), knob(Drift, "DRIFT")},
        {list(FilterType, "FILTER TYPE"), none(), none()}},
     {60, 60, 44}},
    {"DELAY", Side::Dark, 2, {
        {knob(DelayTime, "DELAY TIME"), knob(DelayFdbk, "DELAY FDBK"), knob(DelayTone, "DELAY TONE")},
        {knob(DelayMix, "DELAY MIX"), toggle(DelaySync, "DELAY SYNC"), toggle(PingPong, "PING PONG")}},
     {60, 60}},
    {"REVERB", Side::Dark, 2, {
        {knob(RoomSize, "ROOM SIZE"), knob(ReverbDecay, "REVERB DECAY"), knob(Damping, "DAMPING")},
        {knob(ReverbMix, "REVERB MIX"), knob(PreDelay, "PRE-DELAY"), none()}},
     {60, 60}},
    {"TOUCH", Side::Dark, 3, {
        {knob(Strip, "STRIP"), knob(StripDepth, "STRIP DEPTH"), knob(FlockLag, "FLOCK LAG")},
        {list(StripTo, "STRIP TO"), choice(PitchSnap, "PITCH SNAP", "OFF", "SEMITONES", "SCALE"), toggle(StripSpring, "STRIP SPRING")},
        {toggle(TouchStrip, "TOUCH STRIP"), toggle(CloudPad, "CLOUD PAD"), none()}},
     {60, 44, 38}},
};
} // namespace
constexpr Spec murmurfx {&theme, pages, 7, Params, Freeze, {{-1, Position}, {Freeze, -1}}};
KIT_PANEL(murmurfx)

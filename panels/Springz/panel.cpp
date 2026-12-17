// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Springz, GreasyCratez's effect: a modelled spring reverb. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Output, Mix, Decay, Tension, Drip, Shake, TankType, Coupling, Bright, Input, Dwell, Tone, Width, SoftClip,
             Duck, Hold, FltRoute, FltBlend, FltMid, Cutoff, Resonance, FltStereo, AMSource, AMTarget, AMDepth,
             LFOTime, LFORate, LFOWave, EnvSource, EnvMode, Threshold, Attack, Release, M1Source, M1Target, M1Depth,
             M2Source, M2Target, M2Depth, M3Source, M3Target, M3Depth, Kick, Rattle, Finger, Pull, Howl, Scrape, Pulse,
             Bend, Params };

const Theme theme {
    {rgb(236, 226, 200), rgb(212, 200, 168), rgb(58, 32, 20), rgb(101, 79, 63), rgb(168, 44, 28), rgb(255, 255, 255)},
    {rgb(64, 40, 28), rgb(38, 22, 14), rgb(246, 244, 240), rgb(184, 176, 170), rgb(240, 168, 72), rgb(20, 18, 22)},
    {rgb(98, 82, 140), rgb(36, 28, 54), rgb(22, 17, 34), rgb(228, 220, 244), rgb(212, 202, 236), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Smooth, rgb(244, 236, 216), rgb(212, 200, 168), rgb(148, 136, 102), rgb(36, 24, 16), rgb(92, 64, 40)},
    rgb(255, 176, 64),
    &wordmark, rgb(58, 32, 20), rgb(58, 32, 20), Art::Lines, rgb(58, 32, 20), rgb(192, 52, 32)};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Dwell, "DWELL"), knob(Mix, "MIX"), knob(Tension, "TENSION")},
        {knob(Tone, "TONE"), knob(Decay, "DECAY"), knob(Drip, "DRIP")},
        {knob(Shake, "SHAKE"), list(TankType, "TANK TYPE"), knob(Coupling, "COUPLING")},
        {foot(Bright, "BRIGHT", true), wordmark_of("SPRINGZ"), foot(Hold, "HOLD", true)}},
     {54, 54, 54, 38}},
    {"TANK", Side::Dark, 2, {
        {knob(Input, "INPUT"), knob(Duck, "DUCK"), knob(Width, "WIDTH")},
        {knob(Output, "OUTPUT"), toggle(SoftClip, "SOFT CLIP"), none()}},
     {60, 60}},
    {"FILTER", Side::Dark, 3, {
        {knob(Cutoff, "CUTOFF"), knob(Resonance, "RESONANCE"), knob(FltBlend, "FLT BLEND")},
        {knob(FltStereo, "FLT STEREO"), choice(FltRoute, "FLT ROUTE", "PRE", "POST"), choice(FltMid, "FLT MID", "NOTCH", "BP")},
        {knob(AMDepth, "AM DEPTH"), choice(AMSource, "AM SOURCE", "OFF", "LFO", "ENV"), choice(AMTarget, "AM TARGET", "INPUT", "OUTPUT")}},
     {60, 60, 60}},
    {"LFO ENV", Side::Dark, 3, {
        {knob(LFORate, "LFO RATE"), list(LFOTime, "LFO TIME"), list(LFOWave, "LFO WAVE")},
        {knob(Attack, "ATTACK"), knob(Release, "RELEASE"), knob(Threshold, "THRESHOLD")},
        {choice(EnvSource, "ENV SOURCE", "IN", "OUT"), list(EnvMode, "ENV MODE"), none()}},
     {60, 60, 44}},
    {"MATRIX", Side::Dark, 3, {
        {knob(M1Depth, "M1 DEPTH"), choice(M1Source, "M1 SOURCE", "OFF", "LFO", "ENV"), list(M1Target, "M1 TARGET")},
        {knob(M2Depth, "M2 DEPTH"), choice(M2Source, "M2 SOURCE", "OFF", "LFO", "ENV"), list(M2Target, "M2 TARGET")},
        {knob(M3Depth, "M3 DEPTH"), choice(M3Source, "M3 SOURCE", "OFF", "LFO", "ENV"), list(M3Target, "M3 TARGET")}},
     {60, 60, 60}},
    {"BENT", Side::Board, 3, {
        {knob(Kick, "Kick"), knob(Rattle, "Rattle"), knob(Finger, "Finger")},
        {knob(Pull, "Pull"), knob(Howl, "Howl"), knob(Scrape, "Scrape")},
        {choice(Pulse, "Pulse", "1/4", "1/8", "1/16"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec springz {&theme, pages, 6, Params, Bright, {{-1, Decay}, {Hold, -1}}};
KIT_PANEL(springz)

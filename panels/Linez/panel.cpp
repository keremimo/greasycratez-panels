// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Linez, GreasyCratez's effect: a telephone line simulator and feedback synth. Colours and order from its own skin.
#include "../../kit/panel.h"
using namespace kit;
namespace {
enum : int { Output, Input, Mix, Limiter, Line, Width, HPQ, LPQ, Feedback, FBLP, Noise, NoiseEnv, Jitter, JitterDeg,
             JitterHz, Shift, ShiftDir, ShiftHz, Leakage, P2ndOn, P2ndDist, P3rdOn, P3rdDist, P3rdPol, Pulses,
             PulseTrig, PulseRate, PulseDiv, PulseLen, PulseVol, Step1, Step2, Step3, Step4, Step5, Step6, Step7,
             Step8, Trip, TripWave, TripDiv, TripSpeed, ModJitter, ModShift, Mod2nd, Mod3rd, ModFB, ModNoise, PhaseHit,
             AmpHit, DropOut, DiodeDrift, Oversample, Stereo, LoopDiv, LoopDelay, AutoHits, Codec, Hum, HumFreq,
             Crosstalk, WetCable, Ring, Dial, Coil, Clatter, Exchange, Bend, Params };

const Theme theme {
    {rgb(216, 156, 52), rgb(184, 124, 28), rgb(26, 20, 10), rgb(50, 37, 14), rgb(140, 32, 20), rgb(255, 255, 255)},
    {rgb(42, 38, 32), rgb(22, 19, 16), rgb(246, 244, 240), rgb(178, 175, 171), rgb(240, 176, 64), rgb(20, 18, 22)},
    {rgb(140, 62, 12), rgb(48, 20, 4), rgb(26, 12, 4), rgb(246, 226, 206), rgb(236, 204, 176), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(56, 54, 47), rgb(32, 30, 26), rgb(10, 9, 8), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 160, 48)};

const Page pages[] {
    {"LINE", Side::Face, 3, {
        {knob(Feedback, "FEEDBACK"), knob(FBLP, "FB LP"), knob(LoopDelay, "LOOP DELAY")},
        {knob(Width, "WIDTH"), knob(HPQ, "HP Q"), knob(LPQ, "LP Q")},
        {list(Line, "LINE"), list(LoopDiv, "LOOP DIV"), toggle(Limiter, "LIMITER")}},
     {60, 60, 44}},
    {"LEVELS", Side::Face, 2, {
        {knob(Input, "INPUT"), knob(Mix, "MIX"), knob(Output, "OUTPUT")},
        {list(Codec, "CODEC"), choice(Oversample, "OVERSAMPLE", "OFF", "2X"), toggle(DiodeDrift, "DIODE DRIFT")}},
     {60, 44}},
    {"SHIFT", Side::Face, 3, {
        {knob(JitterDeg, "JITTER DEG"), knob(JitterHz, "JITTER HZ"), knob(ShiftHz, "SHIFT HZ")},
        {knob(Leakage, "LEAKAGE"), choice(ShiftDir, "SHIFT DIR", "DOWN", "UP"), none()},
        {toggle(Jitter, "JITTER"), toggle(Shift, "SHIFT"), none()}},
     {60, 60, 38}},
    {"DIRT", Side::Face, 4, {
        {knob(P2ndDist, "2ND DIST"), knob(P3rdDist, "3RD DIST"), knob(Noise, "NOISE")},
        {knob(Hum, "HUM"), knob(Stereo, "STEREO"), none()},
        {toggle(P2ndOn, "2ND ON"), toggle(P3rdOn, "3RD ON"), choice(P3rdPol, "3RD POL", "-", "+")},
        {toggle(NoiseEnv, "NOISE ENV"), choice(HumFreq, "HUM FREQ", "50 HZ", "60 HZ"), none()}},
     {60, 60, 38, 38}},
    {"PULSE", Side::Dark, 2, {
        {knob(PulseRate, "PULSE RATE"), knob(PulseLen, "PULSE LEN"), knob(PulseVol, "PULSE VOL")},
        {list(PulseDiv, "PULSE DIV"), choice(PulseTrig, "PULSE TRIG", "FREE", "SYNC"), toggle(Pulses, "PULSES")}},
     {60, 44}},
    {"STEPS", Side::Dark, 3, {
        {toggle(Step1, "STEP 1"), toggle(Step2, "STEP 2"), toggle(Step3, "STEP 3")},
        {toggle(Step4, "STEP 4"), toggle(Step5, "STEP 5"), toggle(Step6, "STEP 6")},
        {toggle(Step7, "STEP 7"), toggle(Step8, "STEP 8"), none()}},
     {38, 38, 38}},
    {"TRIP", Side::Dark, 3, {
        {knob(TripSpeed, "TRIP SPEED"), knob(AutoHits, "AUTO HITS"), none()},
        {list(TripWave, "TRIP WAVE"), list(TripDiv, "TRIP DIV"), toggle(Trip, "TRIP")},
        {toggle(PhaseHit, "PHASE HIT"), toggle(AmpHit, "AMP HIT"), toggle(DropOut, "DROP OUT")}},
     {60, 44, 38}},
    {"TRIP TO", Side::Dark, 2, {
        {knob(ModJitter, "JITTER"), knob(ModShift, "SHIFT"), knob(Mod2nd, "2ND")},
        {knob(Mod3rd, "3RD"), knob(ModFB, "FEEDBACK"), knob(ModNoise, "NOISE")}},
     {60, 60}},
    {"BENT", Side::Board, 3, {
        {knob(Crosstalk, "Crosstalk"), knob(WetCable, "Wet Cable"), knob(Ring, "Ring")},
        {knob(Dial, "Dial"), knob(Coil, "Coil"), knob(Clatter, "Clatter")},
        {choice(Exchange, "Exchange", "Step", "Xbar", "Digi"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec linez {&theme, pages, 9, Params, Trip, {{-1, Feedback}, {Trip, -1}}};
KIT_PANEL(linez)

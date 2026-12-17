// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// DualBank, GreasyCratez's effect: a dual resonant filter bank with envelopes, an LFO and a patch bay. Colours and order from its own skin.
#include "../../kit/panel.h"
using namespace kit;
namespace {
enum : int { Volume, Input, HiEQ, Sense, BypToEff, Effect, Channels, Limiter, Freq1, Reso1, LBH1, Corr1, Freq2, Reso2,
             LBH2, Corr2, ParToSer, Harmonics, Track, Transpose, Attack, Decay, Sustain, Release, ADSRMode, ADSRToF1,
             ADSRToF2, ADSRSpeed, ARAttack, ARRelease, ARSpeed, VCA, LFOSpeed, LFODepth, LFOMode, LFOSync, FM, AM,
             FMIn, AMIn, ADSRTrig, ARTrig, BlkADSR, BlkAR, ClkTrig, ClkDiv, Gate, ManGate, Feedback, FBPath, FBTone,
             Noise, Engine, ClkRatio, ClkFeed, Suppress, F1Trim, F2Trim, Reso1Max, Reso2Max, Asymmetry, Headroom,
             Drift, Hiss, ClkSkew, Touch, Loop, Chaos, Leak, XFM, Rail, Bend, Params };

const Theme theme {
    {rgb(200, 202, 204), rgb(176, 178, 180), rgb(22, 22, 24), rgb(75, 76, 78), rgb(31, 108, 148), rgb(255, 255, 255)},
    {rgb(42, 44, 48), rgb(22, 24, 26), rgb(246, 244, 240), rgb(178, 177, 175), rgb(120, 196, 236), rgb(20, 18, 22)},
    {rgb(118, 22, 22), rgb(44, 8, 8), rgb(26, 6, 6), rgb(236, 206, 200), rgb(232, 192, 186), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(58, 58, 60), rgb(34, 34, 36), rgb(10, 10, 12), rgb(255, 255, 255), rgb(120, 184, 216)},
    rgb(255, 64, 48)};

const Page pages[] {
    {"FILTERS", Side::Face, 3, {
        {knob(Freq1, "FREQ 1"), knob(Reso1, "RESO 1"), knob(LBH1, "L-B-H 1")},
        {knob(Freq2, "FREQ 2"), knob(Reso2, "RESO 2"), knob(LBH2, "L-B-H 2")},
        {knob(Corr1, "CORR 1"), knob(Corr2, "CORR 2"), list(Harmonics, "HARMONICS")}},
     {60, 60, 60}},
    {"INPUT", Side::Face, 3, {
        {knob(Input, "INPUT"), knob(ParToSer, "PAR<>SER"), knob(FM, "FM")},
        {knob(Volume, "VOLUME"), knob(BypToEff, "BYP<>EFF"), knob(AM, "AM")},
        {knob(Feedback, "FEEDBACK"), choice(Transpose, "TRANSPOSE", "OFF", "+5TH", "+OCT"), choice(Track, "TRACK", "OFF", "TRACK", "LOW")}},
     {60, 60, 60}},
    {"SWITCHES", Side::Face, 2, {
        {toggle(Effect, "EFFECT"), toggle(Limiter, "LIMITER"), none()},
        {choice(HiEQ, "HI EQ", "BOOST", "FLAT", "CUT"), choice(Sense, "SENSE", "SENSI", "NORMAL", "LIMIT"), choice(Channels, "CHANNELS", "MONO", "STEREO", "SPLIT")}},
     {38, 38}},
    {"ADSR", Side::Dark, 3, {
        {knob(Attack, "ATTACK"), knob(Decay, "DECAY"), knob(Sustain, "SUSTAIN")},
        {knob(Release, "RELEASE"), knob(ADSRToF1, "ADSR>F1"), knob(ADSRToF2, "ADSR>F2")},
        {choice(ADSRMode, "ADSR MODE", "ADSR", "FOLLOW"), choice(VCA, "VCA", "OPEN", "AR GATE"), toggle(ManGate, "MAN GATE")}},
     {60, 60, 38}},
    {"AR LFO", Side::Dark, 3, {
        {knob(ARAttack, "AR ATTACK"), knob(ARRelease, "AR RELEASE"), knob(ARSpeed, "AR SPEED")},
        {knob(LFOSpeed, "LFO SPEED"), knob(LFODepth, "LFO DEPTH"), knob(ADSRSpeed, "ADSR SPEED")},
        {list(LFOSync, "LFO SYNC"), choice(LFOMode, "LFO MODE", "NORMAL", "SAW", "AR TRIG"), none()}},
     {60, 60, 44}},
    {"PATCH", Side::Dark, 4, {
        {list(ADSRTrig, "ADSR TRIG"), list(ARTrig, "AR TRIG"), list(ClkTrig, "CLK TRIG")},
        {list(FMIn, "FM IN"), list(AMIn, "AM IN"), list(ClkDiv, "CLK DIV")},
        {knob(FBTone, "FB TONE"), knob(Noise, "NOISE"), knob(Gate, "GATE")},
        {choice(FBPath, "FB PATH", "INPUT", "FM"), toggle(BlkADSR, "BLK ADSR"), toggle(BlkAR, "BLK AR")}},
     {44, 44, 60, 38}},
    {"CALIB", Side::Dark, 3, {
        {knob(ClkFeed, "CLK FEED"), knob(Suppress, "SUPPRESS"), knob(Hiss, "HISS")},
        {knob(F1Trim, "F1 TRIM"), knob(F2Trim, "F2 TRIM"), knob(Drift, "DRIFT")},
        {choice(Engine, "ENGINE", "REFERENCE", "HARDWARE"), choice(ClkRatio, "CLK RATIO", "100:1", "50:1"), none()}},
     {60, 60, 38}},
    {"TRIM", Side::Dark, 2, {
        {knob(Reso1Max, "RESO1 MAX"), knob(Reso2Max, "RESO2 MAX"), knob(Asymmetry, "ASYMMETRY")},
        {knob(Headroom, "HEADROOM"), none(), none()}},
     {60, 60}},
    {"BENT", Side::Board, 3, {
        {knob(ClkSkew, "Clk Skew"), knob(Touch, "Touch"), knob(Loop, "Loop")},
        {knob(Chaos, "Chaos"), knob(Leak, "Leak"), knob(XFM, "X-FM")},
        {choice(Rail, "Rail", "15V", "9V", "Starve"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec dualbank {&theme, pages, 9, Params, Effect, {{-1, Freq1}, {Effect, -1}}};
KIT_PANEL(dualbank)

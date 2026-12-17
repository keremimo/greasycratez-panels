// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// QuadBank, GreasyCratez's effect: four dual filter banks with their own envelopes and LFOs. Colours and order from its own skin.
#include "../../kit/panel.h"
using namespace kit;
namespace {
enum : int { Volume, Sweep, Spread, Resonance, Drive, Routing, Width, BypToEff, Effect, Limiter, ClkDiv, Gate, FBTone,
             Noise, FBPath, Engine, ClkRatio, ClkFeed, Suppress, Reso1Max, Reso2Max, Asymmetry, Headroom, Drift, Hiss,
             B1Freq1, B1Reso1, B1LBH1, B1Corr1, B1Freq2, B1Reso2, B1LBH2, B1Corr2, B1Input, B1ParToSer, B1Harmonics,
             B1FM, B1Level, B1Pan, B1AM, B1Feedback, B1On, B1HiEQ, B1Sense, B1Track, B1Transpose, B1Plus1Oct, B1Attack,
             B1Decay, B1Sustain, B1Release, B1ADSRToF1, B1ADSRToF2, B1ARAttack, B1ARRelease, B1LFOSpeed, B1LFODepth,
             B1LFOSync, B1LFOMode, B1ADSRMode, B1VCA, B1Slow, B1ClkTrig, B1ManGate, B1ADSRTrig, B1ARTrig, B1FMIn,
             B1AMIn, B2Freq1, B2Reso1, B2LBH1, B2Corr1, B2Freq2, B2Reso2, B2LBH2, B2Corr2, B2Input, B2ParToSer,
             B2Harmonics, B2FM, B2Level, B2Pan, B2AM, B2Feedback, B2On, B2HiEQ, B2Sense, B2Track, B2Transpose,
             B2Plus1Oct, B2Attack, B2Decay, B2Sustain, B2Release, B2ADSRToF1, B2ADSRToF2, B2ARAttack, B2ARRelease,
             B2LFOSpeed, B2LFODepth, B2LFOSync, B2LFOMode, B2ADSRMode, B2VCA, B2Slow, B2ClkTrig, B2ManGate, B2ADSRTrig,
             B2ARTrig, B2FMIn, B2AMIn, B3Freq1, B3Reso1, B3LBH1, B3Corr1, B3Freq2, B3Reso2, B3LBH2, B3Corr2, B3Input,
             B3ParToSer, B3Harmonics, B3FM, B3Level, B3Pan, B3AM, B3Feedback, B3On, B3HiEQ, B3Sense, B3Track,
             B3Transpose, B3Plus1Oct, B3Attack, B3Decay, B3Sustain, B3Release, B3ADSRToF1, B3ADSRToF2, B3ARAttack,
             B3ARRelease, B3LFOSpeed, B3LFODepth, B3LFOSync, B3LFOMode, B3ADSRMode, B3VCA, B3Slow, B3ClkTrig,
             B3ManGate, B3ADSRTrig, B3ARTrig, B3FMIn, B3AMIn, B4Freq1, B4Reso1, B4LBH1, B4Corr1, B4Freq2, B4Reso2,
             B4LBH2, B4Corr2, B4Input, B4ParToSer, B4Harmonics, B4FM, B4Level, B4Pan, B4AM, B4Feedback, B4On, B4HiEQ,
             B4Sense, B4Track, B4Transpose, B4Plus1Oct, B4Attack, B4Decay, B4Sustain, B4Release, B4ADSRToF1,
             B4ADSRToF2, B4ARAttack, B4ARRelease, B4LFOSpeed, B4LFODepth, B4LFOSync, B4LFOMode, B4ADSRMode, B4VCA,
             B4Slow, B4ClkTrig, B4ManGate, B4ADSRTrig, B4ARTrig, B4FMIn, B4AMIn, ClkSkew, Touch, Loop, Chaos, Leak,
             XFM, Rail, Bend, Params };

const Theme theme {
    {rgb(200, 202, 204), rgb(172, 174, 176), rgb(22, 22, 24), rgb(65, 65, 67), rgb(31, 108, 148), rgb(255, 255, 255)},
    {rgb(38, 48, 62), rgb(19, 26, 36), rgb(246, 244, 240), rgb(176, 178, 179), rgb(120, 196, 236), rgb(20, 18, 22)},
    {rgb(18, 74, 156), rgb(8, 30, 70), rgb(6, 16, 38), rgb(210, 224, 246), rgb(186, 206, 238), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(58, 58, 60), rgb(34, 34, 36), rgb(10, 10, 12), rgb(255, 255, 255), rgb(120, 184, 216)},
    rgb(255, 64, 48)};

const Page pages[] {
    {"MASTER", Side::Face, 4, {
        {knob(Sweep, "SWEEP"), knob(Spread, "SPREAD"), knob(Resonance, "RESONANCE")},
        {knob(Drive, "DRIVE"), knob(Width, "WIDTH"), knob(BypToEff, "BYP<>EFF")},
        {knob(Volume, "VOLUME"), list(Routing, "ROUTING"), none()},
        {toggle(Effect, "EFFECT"), toggle(Limiter, "LIMITER"), none()}},
     {54, 54, 54, 38}},
    {"BANK 1", Side::Face, 3, {
        {knob(B1Freq1, "FREQ 1"), knob(B1Reso1, "RESO 1"), knob(B1LBH1, "L-B-H 1")},
        {knob(B1Freq2, "FREQ 2"), knob(B1Reso2, "RESO 2"), knob(B1LBH2, "L-B-H 2")},
        {knob(B1Corr1, "CORR 1"), knob(B1Corr2, "CORR 2"), list(B1Harmonics, "HARMONICS")}},
     {60, 60, 60}, B1On},
    {"MIX 1", Side::Face, 4, {
        {knob(B1Input, "INPUT"), knob(B1ParToSer, "PAR<>SER"), knob(B1Level, "LEVEL")},
        {knob(B1Pan, "PAN"), knob(B1FM, "FM"), knob(B1AM, "AM")},
        {knob(B1Feedback, "FEEDBACK"), toggle(B1On, "ON"), toggle(B1Plus1Oct, "+1 OCT")},
        {choice(B1HiEQ, "HI EQ", "BOOST", "FLAT", "CUT"), choice(B1Sense, "SENSE", "SENSI", "NORMAL", "LIMIT"), choice(B1Track, "TRACK", "OFF", "TRACK", "LOW")}},
     {54, 54, 54, 38}, B1On},
    {"ENV 1", Side::Dark, 4, {
        {knob(B1Attack, "ATTACK"), knob(B1Decay, "DECAY"), knob(B1Sustain, "SUSTAIN")},
        {knob(B1Release, "RELEASE"), knob(B1ADSRToF1, "ADSR>F1"), knob(B1ADSRToF2, "ADSR>F2")},
        {choice(B1ADSRMode, "ADSR MODE", "ADSR", "FOLLOW"), choice(B1VCA, "VCA", "OPEN", "AR GATE"), toggle(B1ManGate, "MAN GATE")},
        {choice(B1Transpose, "TRANSPOSE", "OFF", "+5TH", "+OCT"), toggle(B1Slow, "SLOW"), none()}},
     {60, 60, 38, 38}, B1On},
    {"MOD 1", Side::Dark, 4, {
        {knob(B1ARAttack, "AR ATTACK"), knob(B1ARRelease, "AR RELEASE"), knob(B1LFOSpeed, "LFO SPEED")},
        {knob(B1LFODepth, "LFO DEPTH"), list(B1LFOSync, "LFO SYNC"), choice(B1LFOMode, "LFO MODE", "NORMAL", "SAW", "AR TRIG")},
        {list(B1ADSRTrig, "ADSR TRIG"), list(B1ARTrig, "AR TRIG"), list(B1ClkTrig, "CLK TRIG")},
        {list(B1FMIn, "FM IN"), list(B1AMIn, "AM IN"), none()}},
     {56, 56, 44, 44}, B1On},
    {"BANK 2", Side::Face, 3, {
        {knob(B2Freq1, "FREQ 1"), knob(B2Reso1, "RESO 1"), knob(B2LBH1, "L-B-H 1")},
        {knob(B2Freq2, "FREQ 2"), knob(B2Reso2, "RESO 2"), knob(B2LBH2, "L-B-H 2")},
        {knob(B2Corr1, "CORR 1"), knob(B2Corr2, "CORR 2"), list(B2Harmonics, "HARMONICS")}},
     {60, 60, 60}, B2On},
    {"MIX 2", Side::Face, 4, {
        {knob(B2Input, "INPUT"), knob(B2ParToSer, "PAR<>SER"), knob(B2Level, "LEVEL")},
        {knob(B2Pan, "PAN"), knob(B2FM, "FM"), knob(B2AM, "AM")},
        {knob(B2Feedback, "FEEDBACK"), toggle(B2On, "ON"), toggle(B2Plus1Oct, "+1 OCT")},
        {choice(B2HiEQ, "HI EQ", "BOOST", "FLAT", "CUT"), choice(B2Sense, "SENSE", "SENSI", "NORMAL", "LIMIT"), choice(B2Track, "TRACK", "OFF", "TRACK", "LOW")}},
     {54, 54, 54, 38}, B2On},
    {"ENV 2", Side::Dark, 4, {
        {knob(B2Attack, "ATTACK"), knob(B2Decay, "DECAY"), knob(B2Sustain, "SUSTAIN")},
        {knob(B2Release, "RELEASE"), knob(B2ADSRToF1, "ADSR>F1"), knob(B2ADSRToF2, "ADSR>F2")},
        {choice(B2ADSRMode, "ADSR MODE", "ADSR", "FOLLOW"), choice(B2VCA, "VCA", "OPEN", "AR GATE"), toggle(B2ManGate, "MAN GATE")},
        {choice(B2Transpose, "TRANSPOSE", "OFF", "+5TH", "+OCT"), toggle(B2Slow, "SLOW"), none()}},
     {60, 60, 38, 38}, B2On},
    {"MOD 2", Side::Dark, 4, {
        {knob(B2ARAttack, "AR ATTACK"), knob(B2ARRelease, "AR RELEASE"), knob(B2LFOSpeed, "LFO SPEED")},
        {knob(B2LFODepth, "LFO DEPTH"), list(B2LFOSync, "LFO SYNC"), choice(B2LFOMode, "LFO MODE", "NORMAL", "SAW", "AR TRIG")},
        {list(B2ADSRTrig, "ADSR TRIG"), list(B2ARTrig, "AR TRIG"), list(B2ClkTrig, "CLK TRIG")},
        {list(B2FMIn, "FM IN"), list(B2AMIn, "AM IN"), none()}},
     {56, 56, 44, 44}, B2On},
    {"BANK 3", Side::Face, 3, {
        {knob(B3Freq1, "FREQ 1"), knob(B3Reso1, "RESO 1"), knob(B3LBH1, "L-B-H 1")},
        {knob(B3Freq2, "FREQ 2"), knob(B3Reso2, "RESO 2"), knob(B3LBH2, "L-B-H 2")},
        {knob(B3Corr1, "CORR 1"), knob(B3Corr2, "CORR 2"), list(B3Harmonics, "HARMONICS")}},
     {60, 60, 60}, B3On},
    {"MIX 3", Side::Face, 4, {
        {knob(B3Input, "INPUT"), knob(B3ParToSer, "PAR<>SER"), knob(B3Level, "LEVEL")},
        {knob(B3Pan, "PAN"), knob(B3FM, "FM"), knob(B3AM, "AM")},
        {knob(B3Feedback, "FEEDBACK"), toggle(B3On, "ON"), toggle(B3Plus1Oct, "+1 OCT")},
        {choice(B3HiEQ, "HI EQ", "BOOST", "FLAT", "CUT"), choice(B3Sense, "SENSE", "SENSI", "NORMAL", "LIMIT"), choice(B3Track, "TRACK", "OFF", "TRACK", "LOW")}},
     {54, 54, 54, 38}, B3On},
    {"ENV 3", Side::Dark, 4, {
        {knob(B3Attack, "ATTACK"), knob(B3Decay, "DECAY"), knob(B3Sustain, "SUSTAIN")},
        {knob(B3Release, "RELEASE"), knob(B3ADSRToF1, "ADSR>F1"), knob(B3ADSRToF2, "ADSR>F2")},
        {choice(B3ADSRMode, "ADSR MODE", "ADSR", "FOLLOW"), choice(B3VCA, "VCA", "OPEN", "AR GATE"), toggle(B3ManGate, "MAN GATE")},
        {choice(B3Transpose, "TRANSPOSE", "OFF", "+5TH", "+OCT"), toggle(B3Slow, "SLOW"), none()}},
     {60, 60, 38, 38}, B3On},
    {"MOD 3", Side::Dark, 4, {
        {knob(B3ARAttack, "AR ATTACK"), knob(B3ARRelease, "AR RELEASE"), knob(B3LFOSpeed, "LFO SPEED")},
        {knob(B3LFODepth, "LFO DEPTH"), list(B3LFOSync, "LFO SYNC"), choice(B3LFOMode, "LFO MODE", "NORMAL", "SAW", "AR TRIG")},
        {list(B3ADSRTrig, "ADSR TRIG"), list(B3ARTrig, "AR TRIG"), list(B3ClkTrig, "CLK TRIG")},
        {list(B3FMIn, "FM IN"), list(B3AMIn, "AM IN"), none()}},
     {56, 56, 44, 44}, B3On},
    {"BANK 4", Side::Face, 3, {
        {knob(B4Freq1, "FREQ 1"), knob(B4Reso1, "RESO 1"), knob(B4LBH1, "L-B-H 1")},
        {knob(B4Freq2, "FREQ 2"), knob(B4Reso2, "RESO 2"), knob(B4LBH2, "L-B-H 2")},
        {knob(B4Corr1, "CORR 1"), knob(B4Corr2, "CORR 2"), list(B4Harmonics, "HARMONICS")}},
     {60, 60, 60}, B4On},
    {"MIX 4", Side::Face, 4, {
        {knob(B4Input, "INPUT"), knob(B4ParToSer, "PAR<>SER"), knob(B4Level, "LEVEL")},
        {knob(B4Pan, "PAN"), knob(B4FM, "FM"), knob(B4AM, "AM")},
        {knob(B4Feedback, "FEEDBACK"), toggle(B4On, "ON"), toggle(B4Plus1Oct, "+1 OCT")},
        {choice(B4HiEQ, "HI EQ", "BOOST", "FLAT", "CUT"), choice(B4Sense, "SENSE", "SENSI", "NORMAL", "LIMIT"), choice(B4Track, "TRACK", "OFF", "TRACK", "LOW")}},
     {54, 54, 54, 38}, B4On},
    {"ENV 4", Side::Dark, 4, {
        {knob(B4Attack, "ATTACK"), knob(B4Decay, "DECAY"), knob(B4Sustain, "SUSTAIN")},
        {knob(B4Release, "RELEASE"), knob(B4ADSRToF1, "ADSR>F1"), knob(B4ADSRToF2, "ADSR>F2")},
        {choice(B4ADSRMode, "ADSR MODE", "ADSR", "FOLLOW"), choice(B4VCA, "VCA", "OPEN", "AR GATE"), toggle(B4ManGate, "MAN GATE")},
        {choice(B4Transpose, "TRANSPOSE", "OFF", "+5TH", "+OCT"), toggle(B4Slow, "SLOW"), none()}},
     {60, 60, 38, 38}, B4On},
    {"MOD 4", Side::Dark, 4, {
        {knob(B4ARAttack, "AR ATTACK"), knob(B4ARRelease, "AR RELEASE"), knob(B4LFOSpeed, "LFO SPEED")},
        {knob(B4LFODepth, "LFO DEPTH"), list(B4LFOSync, "LFO SYNC"), choice(B4LFOMode, "LFO MODE", "NORMAL", "SAW", "AR TRIG")},
        {list(B4ADSRTrig, "ADSR TRIG"), list(B4ARTrig, "AR TRIG"), list(B4ClkTrig, "CLK TRIG")},
        {list(B4FMIn, "FM IN"), list(B4AMIn, "AM IN"), none()}},
     {56, 56, 44, 44}, B4On},
    {"CLOCK", Side::Dark, 2, {
        {knob(Gate, "GATE"), knob(FBTone, "FB TONE"), knob(Noise, "NOISE")},
        {list(ClkDiv, "CLK DIV"), choice(FBPath, "FB PATH", "INPUT", "FM"), none()}},
     {60, 44}},
    {"CALIB", Side::Dark, 4, {
        {knob(ClkFeed, "CLK FEED"), knob(Suppress, "SUPPRESS"), knob(Drift, "DRIFT")},
        {knob(Reso1Max, "RESO1 MAX"), knob(Reso2Max, "RESO2 MAX"), knob(Hiss, "HISS")},
        {knob(Asymmetry, "ASYMMETRY"), knob(Headroom, "HEADROOM"), none()},
        {choice(Engine, "ENGINE", "REFERENCE", "HARDWARE"), choice(ClkRatio, "CLK RATIO", "100:1", "50:1"), none()}},
     {54, 54, 54, 38}},
    {"BENT", Side::Board, 3, {
        {knob(ClkSkew, "Clk Skew"), knob(Touch, "Touch"), knob(Loop, "Loop")},
        {knob(Chaos, "Chaos"), knob(Leak, "Leak"), knob(XFM, "X-FM")},
        {choice(Rail, "Rail", "15V", "9V", "Starve"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec quadbank {&theme, pages, 20, Params, Effect, {{-1, Sweep}, {Effect, -1}}, nullptr, {"", ""}, 4};
KIT_PANEL(quadbank)

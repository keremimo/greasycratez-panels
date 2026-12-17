// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Quad Dreamz, GreasyCratez's effect: a 1989-style rack: EQ, pitch, delay and reverb at once. Colours and order from its own skin.
#include "../../kit/panel.h"
using namespace kit;
namespace {
enum : int { Output, Input, Bypass, Config, RevType, RevInput1, RevInput2, RevInMix, PreDelay, PreDlyMix, RevDecay,
             Diffusion, Density, LowDecay, HighDecay, RevGate, GateHold, GateRel, GatedLvl, RevChorus, DelayType,
             DlyInput, DlyInMix, LDelay, LFeedback, RDelay, RFeedback, PitchMode, PitchInput, LFOWave, LFOSpeed,
             LFODepth, PitchFdbk, TrigFlange, Detune, RotorSep, Motor, RotorSpeed, HiRotor, LowFreq, LowAmp, LoMidFreq,
             LoMidWidth, LoMidAmp, MidFreq, MidWidth, MidAmp, HiMidFreq, HiMidWidth, HiMidAmp, HighFreq, HighAmp,
             P16Hz, P32Hz, P62Hz, P126Hz, P250Hz, P500Hz, P1KHz, P2KHz, P4KHz, P8KHz, P16KHz, DirectSel, DirectLvl,
             EffectsLvl, EQOut, PitchOut, DelayOut, ReverbOut, PanDepth, PanSpeed, RingShift, RingMix, RingDlMix,
             ResDecay, Res1Tune, Res2Tune, Res3Tune, Res4Tune, Res5Tune, TapMasterFB, Tap1Time, Tap1Vol, Tap1Pan,
             Tap1FB, Tap2Time, Tap2Vol, Tap2Pan, Tap2FB, Tap3Time, Tap3Vol, Tap3Pan, Tap3FB, Tap4Time, Tap4Vol,
             Tap4Pan, Tap4FB, Tap5Time, Tap5Vol, Tap5Pan, Tap5FB, Tap6Time, Tap6Vol, Tap6Pan, Tap6FB, Tap7Time,
             Tap7Vol, Tap7Pan, Tap7FB, Tap8Time, Tap8Vol, Tap8Pan, Tap8FB, Converter, Clock, Bits, Scramble, Leak,
             Drift, Overload, Chip, Bend, Params };

const Theme theme {
    {rgb(44, 48, 56), rgb(24, 26, 32), rgb(236, 244, 224), rgb(171, 178, 166), rgb(168, 200, 140), rgb(20, 18, 22)},
    {rgb(156, 174, 138), rgb(132, 148, 111), rgb(16, 24, 12), rgb(42, 51, 34), rgb(28, 44, 20), rgb(255, 255, 255)},
    {rgb(18, 46, 132), rgb(6, 16, 50), rgb(5, 11, 32), rgb(204, 216, 248), rgb(180, 196, 240), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Smooth, rgb(76, 84, 92), rgb(44, 50, 56), rgb(14, 16, 20), rgb(255, 255, 255), rgb(104, 152, 208)},
    rgb(255, 64, 48)};

const Page pages[] {
    {"QUAD", Side::Face, 3, {
        {knob(Input, "INPUT"), knob(Output, "OUTPUT"), list(RevType, "REV TYPE")},
        {list(Config, "CONFIG"), none(), choice(Converter, "CONVERTER", "16-BIT", "CLEAN")},
        {toggle(Bypass, "BYPASS"), none(), none()}},
     {60, 44, 38}},
    {"LEVELS", Side::Face, 3, {
        {knob(DirectLvl, "DIRECT LVL"), knob(EffectsLvl, "EFFECTS LVL"), knob(EQOut, "EQ OUT")},
        {knob(PitchOut, "PITCH OUT"), knob(DelayOut, "DELAY OUT"), knob(ReverbOut, "REVERB OUT")},
        {list(DirectSel, "DIRECT SEL"), none(), none()}},
     {60, 60, 44}},
    {"REVERB", Side::Dark, 3, {
        {knob(RevDecay, "REV DECAY"), knob(PreDelay, "PRE-DELAY"), knob(PreDlyMix, "PREDLY MIX")},
        {knob(LowDecay, "LOW DECAY"), knob(HighDecay, "HIGH DECAY"), knob(RevInMix, "REV IN MIX")},
        {list(RevInput1, "REV INPUT 1"), choice(RevInput2, "REV INPUT 2", "PITCH OUTPUT", "DELAY OUTPUT"), none()}},
     {60, 60, 44}},
    {"REV GATE", Side::Dark, 3, {
        {knob(Diffusion, "DIFFUSION"), knob(Density, "DENSITY"), knob(GateHold, "GATE HOLD")},
        {knob(GateRel, "GATE REL"), knob(GatedLvl, "GATED LVL"), none()},
        {toggle(RevGate, "REV GATE"), toggle(RevChorus, "REV CHORUS"), none()}},
     {60, 60, 38}},
    {"DELAY", Side::Dark, 3, {
        {knob(LDelay, "L DELAY"), knob(RDelay, "R DELAY"), knob(DlyInMix, "DLY IN MIX")},
        {knob(LFeedback, "L FEEDBACK"), knob(RFeedback, "R FEEDBACK"), knob(TapMasterFB, "TAP MASTER FB")},
        {list(DelayType, "DELAY TYPE"), choice(DlyInput, "DLY INPUT", "PRE-EQ", "POST-EQ"), none()}},
     {60, 60, 44}},
    {"TAP TIME", Side::Dark, 3, {
        {knob(Tap1Time, "TAP1 TIME"), knob(Tap2Time, "TAP2 TIME"), knob(Tap3Time, "TAP3 TIME")},
        {knob(Tap4Time, "TAP4 TIME"), knob(Tap5Time, "TAP5 TIME"), knob(Tap6Time, "TAP6 TIME")},
        {knob(Tap7Time, "TAP7 TIME"), knob(Tap8Time, "TAP8 TIME"), none()}},
     {60, 60, 60}},
    {"TAP LEVEL", Side::Dark, 3, {
        {knob(Tap1Vol, "TAP1 VOL"), knob(Tap2Vol, "TAP2 VOL"), knob(Tap3Vol, "TAP3 VOL")},
        {knob(Tap4Vol, "TAP4 VOL"), knob(Tap5Vol, "TAP5 VOL"), knob(Tap6Vol, "TAP6 VOL")},
        {knob(Tap7Vol, "TAP7 VOL"), knob(Tap8Vol, "TAP8 VOL"), none()}},
     {60, 60, 60}},
    {"TAP PAN", Side::Dark, 3, {
        {knob(Tap1Pan, "TAP1 PAN"), knob(Tap2Pan, "TAP2 PAN"), knob(Tap3Pan, "TAP3 PAN")},
        {knob(Tap4Pan, "TAP4 PAN"), knob(Tap5Pan, "TAP5 PAN"), knob(Tap6Pan, "TAP6 PAN")},
        {knob(Tap7Pan, "TAP7 PAN"), knob(Tap8Pan, "TAP8 PAN"), none()}},
     {60, 60, 60}},
    {"TAP FB", Side::Dark, 3, {
        {knob(Tap1FB, "TAP1 FB"), knob(Tap2FB, "TAP2 FB"), knob(Tap3FB, "TAP3 FB")},
        {knob(Tap4FB, "TAP4 FB"), knob(Tap5FB, "TAP5 FB"), knob(Tap6FB, "TAP6 FB")},
        {knob(Tap7FB, "TAP7 FB"), knob(Tap8FB, "TAP8 FB"), none()}},
     {60, 60, 60}},
    {"PITCH", Side::Dark, 4, {
        {knob(Detune, "DETUNE"), knob(LFOSpeed, "LFO SPEED"), knob(LFODepth, "LFO DEPTH")},
        {knob(PitchFdbk, "PITCH FDBK"), knob(RotorSep, "ROTOR SEP"), knob(HiRotor, "HI ROTOR")},
        {list(PitchMode, "PITCH MODE"), choice(PitchInput, "PITCH INPUT", "PRE-EQ", "POST-EQ"), choice(LFOWave, "LFO WAVE", "TRI", "SQUARE")},
        {toggle(TrigFlange, "TRIG FLANGE"), toggle(Motor, "MOTOR"), choice(RotorSpeed, "ROTOR SPEED", "SLOW", "FAST")}},
     {59, 59, 44, 38}},
    {"RING PAN", Side::Dark, 2, {
        {knob(RingShift, "RING SHIFT"), knob(RingMix, "RING MIX"), knob(RingDlMix, "RING DL MIX")},
        {knob(ResDecay, "RES DECAY"), knob(PanDepth, "PAN DEPTH"), knob(PanSpeed, "PAN SPEED")}},
     {60, 60}},
    {"RESONATOR", Side::Dark, 2, {
        {knob(Res1Tune, "RES 1 TUNE"), knob(Res2Tune, "RES 2 TUNE"), knob(Res3Tune, "RES 3 TUNE")},
        {knob(Res4Tune, "RES 4 TUNE"), knob(Res5Tune, "RES 5 TUNE"), none()}},
     {60, 60}},
    {"PARA LOW", Side::Dark, 3, {
        {knob(LowFreq, "LOW FREQ"), knob(LowAmp, "LOW AMP"), none()},
        {knob(LoMidFreq, "LOMID FREQ"), knob(LoMidWidth, "LOMID WIDTH"), knob(LoMidAmp, "LOMID AMP")},
        {knob(MidFreq, "MID FREQ"), knob(MidWidth, "MID WIDTH"), knob(MidAmp, "MID AMP")}},
     {60, 60, 60}},
    {"PARA HIGH", Side::Dark, 2, {
        {knob(HiMidFreq, "HIMID FREQ"), knob(HiMidWidth, "HIMID WIDTH"), knob(HiMidAmp, "HIMID AMP")},
        {knob(HighFreq, "HIGH FREQ"), knob(HighAmp, "HIGH AMP"), none()}},
     {60, 60}},
    {"GRAPHIC", Side::Dark, 2, {
        {knob(P16Hz, "16HZ"), knob(P32Hz, "32HZ"), knob(P62Hz, "62HZ")},
        {knob(P126Hz, "126HZ"), knob(P250Hz, "250HZ"), knob(P500Hz, "500HZ")}},
     {60, 60}, -1, nullptr, 32, nullptr, false, P16Hz, 11},
    {"GRAPHIC 2", Side::Dark, 2, {
        {knob(P1KHz, "1KHZ"), knob(P2KHz, "2KHZ"), knob(P4KHz, "4KHZ")},
        {knob(P8KHz, "8KHZ"), knob(P16KHz, "16KHZ"), none()}},
     {60, 60}, -1, nullptr, 32, nullptr, false, P16Hz, 11},
    {"BENT", Side::Board, 3, {
        {knob(Clock, "Clock"), knob(Bits, "Bits"), knob(Scramble, "Scramble")},
        {knob(Leak, "Leak"), knob(Drift, "Drift"), knob(Overload, "Overload")},
        {choice(Chip, "Chip", "LO", "HI", "Both"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec quaddreamz {&theme, pages, 17, Params, -1, {{-1, Config}, {-1, -1}}, nullptr, {"", ""}, 4};
KIT_PANEL(quaddreamz)

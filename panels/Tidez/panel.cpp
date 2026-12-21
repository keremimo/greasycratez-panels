// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Tidez, GreasyCratez's effect: a stereo tremolo that flows between two settings. OPTIONS draws two turns of the
// tremolo, left and right, from the plug-in's own shapes (tidez_engine.h tremWave()). Colours and order from its own
// skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Volume, TremShape, TremRate, TremDepth, ExpOut, LFOShape, LFORate, Endpoint, TrigMode, TremSync, LFOSync,
             Engage, Trigger, Tap, A, B, Clear, Preset, PresetKey, Store, Phase, ExpSrc, RateA, DepthA, ExpA, RateB,
             DepthB, ExpB, SaveA, SaveB, Swap, Steps, S1Shape, S1Rate, S1Depth, S1Exp, S2Shape, S2Rate, S2Depth,
             S2Exp, S3Shape, S3Rate, S3Depth, S3Exp, S4Shape, S4Rate, S4Depth, S4Exp, S5Shape, S5Rate, S5Depth, S5Exp,
             S6Shape, S6Rate, S6Depth, S6Exp, S7Shape, S7Rate, S7Depth, S7Exp, S8Shape, S8Rate, S8Depth, S8Exp, Input,
             Type, Smooth, ExpDest, Clock, TapBPM, FlowLamps, StepLamps, BeatLamp, MorphLamps, Xtal, Bleed, BitRot,
             Starve, XFM, Glitch, Core, Bend, Params };

constexpr uint32_t orange = rgb(250, 158, 106), blue = rgb(156, 208, 236);
const Theme theme {
    {rgb(40, 76, 138), rgb(14, 36, 80), rgb(242, 246, 252), rgb(178, 194, 220), orange, rgb(38, 16, 8)},
    {rgb(20, 46, 92), rgb(8, 22, 52), rgb(242, 246, 252), rgb(170, 186, 212), orange, rgb(38, 16, 8)},
    {rgb(24, 56, 124), rgb(10, 26, 66), rgb(5, 11, 30), rgb(208, 222, 246), rgb(172, 192, 224), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Smooth, rgb(252, 252, 252), rgb(228, 230, 234), rgb(152, 158, 170), rgb(30, 44, 76), rgb(96, 124, 176)},
    rgb(255, 74, 40),
    &wordmark, orange, orange};

float wave(int shape, float t) {
    t -= std::floor(t);
    switch (shape) {
    case 0: return t;
    case 1: return 1 - t;
    case 2: return (1 - t) * (1 - t) * (1 - t);
    case 3: return 4 * t * (1 - t);
    case 4: return 0.5f - 0.5f * std::cos(2 * pi * t);
    case 5: return 1 - std::fabs(2 * t - 1);
    case 7: return t < 0.25f ? 1.0f : 0.0f;
    case 8: return float(std::min(3, int(t * 4))) / 3;
    default: return t < 0.5f ? 1.0f : 0.0f; // Square, and Random, which rests on some turns
    }
}
void tremolo(Canvas& g, const Shown& s, const Area& at) {
    const int x = at.x + 8, y = at.y + 2, w = at.w - 16, h = at.h - 5, shape = s.option(TremShape, 10);
    g.rrect(float(x), float(y), float(w), float(h), 5, rgb(4, 11, 28));
    g.rrect(float(x), float(y), float(w), float(h), 5, orange, 1, 1.2f);
    const float depth = s.value[TremDepth], phase = s.plain(Phase, 359) / 360;
    for (int side = 1; side >= 0; --side) {
        float before = 0;
        for (int i = 0; i < w - 8; ++i) {
            const float t = float(i) / float(w - 8) * 2 + (side ? phase : 0), now = float(y + h - 6) - (1 - depth * (1 - wave(shape, t))) * float(h - 12);
            if (i) g.line(float(x + 3 + i), before, float(x + 4 + i), now, side ? 1.6f : 2.2f, side ? blue : orange, side ? 0.8f : 1.0f);
            before = now;
        }
    }
    g.text(x + 6, y + h - small.height - 1, "L", orange, small);
    g.text(x + 16, y + h - small.height - 1, "R", blue, small);
}

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {list(TremShape, "TREM SHAPE"), knob(TremRate, "TREM RATE"), knob(TremDepth, "TREM DEPTH")},
        {list(LFOShape, "LFO SHAPE"), knob(LFORate, "LFO RATE"), knob(ExpOut, "EXP OUT")},
        {list(TrigMode, "TRIGGER MODE"), knob(Volume, "VOLUME"), choice(Endpoint, "ENDPOINT", "LIVE", "A", "B")},
        {foot(Trigger, "TRIGGER", false), wordmark_of("TIDEZ"), foot(Engage, "BYPASS", true)}},
     {56, 56, 56, 46}},
    {"FLOW", Side::Dark, 4, {
        {knob(RateA, "RATE A"), knob(DepthA, "DEPTH A"), knob(ExpA, "EXP A")},
        {knob(RateB, "RATE B"), knob(DepthB, "DEPTH B"), knob(ExpB, "EXP B")},
        {toggle(A, "HEAR A"), toggle(B, "HEAR B"), toggle(Clear, "CLEAR")},
        {toggle(SaveA, "SAVE A"), toggle(SaveB, "SAVE B"), toggle(Swap, "SWAP A/B")}},
     {60, 60, 46, 46}},
    {"SYNC", Side::Dark, 3, {
        {toggle(TremSync, "TREM SYNC"), toggle(LFOSync, "LFO SYNC"), toggle(Tap, "TAP")},
        {choice(Clock, "CLOCK", "MPC", "TAP"), knob(TapBPM, "TAP BPM"), none()},
        {list(Preset, "PRESET"), toggle(PresetKey, "NEXT"), toggle(Store, "STORE")}},
     {54, 62, 56}, Tap},
    {"OPTIONS", Side::Dark, 2, {
        {knob(Phase, "PHASE"), knob(Smooth, "SMOOTH"), choice(Type, "TYPE", "VCA", "OPTO", "HARM")},
        {choice(Input, "INPUT", "STEREO", "MONO"), choice(ExpSrc, "EXP SOURCE", "TREM", "LFO"), list(ExpDest, "EXP DEST")}},
     {62, 56}, -1, tremolo, 92},
    {"SEQ 1-4", Side::Dark, 4, {
        {list(S1Shape, "1 SHAPE"), knob(S1Rate, "1 RATE"), knob(S1Depth, "1 DEPTH")},
        {list(S2Shape, "2 SHAPE"), knob(S2Rate, "2 RATE"), knob(S2Depth, "2 DEPTH")},
        {list(S3Shape, "3 SHAPE"), knob(S3Rate, "3 RATE"), knob(S3Depth, "3 DEPTH")},
        {list(S4Shape, "4 SHAPE"), knob(S4Rate, "4 RATE"), knob(S4Depth, "4 DEPTH")}},
     {55, 55, 55, 55}},
    {"SEQ 5-8", Side::Dark, 4, {
        {list(S5Shape, "5 SHAPE"), knob(S5Rate, "5 RATE"), knob(S5Depth, "5 DEPTH")},
        {list(S6Shape, "6 SHAPE"), knob(S6Rate, "6 RATE"), knob(S6Depth, "6 DEPTH")},
        {list(S7Shape, "7 SHAPE"), knob(S7Rate, "7 RATE"), knob(S7Depth, "7 DEPTH")},
        {list(S8Shape, "8 SHAPE"), knob(S8Rate, "8 RATE"), knob(S8Depth, "8 DEPTH")}},
     {55, 55, 55, 55}},
    {"SEQ EXP", Side::Dark, 3, {
        {knob(S1Exp, "1 EXP"), knob(S2Exp, "2 EXP"), knob(S3Exp, "3 EXP")},
        {knob(S4Exp, "4 EXP"), knob(S5Exp, "5 EXP"), knob(S6Exp, "6 EXP")},
        {knob(S7Exp, "7 EXP"), knob(S8Exp, "8 EXP"), knob(Steps, "STEPS")}},
     {60, 60, 60}},
    {"BENT", Side::Board, 3, {
        {knob(Xtal, "Xtal"), knob(Bleed, "Bleed"), knob(BitRot, "Bit Rot")},
        {knob(Starve, "Starve"), knob(XFM, "X-FM"), knob(Glitch, "Glitch")},
        {choice(Core, "Core", "Stock", "Overclk", "Brownout"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec tidez {&theme, pages, 8, Params, Trigger, {{-1, TremRate}, {Engage, -1}}};
KIT_PANEL(tidez)

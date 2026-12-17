// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Minicosm, GreasyCratez's effect: a granular looper. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Activity, Time, Effect, Tempo, Shape, Repeats, Variation, TimeMode, Filter, Space, FWDREV, PhraseLooper,
             Mix, LoopLevel, Hold, Engage, Expression, LoopSpeed, ExpTarget, Output, ModFreq, ModDepth, PreFX,
             LooperOnly, Resonance, ReverbTime, Burst, Quantize, EffectVolume, FadeTime, LoopReverse, HostSync, Tap,
             RecPlayDub, Stop, Erase, Undo, InputMode, InputLevel, LooperShape, BypassStyle, LooperOrder, Xtal, BitRot,
             Ghost, Loopback, Finger, Starve, RAM, Bend, Params };

const Theme theme {
    {rgb(234, 232, 228), rgb(210, 208, 204), rgb(28, 28, 32), rgb(90, 89, 91), rgb(24, 128, 184), rgb(255, 255, 255)},
    {rgb(30, 32, 36), rgb(14, 16, 18), rgb(246, 244, 240), rgb(174, 174, 172), rgb(72, 192, 240), rgb(20, 18, 22)},
    {rgb(168, 66, 52), rgb(58, 16, 12), rgb(32, 9, 7), rgb(250, 222, 212), rgb(246, 206, 196), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Smooth, rgb(248, 248, 246), rgb(220, 218, 214), rgb(164, 162, 158), rgb(40, 40, 40), rgb(128, 128, 128)},
    rgb(80, 200, 255),
    &wordmark, rgb(28, 28, 32), rgb(28, 28, 32)};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Activity, "ACTIVITY"), knob(Shape, "SHAPE"), knob(Filter, "FILTER")},
        {knob(Repeats, "REPEATS"), knob(Space, "SPACE"), knob(Mix, "MIX")},
        {list(Time, "TIME"), list(Effect, "EFFECT"), list(Variation, "VARIATION")},
        {foot(Tap, "TAP", false), wordmark_of("MINICOSM"), foot(Engage, "ENGAGE", true)}},
     {57, 57, 44, 42}},
    {"SOUND", Side::Dark, 3, {
        {knob(LoopLevel, "LOOP LEVEL"), knob(Output, "OUTPUT"), knob(Resonance, "RESONANCE")},
        {knob(ModFreq, "MOD FREQ"), knob(ModDepth, "MOD DEPTH"), knob(EffectVolume, "EFFECT VOLUME")},
        {list(ReverbTime, "REVERB TIME"), choice(FWDREV, "FWD/REV", "FWD", "REV"), choice(TimeMode, "TIME MODE", "SUBDIV", "TEMPO")}},
     {60, 60, 44}},
    {"MORE", Side::Dark, 2, {
        {knob(Tempo, "TEMPO"), knob(FadeTime, "FADE TIME"), knob(LoopSpeed, "LOOP SPEED")},
        {knob(Expression, "EXPRESSION"), list(ExpTarget, "EXP TARGET"), toggle(HostSync, "HOST SYNC")}},
     {60, 60}},
    {"LOOPER", Side::Dark, 4, {
        {toggle(RecPlayDub, "REC / PLAY"), toggle(Stop, "STOP"), toggle(Erase, "ERASE")},
        {toggle(Undo, "UNDO"), toggle(Burst, "BURST"), toggle(LoopReverse, "LOOP REVERSE")},
        {toggle(PhraseLooper, "PHRASE LOOPER"), toggle(PreFX, "PRE-FX"), toggle(LooperOnly, "LOOPER ONLY")},
        {toggle(Quantize, "QUANTIZE"), toggle(Hold, "HOLD"), none()}},
     {38, 38, 38, 38}},
    {"SHIFT", Side::Dark, 2, {
        {choice(InputMode, "INPUT MODE", "MONO", "STEREO"), choice(InputLevel, "INPUT LEVEL", "INST", "LINE"), choice(BypassStyle, "BYPASS STYLE", "BUFFER", "TRAILS", "TRUE")},
        {choice(LooperOrder, "LOOPER ORDER", "PLAY 1ST", "DUB 1ST"), choice(LooperShape, "LOOPER SHAPE", "IN / OUT", "FADE IN", "FADE OUT"), none()}},
     {38, 38}},
    {"BENT", Side::Board, 3, {
        {knob(Xtal, "Xtal"), knob(BitRot, "Bit Rot"), knob(Ghost, "Ghost")},
        {knob(Loopback, "Loopback"), knob(Finger, "Finger"), knob(Starve, "Starve")},
        {choice(RAM, "RAM", "16 bit", "12 bit", "8 bit"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec minicosm {&theme, pages, 6, Params, Tap, {{-1, Activity}, {Engage, -1}}};
KIT_PANEL(minicosm)

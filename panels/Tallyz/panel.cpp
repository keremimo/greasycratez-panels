// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Tallyz, GreasyCratez's effect: a live sampler and looper. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Mix, Dir1, LenDir2, FbkRandDir3, Mode, Quantize, Record, Engage, Tap, TrigSens, Jump, LFORate,
             LFODepth, Filter, SeqTempo, SeqVar, SeqHeads, Head1, Head2, Head3, Heads, Transcend, Capture, Sync, Beads,
             Carry, Skew, Latch, Dropout, Rattle, Clock, Bend, Params };

const Theme theme {
    {rgb(168, 216, 160), rgb(140, 192, 136), rgb(24, 40, 24), rgb(58, 83, 56), rgb(40, 96, 60), rgb(255, 255, 255)},
    {rgb(52, 80, 60), rgb(32, 52, 38), rgb(246, 244, 240), rgb(181, 187, 179), rgb(240, 208, 80), rgb(20, 18, 22)},
    {rgb(58, 98, 82), rgb(22, 40, 34), rgb(14, 28, 24), rgb(238, 246, 240), rgb(196, 218, 206), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(244, 200, 80), rgb(216, 152, 32), rgb(108, 68, 8), rgb(24, 16, 8), rgb(42, 28, 4)},
    rgb(255, 216, 96),
    &wordmark, rgb(24, 48, 24), rgb(24, 48, 24)};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Mix, "MIX"), knob(Dir1, "DIR 1"), knob(LenDir2, "LEN / DIR 2")},
        {knob(FbkRandDir3, "FBK / RAND / DIR 3"), knob(Level, "LEVEL"), choice(Mode, "MODE", "1 DELAY", "2 SLICER", "3 LOOPER")},
        {list(Quantize, "QUANTIZE"), choice(Heads, "HEADS", "1 HEAD", "2 HEADS", "3 HEADS"), toggle(Record, "RECORD")},
        {foot(Tap, "TAP", false), wordmark_of("TALLYZ"), foot(Engage, "ENGAGE", true)}},
     {57, 57, 44, 42}},
    {"HIDDEN", Side::Dark, 3, {
        {knob(TrigSens, "TRIG SENS"), knob(Jump, "JUMP"), knob(LFORate, "LFO RATE")},
        {knob(LFODepth, "LFO DEPTH"), knob(Filter, "FILTER"), knob(SeqTempo, "SEQ TEMPO")},
        {knob(SeqVar, "SEQ VAR"), knob(SeqHeads, "SEQ HEADS"), none()}},
     {60, 60, 60}},
    {"HEADS", Side::Dark, 2, {
        {knob(Head1, "HEAD 1"), knob(Head2, "HEAD 2"), knob(Head3, "HEAD 3")},
        {choice(Capture, "CAPTURE", "FOOT", "AUTO"), choice(Sync, "SYNC", "FREE", "MPC"), toggle(Transcend, "KEEP")}},
     {60, 38}},
    {"BENT", Side::Board, 3, {
        {knob(Beads, "Beads"), knob(Carry, "Carry"), knob(Skew, "Skew")},
        {knob(Latch, "Latch"), knob(Dropout, "Dropout"), knob(Rattle, "Rattle")},
        {choice(Clock, "Clock", "Full", "Half", "Quarter"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec tallyz {&theme, pages, 4, Params, Tap, {{-1, Mode}, {Engage, -1}}};
KIT_PANEL(tallyz)

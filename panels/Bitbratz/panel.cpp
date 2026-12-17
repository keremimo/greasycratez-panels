// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Bitbratz, GreasyCratez's effect: a bit and sample-rate crusher with a stutter and a six-step sequencer. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, SampleRate, Stutter, Tap, Filter, Sequencer, Bits, SeqMult, SeqType, Engage, Step1, Step2, Step3,
             Step4, Step5, Step6, Hold, Mix, Tempo, Sync, BitFlip, AddrSkip, Drift, Starve, Leak, Hum, RAM, Bend,
             Params };

const Theme theme {
    {rgb(30, 32, 40), rgb(14, 16, 22), rgb(242, 242, 244), rgb(172, 172, 176), rgb(240, 160, 48), rgb(20, 18, 22)},
    {rgb(38, 38, 44), rgb(20, 20, 24), rgb(246, 244, 240), rgb(177, 175, 174), rgb(240, 160, 48), rgb(20, 18, 22)},
    {rgb(148, 188, 38), rgb(48, 66, 10), rgb(22, 32, 6), rgb(246, 252, 226), rgb(222, 238, 170), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(74, 80, 102), rgb(44, 48, 64), rgb(18, 20, 28), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 176, 64),
    &wordmark, rgb(244, 244, 244), rgb(244, 244, 244)};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(SampleRate, "SAMPLE RATE"), knob(Filter, "FILTER"), knob(Bits, "BITS")},
        {knob(Stutter, "STUTTER"), knob(Sequencer, "SEQUENCER"), knob(SeqMult, "SEQ MULT")},
        {choice(SeqType, "SEQ TYPE", "PITCH", "RATE", "FILTER"), toggle(Hold, "HOLD"), none()},
        {foot(Tap, "TAP", false), wordmark_of("BITBRATZ"), foot(Engage, "BYPASS", true)}},
     {60, 60, 38, 42}},
    {"STEPS", Side::Dark, 2, {
        {knob(Step1, "STEP 1"), knob(Step2, "STEP 2"), knob(Step3, "STEP 3")},
        {knob(Step4, "STEP 4"), knob(Step5, "STEP 5"), knob(Step6, "STEP 6")}},
     {60, 60}, -1, nullptr, 32, nullptr, false, Step1, 6},
    {"OURS", Side::Dark, 2, {
        {knob(Mix, "MIX"), knob(Tempo, "TEMPO"), knob(Level, "LEVEL")},
        {toggle(Sync, "SYNC"), none(), none()}},
     {60, 38}},
    {"BENT", Side::Board, 3, {
        {knob(BitFlip, "Bit Flip"), knob(AddrSkip, "Addr Skip"), knob(Drift, "Drift")},
        {knob(Starve, "Starve"), knob(Leak, "Leak"), knob(Hum, "Hum")},
        {choice(RAM, "RAM", "16 bit", "12 bit", "8 bit"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec bitbratz {&theme, pages, 4, Params, Tap, {{-1, SampleRate}, {Engage, -1}}};
KIT_PANEL(bitbratz)

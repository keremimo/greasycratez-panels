// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Rockz, GreasyCratez's effect: a bright amp distortion with a boost. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Vol, Boost, Tone, Drive, BoostOn, Rock, Input, Tight, Speaker, Mix, Sag, Bias, Bright, Scoop, Gate, Nfb,
             Voice, Bend, Params };

const Theme theme {
    {rgb(24, 128, 108), rgb(14, 88, 72), rgb(255, 255, 255), rgb(236, 243, 242), rgb(248, 224, 136), rgb(20, 18, 22)},
    {rgb(58, 48, 36), rgb(32, 26, 18), rgb(246, 244, 240), rgb(182, 178, 172), rgb(232, 192, 96), rgb(20, 18, 22)},
    {rgb(18, 84, 80), rgb(8, 32, 34), rgb(6, 22, 24), rgb(236, 240, 224), rgb(176, 206, 194), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(60, 58, 56), rgb(32, 30, 28), rgb(10, 9, 8), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 64, 64),
    &wordmark, rgb(255, 255, 255), rgb(24, 24, 24), Art::Band, rgb(38, 38, 42), rgb(208, 168, 80)};

const Page pages[] {
    {"PEDAL", Side::Face, 3, {
        {knob(Boost, "BOOST"), knob(Tone, "TONE"), knob(Drive, "DRIVE")},
        {knob(Vol, "VOL"), knob(Input, "INPUT"), knob(Tight, "TIGHT")},
        {foot(BoostOn, "BOOST", true), wordmark_of("ROCKZ"), foot(Rock, "ROCK", true)}},
     {60, 60, 42}},
    {"DECK", Side::Dark, 1, {
        {choice(Speaker, "SPEAKER", "OFF", "BRIGHT", "CLOSED"), knob(Mix, "MIX"), none()}},
     {60}},
    {"BENT", Side::Board, 3, {
        {knob(Sag, "Sag"), knob(Bias, "Bias"), knob(Bright, "Bright")},
        {knob(Scoop, "Scoop"), knob(Gate, "Gate"), knob(Nfb, "Nfb")},
        {choice(Voice, "Voice", "Stock", "Hard", "Soft"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec rockz {&theme, pages, 3, Params, Rock, {{-1, Drive}, {Rock, -1}}};
KIT_PANEL(rockz)

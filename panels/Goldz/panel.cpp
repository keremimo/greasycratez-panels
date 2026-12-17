// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Goldz, GreasyCratez's effect: a transparent overdrive. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Gain, Treble, Output, Engage, Blend, Tone, Clip, Bass, Voice, Tight, Mix, Headroom, Sag, Fizz,
             Rect, Leak, Mud, Hiss, Diode, Bend, Params };

const Theme theme {
    {rgb(220, 160, 64), rgb(184, 124, 36), rgb(42, 20, 8), rgb(55, 30, 11), rgb(124, 28, 28), rgb(255, 255, 255)},
    {rgb(36, 28, 24), rgb(18, 14, 12), rgb(246, 244, 240), rgb(176, 173, 169), rgb(240, 176, 80), rgb(20, 18, 22)},
    {rgb(44, 128, 110), rgb(12, 52, 46), rgb(6, 26, 24), rgb(222, 242, 232), rgb(190, 222, 208), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Smooth, rgb(124, 48, 56), rgb(84, 24, 32), rgb(40, 8, 12), rgb(255, 255, 255), rgb(26, 6, 6)},
    rgb(255, 64, 48),
    &wordmark, rgb(42, 20, 8), rgb(42, 20, 8)};

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(Gain, "GAIN"), knob(Treble, "TREBLE"), knob(Output, "OUTPUT")},
        {none(), wordmark_of("GOLDZ"), foot(Engage, "BYPASS", true)}},
     {60, 42}},
    {"DECK", Side::Dark, 3, {
        {knob(Tone, "TONE"), knob(Tight, "TIGHT"), knob(Bass, "BASS")},
        {knob(Mix, "MIX"), knob(Level, "LEVEL"), knob(Blend, "BLEND")},
        {choice(Clip, "CLIP", "GERMANIUM", "SILICON", "LED"), toggle(Voice, "GOLD / HUMP"), toggle(Headroom, "HEADROOM")}},
     {60, 60, 38}},
    {"BENT", Side::Board, 3, {
        {knob(Sag, "Sag"), knob(Fizz, "Fizz"), knob(Rect, "Rect")},
        {knob(Leak, "Leak"), knob(Mud, "Mud"), knob(Hiss, "Hiss")},
        {choice(Diode, "Diode", "Stock", "Flip", "Open"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec goldz {&theme, pages, 3, Params, Engage, {{-1, Gain}, {Engage, -1}}};
KIT_PANEL(goldz)

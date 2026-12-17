// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Yakz, GreasyCratez's effect: an envelope filter with vowels. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Mode, Response, Range, Peak, Gain, Boost, Sweep, Engage, Voice, Trigger, Mix, Squeal, LampLag,
             Wobble, Gobble, Sag, Talkback, Caps, Bend, Params };

const Theme theme {
    {rgb(42, 42, 46), rgb(20, 20, 22), rgb(248, 248, 248), rgb(179, 179, 180), rgb(240, 160, 48), rgb(20, 18, 22)},
    {rgb(48, 42, 40), rgb(26, 22, 20), rgb(246, 244, 240), rgb(179, 176, 173), rgb(240, 160, 48), rgb(20, 18, 22)},
    {rgb(196, 98, 22), rgb(70, 30, 6), rgb(44, 20, 6), rgb(255, 246, 232), rgb(250, 222, 190), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(72, 72, 76), rgb(44, 44, 48), rgb(12, 12, 16), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 64, 64),
    &wordmark, rgb(248, 176, 64), rgb(96, 32, 8), Art::Rings, rgb(240, 96, 208), rgb(240, 160, 48)};

const Page pages[] {
    {"PEDAL", Side::Face, 3, {
        {knob(Gain, "GAIN"), knob(Peak, "PEAK"), knob(Mix, "MIX")},
        {list(Mode, "MODE"), choice(Response, "RESPONSE", "FAST", "SLOW"), choice(Range, "RANGE", "HI", "LO")},
        {none(), wordmark_of("YAKZ"), foot(Engage, "BYPASS", true)}},
     {60, 44, 42}},
    {"DECK", Side::Dark, 2, {
        {knob(Level, "LEVEL"), list(Trigger, "TRIGGER"), choice(Voice, "VOICE", "FILTER", "VOWEL", "FORMANT")},
        {choice(Sweep, "SWEEP", "UP", "DOWN"), toggle(Boost, "BOOST"), none()}},
     {60, 38}},
    {"BENT", Side::Board, 3, {
        {knob(Squeal, "Squeal"), knob(LampLag, "Lamp Lag"), knob(Wobble, "Wobble")},
        {knob(Gobble, "Gobble"), knob(Sag, "Sag"), knob(Talkback, "Talkback")},
        {choice(Caps, "Caps", "Stock", "Big", "Tiny"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec yakz {&theme, pages, 3, Params, Engage, {{-1, Peak}, {Engage, -1}}};
KIT_PANEL(yakz)

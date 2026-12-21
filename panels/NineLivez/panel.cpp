// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Nine Livez, GreasyCratez's effect: nine tape voices that follow your notes. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Dry, Effect, Attack, Sustain, Voice, Engage, Tone, Wow, Track, Spread, Hiss, Poly, Capstan,
             Dropout, Pinch, Bias, Hum, Ghost, Tape, Bend, Params };

constexpr uint32_t ink = rgb(30, 30, 32), silver = rgb(150, 151, 147);
const Theme theme {
    {rgb(250, 252, 249), rgb(228, 230, 226), ink, rgb(98, 99, 96), rgb(204, 58, 24), white},
    {rgb(62, 62, 64), rgb(36, 36, 38), rgb(242, 242, 238), rgb(182, 183, 178), rgb(255, 120, 78), rgb(30, 12, 6)},
    {rgb(180, 152, 96), rgb(136, 110, 62), rgb(40, 29, 14), rgb(248, 236, 208), rgb(222, 206, 172), rgb(220, 180, 90), rgb(226, 44, 40)},
    {Cap::Smooth, rgb(70, 70, 74), rgb(38, 38, 42), rgb(12, 12, 14), white, silver},
    rgb(255, 74, 32),
    &wordmark, ink, ink};

const Page pages[] {
    {"PEDAL", Side::Face, 3, {
        {knob(Dry, "DRY"), knob(Effect, "EFFECT"), knob(Level, "LEVEL")},
        {knob(Attack, "ATTACK"), knob(Sustain, "SUSTAIN"), list(Voice, "VOICE")},
        {none(), wordmark_of("NINE\nLIVEZ"), foot(Engage, "ENGAGE", true)}},
     {62, 62, 50}},
    {"DECK", Side::Dark, 2, {
        {knob(Tone, "TONE"), knob(Wow, "WOW"), knob(Track, "TRACK")},
        {knob(Spread, "SPREAD"), knob(Hiss, "HISS"), knob(Poly, "POLY")}},
     {60, 60}},
    {"BENT", Side::Board, 3, {
        {knob(Capstan, "Capstan"), knob(Dropout, "Dropout"), knob(Pinch, "Pinch")},
        {knob(Bias, "Bias"), knob(Hum, "Hum"), knob(Ghost, "Ghost")},
        {choice(Tape, "Tape", "Stock", "Worn", "Raw"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec ninelivez {&theme, pages, 3, Params, Engage, {{-1, Voice}, {Engage, -1}}};
KIT_PANEL(ninelivez)

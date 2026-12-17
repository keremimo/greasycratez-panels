// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Swayz, GreasyCratez's effect: a stereo phaser, flanger and chorus. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Output, Mode, RateL, DepthL, RateR, DepthR, Link, Feedback, Mix, Engage, Starve, Drunk, JetLock, ClkBleed,
             NegFB, Leak, Stages, Bend, Shape, Params };

const Theme theme {
    {rgb(140, 176, 216), rgb(112, 152, 196), rgb(16, 36, 60), rgb(31, 54, 80), rgb(255, 255, 255), rgb(20, 18, 22)},
    {rgb(76, 108, 148), rgb(48, 72, 106), rgb(246, 244, 240), rgb(220, 222, 224), rgb(200, 224, 255), rgb(20, 18, 22)},
    {rgb(88, 132, 18), rgb(24, 40, 6), rgb(13, 20, 4), rgb(232, 244, 208), rgb(214, 234, 182), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Smooth, rgb(244, 248, 252), rgb(200, 220, 240), rgb(120, 152, 184), rgb(24, 48, 80), rgb(255, 255, 255)},
    rgb(255, 255, 255),
    &wordmark, rgb(255, 255, 255), rgb(44, 80, 128)};

const Page pages[] {
    {"SWAY", Side::Face, 4, {
        {knob(RateL, "RATE L"), knob(RateR, "RATE R"), knob(Feedback, "FEEDBACK")},
        {knob(DepthL, "DEPTH L"), knob(DepthR, "DEPTH R"), knob(Mix, "MIX")},
        {knob(Output, "OUTPUT"), choice(Mode, "MODE", "PHASER", "FLANGER", "CHORUS"), choice(Shape, "SHAPE", "SINE", "TRI", "SQUARE")},
        {toggle(Link, "LINK"), wordmark_of("SWAYZ"), foot(Engage, "ON", true)}},
     {54, 54, 54, 38}},
    {"BENT", Side::Board, 3, {
        {knob(Starve, "Starve"), knob(Drunk, "Drunk"), knob(JetLock, "Jet Lock")},
        {knob(ClkBleed, "Clk Bleed"), knob(NegFB, "Neg FB"), knob(Leak, "Leak")},
        {choice(Stages, "Stages", "4", "6", "12"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec swayz {&theme, pages, 2, Params, Engage, {{-1, RateL}, {Engage, -1}}};
KIT_PANEL(swayz)

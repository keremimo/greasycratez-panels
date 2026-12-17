// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Rodent Drive, GreasyCratez's effect: an op-amp distortion with parts to swap. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Volume, Distortion, Filter, Mix, Clip, OpAmp, Tight, SubBlend, Gate, Battery, Stomp, Params };

const Theme theme {
    {rgb(70, 70, 74), rgb(42, 42, 46), rgb(248, 248, 248), rgb(187, 187, 188), rgb(240, 80, 72), rgb(20, 18, 22)},
    {rgb(38, 38, 40), rgb(18, 18, 20), rgb(246, 244, 240), rgb(176, 175, 173), rgb(240, 80, 72), rgb(20, 18, 22)},
    {},
    {Cap::Ridged, rgb(56, 56, 60), rgb(30, 30, 34), rgb(8, 8, 10), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 56, 40),
    &wordmark, rgb(255, 255, 255), rgb(255, 255, 255)};

const Page pages[] {
    {"PEDAL", Side::Face, 3, {
        {knob(Distortion, "DISTORTION"), knob(Filter, "FILTER"), knob(Volume, "VOLUME")},
        {knob(Tight, "TIGHT"), knob(Mix, "MIX"), knob(SubBlend, "SUB BLEND")},
        {none(), wordmark_of("RODENT"), foot(Stomp, "ENGAGE", true)}},
     {60, 60, 42}},
    {"GUTS", Side::Dark, 2, {
        {knob(Gate, "GATE"), knob(Battery, "BATTERY"), none()},
        {list(Clip, "CLIP"), choice(OpAmp, "OP-AMP", "GRITTY", "SMOOTH", "GLASSY"), none()}},
     {60, 44}},
};
} // namespace
constexpr Spec rodentdrive {&theme, pages, 2, Params, Stomp, {{-1, Distortion}, {Stomp, -1}}};
KIT_PANEL(rodentdrive)

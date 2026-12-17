// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Grazerz, GreasyCratez's effect: a micro slice repeater. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Volume, Grab, AGR, Hold, Mix, XPD, Pitch, Size, FR, Engage, Expression, Edge, Width, Sync, Trails, BitRot,
             Crystal, Scatter, Loopback, Sag, Ghost, Chew, Bend, Params };

const Theme theme {
    {rgb(240, 140, 52), rgb(208, 108, 24), rgb(26, 26, 34), rgb(42, 34, 34), rgb(32, 48, 76), rgb(255, 255, 255)},
    {rgb(108, 101, 90), rgb(72, 67, 58), rgb(246, 244, 240), rgb(224, 222, 217), rgb(248, 160, 80), rgb(20, 18, 22)},
    {rgb(48, 64, 78), rgb(22, 30, 40), rgb(14, 18, 24), rgb(226, 230, 234), rgb(190, 202, 214), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Smooth, rgb(252, 252, 250), rgb(224, 222, 218), rgb(164, 162, 158), rgb(16, 16, 16), rgb(48, 48, 48)},
    rgb(255, 48, 32),
    &wordmark, rgb(255, 255, 255), rgb(16, 24, 40), Art::Band, rgb(32, 48, 76), rgb(248, 244, 236)};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Grab, "GRAB"), knob(Mix, "MIX"), knob(Pitch, "PITCH")},
        {knob(Size, "SIZE"), knob(Volume, "VOLUME"), none()},
        {toggle(AGR, "AGR"), toggle(XPD, "XPD"), toggle(FR, "F / R")},
        {foot(Hold, "GRAB", false), wordmark_of("GRAZERZ"), foot(Engage, "BYPASS", true)}},
     {60, 60, 38, 42}},
    {"EXP", Side::Dark, 2, {
        {knob(Expression, "EXPRESSION"), knob(Edge, "EDGE"), knob(Width, "WIDTH")},
        {toggle(Sync, "SYNC"), toggle(Trails, "TRAILS"), none()}},
     {60, 38}},
    {"BENT", Side::Board, 3, {
        {knob(BitRot, "Bit Rot"), knob(Crystal, "Crystal"), knob(Scatter, "Scatter")},
        {knob(Loopback, "Loopback"), knob(Sag, "Sag"), knob(Ghost, "Ghost")},
        {choice(Chew, "Chew", "Whole", "Chew", "Swarm"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec grazerz {&theme, pages, 3, Params, Hold, {{-1, Pitch}, {Engage, -1}}};
KIT_PANEL(grazerz)

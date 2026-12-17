// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Knockz, GreasyCratez's effect: a transient shaper. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Output, Attack, Sustain, On, Link, Power, Mix, Speed, Focus, Limit, Stab, Choke, Flutter, Ripple, Thump,
             Starve, Rect, Bend, Params };

const Theme theme {
    {rgb(44, 44, 48), rgb(22, 22, 24), rgb(242, 242, 244), rgb(175, 175, 177), rgb(120, 168, 240), rgb(20, 18, 22)},
    {rgb(48, 50, 54), rgb(28, 30, 32), rgb(246, 244, 240), rgb(179, 179, 177), rgb(120, 168, 240), rgb(20, 18, 22)},
    {rgb(20, 78, 52), rgb(8, 36, 24), rgb(6, 24, 16), rgb(214, 236, 222), rgb(190, 220, 202), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Smooth, rgb(240, 240, 242), rgb(196, 196, 200), rgb(120, 120, 126), rgb(24, 24, 24), rgb(80, 80, 86)},
    rgb(112, 168, 255),
    &wordmark, rgb(242, 242, 244), rgb(242, 242, 244), Art::Frame, rgb(196, 196, 200), rgb(120, 120, 126)};

const Page pages[] {
    {"FRONT", Side::Face, 3, {
        {knob(Attack, "ATTACK"), knob(Sustain, "SUSTAIN"), knob(Output, "OUTPUT")},
        {toggle(On, "ON"), toggle(Link, "LINK"), toggle(Limit, "LIMIT")},
        {none(), wordmark_of("KNOCKZ"), foot(Power, "POWER", true)}},
     {60, 38, 42}},
    {"DECK", Side::Dark, 1, {
        {knob(Mix, "MIX"), knob(Speed, "SPEED"), knob(Focus, "FOCUS")}},
     {60}},
    {"BENT", Side::Board, 3, {
        {knob(Stab, "Stab"), knob(Choke, "Choke"), knob(Flutter, "Flutter")},
        {knob(Ripple, "Ripple"), knob(Thump, "Thump"), knob(Starve, "Starve")},
        {choice(Rect, "Rect", "Full", "Half", "Hold"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec knockz {&theme, pages, 3, Params, Power, {{-1, Attack}, {Power, -1}}};
KIT_PANEL(knockz)

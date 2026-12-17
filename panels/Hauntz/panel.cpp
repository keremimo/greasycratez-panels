// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Hauntz, GreasyCratez's effect: a phaser of 2 to 32 poles. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Volume, Action, Mix, Feedback, Poles, Mode, Xpd, Pause, Engage, Shape, Screech, Attack, Spread,
             Expression, ExpOn, Sync, Drift, Howl, Slip, Invert, Ghost, Crush, Route, Bend, Params };

const Theme theme {
    {rgb(196, 200, 208), rgb(160, 164, 174), rgb(26, 28, 34), rgb(56, 59, 65), rgb(160, 52, 28), rgb(255, 255, 255)},
    {rgb(40, 42, 48), rgb(20, 22, 26), rgb(246, 244, 240), rgb(177, 176, 175), rgb(136, 216, 208), rgb(20, 18, 22)},
    {rgb(168, 174, 180), rgb(78, 84, 90), rgb(36, 40, 44), rgb(236, 232, 220), rgb(210, 206, 196), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(60, 60, 64), rgb(34, 34, 38), rgb(10, 10, 14), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 64, 64),
    &wordmark, rgb(232, 152, 40), rgb(48, 48, 58)};

const Page pages[] {
    {"PEDAL", Side::Face, 3, {
        {knob(Action, "ACTION"), knob(Mix, "MIX"), knob(Feedback, "FEEDBACK")},
        {knob(Poles, "POLES"), knob(Volume, "VOLUME"), list(Mode, "MODE")},
        {foot(Pause, "PAUSE", true), wordmark_of("HAUNTZ"), foot(Engage, "BYPASS", true)}},
     {60, 60, 42}},
    {"SECRET", Side::Dark, 3, {
        {knob(Shape, "SHAPE"), knob(Screech, "SCREECH"), knob(Attack, "ATTACK")},
        {knob(Spread, "SPREAD"), knob(Expression, "EXPRESSION"), none()},
        {toggle(Xpd, "XPD"), toggle(ExpOn, "EXP ON"), toggle(Sync, "SYNC")}},
     {60, 60, 38}},
    {"BENT", Side::Board, 3, {
        {knob(Drift, "Drift"), knob(Howl, "Howl"), knob(Slip, "Slip")},
        {knob(Invert, "Invert"), knob(Ghost, "Ghost"), knob(Crush, "Crush")},
        {choice(Route, "Route", "Stock", "Notch", "Sing"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec hauntz {&theme, pages, 3, Params, Engage, {{-1, Mode}, {Engage, -1}}};
KIT_PANEL(hauntz)

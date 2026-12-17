// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Widez, GreasyCratez's effect: a stereo widener. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Mode, Engage, Voice, Depth, Width, Mid, Side, SideTone, BassMono, Mix, MonoCheck, Clock, Hiss,
             Squeeze, Flip, Rust, Feed, Chip, Bend, Params };

const Theme theme {
    {rgb(184, 164, 224), rgb(156, 134, 204), rgb(28, 20, 48), rgb(48, 38, 71), rgb(60, 32, 128), rgb(255, 255, 255)},
    {rgb(38, 36, 48), rgb(20, 18, 26), rgb(246, 244, 240), rgb(177, 175, 175), rgb(192, 168, 248), rgb(20, 18, 22)},
    {rgb(70, 138, 188), rgb(24, 70, 112), rgb(8, 28, 48), rgb(236, 248, 255), rgb(196, 224, 240), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(56, 54, 62), rgb(30, 28, 36), rgb(8, 8, 12), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 64, 64),
    &wordmark, rgb(216, 200, 255), rgb(216, 200, 255), Art::Band, rgb(42, 40, 48), rgb(22, 20, 26)};

const Page pages[] {
    {"PEDAL", Side::Face, 3, {
        {knob(Width, "WIDTH"), knob(Depth, "DEPTH"), knob(Mix, "MIX")},
        {list(Mode, "MODE"), choice(Voice, "VOICE", "PEDAL", "RACK"), none()},
        {none(), wordmark_of("WIDEZ"), foot(Engage, "EFFECT", true)}},
     {60, 44, 42}},
    {"DECK", Side::Dark, 2, {
        {knob(Mid, "MID"), knob(Side, "SIDE"), knob(SideTone, "SIDE TONE")},
        {knob(BassMono, "BASS MONO"), knob(Level, "LEVEL"), toggle(MonoCheck, "MONO CHECK")}},
     {60, 60}},
    {"BENT", Side::Board, 3, {
        {knob(Clock, "Clock"), knob(Hiss, "Hiss"), knob(Squeeze, "Squeeze")},
        {knob(Flip, "Flip"), knob(Rust, "Rust"), knob(Feed, "Feed")},
        {choice(Chip, "Chip", "Stock", "Steps", "Dice"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec widez {&theme, pages, 3, Params, Engage, {{-1, Width}, {Engage, -1}}};
KIT_PANEL(widez)

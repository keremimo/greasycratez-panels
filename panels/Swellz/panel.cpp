// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Swellz, GreasyCratez's effect: a magnetic-drum echo. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Control, Length, Vol, Tone, Switch, Mode, Speed, Sync, Age, Width, Engage, Motor, Bias, Gap, Erase,
             Scrape, Bleed, Var, Bend, Params };

const Theme theme {
    {rgb(188, 176, 84), rgb(156, 144, 56), rgb(28, 26, 12), rgb(48, 45, 20), rgb(48, 60, 24), rgb(255, 255, 255)},
    {rgb(44, 44, 38), rgb(24, 24, 20), rgb(246, 244, 240), rgb(178, 177, 172), rgb(216, 192, 112), rgb(20, 18, 22)},
    {rgb(92, 78, 28), rgb(36, 32, 12), rgb(18, 16, 8), rgb(236, 224, 190), rgb(206, 190, 140), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(216, 196, 140), rgb(160, 140, 80), rgb(76, 64, 28), rgb(26, 22, 8), rgb(42, 36, 16)},
    rgb(96, 255, 144),
    &wordmark, rgb(240, 228, 168), rgb(240, 228, 168), Art::Band, rgb(38, 38, 30), rgb(20, 20, 16)};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Control, "CONTROL"), knob(Length, "LENGTH"), knob(Vol, "VOL")},
        {list(Switch, "SWITCH"), knob(Tone, "TONE"), knob(Speed, "SPEED")},
        {choice(Mode, "MODE", "ECHO", "REPEAT", "SWELL"), list(Sync, "SYNC"), none()},
        {none(), wordmark_of("SWELLZ"), foot(Engage, "ECHO", true)}},
     {57, 57, 44, 42}},
    {"DECK", Side::Dark, 1, {
        {knob(Age, "AGE"), knob(Width, "WIDTH"), knob(Level, "LEVEL")}},
     {60}},
    {"BENT", Side::Board, 3, {
        {knob(Motor, "Motor"), knob(Bias, "Bias"), knob(Gap, "Gap")},
        {knob(Erase, "Erase"), knob(Scrape, "Scrape"), knob(Bleed, "Bleed")},
        {choice(Var, "Var", "Stock", "Slip", "Howl"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec swellz {&theme, pages, 3, Params, Engage, {{-1, Mode}, {Engage, -1}}};
KIT_PANEL(swellz)

// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Night Terrorz, GreasyCratez's effect: a delay with up to four drifting taps. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Time, Taps, Pattern, Feedback, Drift, Dark, Nebula, Spread, Mix, Sync, Walk, Sweat, Terror, Gasp,
             Finger, Haze, Diode, Bend, Engage, Patch, Params };

const Theme theme {
    {rgb(74, 60, 168), rgb(52, 40, 138), rgb(255, 248, 232), rgb(194, 185, 207), rgb(248, 208, 64), rgb(20, 18, 22)},
    {rgb(50, 32, 76), rgb(28, 16, 48), rgb(246, 244, 240), rgb(180, 174, 183), rgb(248, 208, 64), rgb(20, 18, 22)},
    {rgb(44, 42, 50), rgb(24, 23, 28), rgb(16, 16, 20), rgb(240, 160, 48), rgb(200, 196, 204), rgb(248, 208, 64), rgb(240, 192, 48)},
    {Cap::Smooth, rgb(255, 240, 112), rgb(232, 192, 32), rgb(140, 108, 8), rgb(28, 20, 48), rgb(32, 24, 80)},
    rgb(255, 208, 64),
    &wordmark, rgb(248, 208, 64), rgb(28, 20, 80)};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Time, "TIME"), knob(Feedback, "FEEDBACK"), knob(Mix, "MIX")},
        {knob(Drift, "DRIFT"), knob(Nebula, "NEBULA"), knob(Dark, "DARK")},
        {knob(Spread, "SPREAD"), choice(Pattern, "PATTERN", "EVEN", "DOTTED", "GOLDEN"), list(Taps, "TAPS")},
        {none(), wordmark_of("NIGHT TERRORZ"), foot(Engage, "ENGAGE", true)}},
     {54, 54, 54, 38}},
    {"DECK", Side::Dark, 1, {
        {knob(Level, "LEVEL"), toggle(Sync, "SYNC"), none()}},
     {60}},
    {"BENT", Side::Board, 3, {
        {knob(Walk, "Walk"), knob(Sweat, "Sweat"), knob(Terror, "Terror")},
        {knob(Gasp, "Gasp"), knob(Finger, "Finger"), knob(Haze, "Haze")},
        {choice(Diode, "Diode", "Si", "Ge", "LED"), choice(Patch, "Patch", "Norm", "Ping", "Swarm"), toggle(Bend, "BEND")}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec nightterrorz {&theme, pages, 3, Params, Engage, {{-1, Time}, {Engage, -1}}};
KIT_PANEL(nightterrorz)

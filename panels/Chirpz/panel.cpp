// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Chirpz, GreasyCratez's effect: a scratch pedal in time with the MPC. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Grab, Cue, Hold, Pattern, Reach, Rate, Fill, Beat, Deck, Scratch, Engage, Snap, Pitch, Speed, Feel,
             Curve, Hamster, Tone, End, Quantize, Swing, Width, Wow, Skip, Drag, Grit, Static, Bounce, Flip, Bend,
             Params };

const Theme theme {
    {rgb(24, 112, 111), rgb(14, 78, 80), rgb(246, 242, 230), rgb(214, 221, 211), rgb(240, 144, 64), rgb(20, 18, 22)},
    {rgb(35, 33, 31), rgb(18, 17, 16), rgb(246, 244, 240), rgb(176, 174, 171), rgb(240, 128, 48), rgb(20, 18, 22)},
    {rgb(10, 92, 96), rgb(4, 34, 36), rgb(3, 20, 22), rgb(206, 236, 234), rgb(180, 220, 218), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(58, 58, 60), rgb(32, 32, 34), rgb(10, 10, 12), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 64, 48),
    &wordmark, rgb(248, 244, 232), rgb(248, 244, 232), Art::Dome, rgb(26, 26, 28), rgb(240, 128, 48)};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {list(Grab, "GRAB"), list(Pattern, "PATTERN"), list(Fill, "FILL")},
        {knob(Cue, "CUE"), knob(Reach, "REACH"), knob(Beat, "BEAT")},
        {choice(Rate, "RATE", "HALF", "NORMAL", "DOUBLE"), toggle(Hold, "HOLD"), knob(Deck, "DECK")},
        {foot(Scratch, "SCRATCH", true), wordmark_of("CHIRPZ"), foot(Engage, "BYPASS", true)}},
     {44, 57, 57, 42}},
    {"MORE", Side::Dark, 4, {
        {knob(Pitch, "PITCH"), knob(Feel, "FEEL"), knob(Tone, "TONE")},
        {knob(Swing, "SWING"), knob(Width, "WIDTH"), knob(Level, "LEVEL")},
        {choice(Speed, "SPEED", "33", "45", "78"), choice(Curve, "CURVE", "HARD", "MEDIUM", "SOFT"), choice(End, "END", "CUT", "RIDE", "SPIN")},
        {list(Quantize, "QUANTIZE"), toggle(Hamster, "HAMSTER"), toggle(Snap, "SNAP")}},
     {59, 59, 38, 44}},
    {"BENT", Side::Board, 3, {
        {knob(Wow, "Wow"), knob(Skip, "Skip"), knob(Drag, "Drag")},
        {knob(Grit, "Grit"), knob(Static, "Static"), knob(Bounce, "Bounce")},
        {choice(Flip, "Flip", "Stock", "Reverse", "Ping-Pong"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec chirpz {&theme, pages, 3, Params, Scratch, {{-1, Pattern}, {Engage, -1}}};
KIT_PANEL(chirpz)

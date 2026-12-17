// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Corruptz, GreasyCratez's effect: a fuzz with two tracking oscillators. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Square, Subharmonic, SubProgram, SubRoot, Oscillator, ModMode, Rate, Engage, OscProgram, OscRoot,
             Mix, Sensitivity, Depth, Tone, Slip, Jitter, Leak, XOR, Starve, Latch, Counter, Bend, Params };

const Theme theme {
    {rgb(244, 242, 238), rgb(226, 224, 220), rgb(20, 20, 20), rgb(89, 88, 87), rgb(196, 28, 60), rgb(255, 255, 255)},
    {rgb(38, 38, 40), rgb(18, 18, 20), rgb(246, 244, 240), rgb(176, 175, 173), rgb(232, 64, 96), rgb(20, 18, 22)},
    {rgb(180, 20, 72), rgb(64, 6, 26), rgb(34, 4, 14), rgb(252, 226, 234), rgb(234, 180, 196), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Smooth, rgb(252, 252, 250), rgb(220, 218, 214), rgb(160, 158, 154), rgb(16, 16, 16), rgb(48, 48, 48)},
    rgb(255, 48, 48),
    &wordmark, rgb(20, 20, 20), rgb(20, 20, 20)};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Square, "SQUARE"), knob(Subharmonic, "SUBHARMONIC"), knob(Oscillator, "OSCILLATOR")},
        {knob(Rate, "RATE"), knob(Mix, "MIX"), knob(Level, "LEVEL")},
        {choice(ModMode, "MOD MODE", "GLIDE", "VIBRATO"), choice(SubRoot, "SUB ROOT", "UNISON", "OSCILLATOR"), choice(OscRoot, "OSC ROOT", "UNISON", "-1 OCT", "-2 OCT")},
        {none(), wordmark_of("CORRUPTZ"), foot(Engage, "BYPASS", true)}},
     {60, 60, 38, 42}},
    {"VOICES", Side::Dark, 2, {
        {list(SubProgram, "SUB PROGRAM"), list(OscProgram, "OSC PROGRAM"), knob(Sensitivity, "SENSITIVITY")},
        {knob(Depth, "DEPTH"), knob(Tone, "TONE"), none()}},
     {60, 60}},
    {"BENT", Side::Board, 3, {
        {knob(Slip, "Slip"), knob(Jitter, "Jitter"), knob(Leak, "Leak")},
        {knob(XOR, "XOR"), knob(Starve, "Starve"), knob(Latch, "Latch")},
        {choice(Counter, "Counter", "Stock", "Odd", "Chaos"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec corruptz {&theme, pages, 3, Params, Engage, {{-1, Oscillator}, {Engage, -1}}};
KIT_PANEL(corruptz)

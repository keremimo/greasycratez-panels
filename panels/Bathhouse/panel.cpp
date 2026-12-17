// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Bathhouse, GreasyCratez's effect: a bucket-brigade delay that steps the pitch of its repeats. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Mix, Glide, TapDiv, Hold, LPF, Int1, Int1Div, Preset, Regen, Int2, Int2Div, Engage, Tap, RampSpeed,
             Time, Clock, Slowdown, Drive, BBDNoise, Stages, Width, RampLPF, RampRegen, RampGlide, RampInt1, RampInt2,
             Bounce, Trails, MoToByp, PolLPF, PolRegen, PolGlide, PolInt1, PolInt2, Step, Modulation, Sweep, Ramping,
             Expression, ExpActive, MIDICh, SaveLeft, SaveRight, Wobble, Leak, Whine, Cross, Starve, Skip, Comp, Bend,
             Params };

const Theme theme {
    {rgb(52, 64, 126), rgb(38, 46, 98), rgb(242, 236, 224), rgb(179, 178, 188), rgb(111, 196, 224), rgb(20, 18, 22)},
    {rgb(28, 34, 72), rgb(18, 22, 47), rgb(246, 244, 240), rgb(175, 175, 182), rgb(111, 196, 224), rgb(20, 18, 22)},
    {rgb(54, 70, 82), rgb(18, 26, 32), rgb(12, 16, 20), rgb(210, 220, 228), rgb(188, 200, 210), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 176, 136), rgb(208, 136, 88), rgb(124, 74, 44), rgb(26, 20, 32), rgb(58, 36, 24)},
    rgb(255, 74, 58),
    &wordmark, rgb(28, 36, 84), rgb(28, 36, 84), Art::Band, rgb(111, 196, 224), rgb(42, 52, 104)};

const Dip dips[16] {
    {RampLPF, "LPF", "Ramp and expression move LPF"},
    {RampRegen, "REGEN", "Ramp and expression move REGEN"},
    {RampGlide, "GLIDE", "Ramp and expression move GLIDE"},
    {RampInt1, "INT 1", "Ramp and expression move INT 1"},
    {RampInt2, "INT 2", "Ramp and expression move INT 2"},
    {Bounce, "BOUNCE", "On: back and forth. Off: one ramp each time"},
    {Trails, "TRAILS", "The tails go on after bypass"},
    {MoToByp, "MOTOBYP", "The effect plays while BYPASS is held"},
    {PolLPF, "LPF", "Which way the ramp moves LPF", "RISE", "FALL"},
    {PolRegen, "REGEN", "Which way the ramp moves REGEN", "RISE", "FALL"},
    {PolGlide, "GLIDE", "Which way the ramp moves GLIDE", "RISE", "FALL"},
    {PolInt1, "INT 1", "Which way the ramp moves INT 1", "RISE", "FALL"},
    {PolInt2, "INT 2", "Which way the ramp moves INT 2", "RISE", "FALL"},
    {Step, "STEP", "The sequence stops; each TAP moves to the next step"},
    {Modulation, "MODULATE", "INT 1 sets the speed, INT 2 the depth"},
    {Sweep, "SWEEP", "Bottom: 0 to the knob. Top: the knob to full", "BOTTOM", "TOP"}};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Mix, "MIX"), knob(LPF, "LPF"), knob(Regen, "REGEN")},
        {knob(Glide, "GLIDE"), knob(Int1, "INT 1"), knob(Int2, "INT 2")},
        {choice(TapDiv, "TAP DIV", "1/4", "1/8.", "1/8"), choice(Int1Div, "INT 1 DIV", "1/4", "1/8.", "1/8"), choice(Int2Div, "INT 2 DIV", "1/4", "1/8.", "1/8")},
        {foot(Tap, "TAP", false), wordmark_of("BATHHOUSE"), foot(Engage, "BYPASS", true)}},
     {60, 60, 38, 42}},
    {"HIDDEN", Side::Dark, 3, {
        {knob(RampSpeed, "RAMP SPEED"), knob(Drive, "DRIVE"), knob(Level, "LEVEL")},
        {knob(Time, "TIME"), knob(BBDNoise, "BBD NOISE"), knob(Width, "WIDTH")},
        {choice(Clock, "CLOCK", "FREE", "MPC"), choice(Stages, "STAGES", "4K", "8K", "16K"), toggle(Slowdown, "SLOWDOWN")}},
     {60, 60, 38}},
    {"HOLD", Side::Dark, 3, {
        {knob(Expression, "EXPRESSION"), knob(MIDICh, "MIDI CH"), none()},
        {toggle(Hold, "HOLD"), choice(Preset, "PRESET", "L", "LIVE", "R"), toggle(ExpActive, "EXP ON")},
        {choice(Ramping, "RAMPING", "STOP", "RUN"), toggle(SaveLeft, "SAVE L"), toggle(SaveRight, "SAVE R")}},
     {60, 38, 38}},
    {"DIPS", Side::Dips, 0, {}, {}},
    {"BENT", Side::Board, 3, {
        {knob(Wobble, "Wobble"), knob(Leak, "Leak"), knob(Whine, "Whine")},
        {knob(Cross, "Cross"), knob(Starve, "Starve"), knob(Skip, "Skip")},
        {choice(Comp, "Comp", "Matched", "Mistrack", "Pumped"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec bathhouse {&theme, pages, 5, Params, Tap, {{-1, Glide}, {Engage, -1}}, dips, {"ASSIGN", "CUSTOMIZE"}};
KIT_PANEL(bathhouse)

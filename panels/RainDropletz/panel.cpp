// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// RainDropletz, GreasyCratez's effect: a delay, pitch delay and reverb. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Time, Mix, Feedback, Control, Mode, Algorithm, On, Tap, EffectGain, PostFeedback, LowPass, TapDiv,
             Tails, Spread, Miso, LoFi, Dirt, Quantise, KillDry, PingPong, Diffuse, Starve, Splash, Drip, Puddle, Tear,
             Flood, RAM, Bend, Params };

const Theme theme {
    {rgb(24, 120, 110), rgb(12, 80, 72), rgb(255, 255, 255), rgb(222, 233, 232), rgb(252, 168, 220), rgb(20, 18, 22)},
    {rgb(20, 72, 76), rgb(12, 44, 48), rgb(246, 244, 240), rgb(172, 184, 183), rgb(248, 144, 208), rgb(20, 18, 22)},
    {rgb(10, 92, 100), rgb(4, 34, 40), rgb(3, 20, 24), rgb(214, 240, 238), rgb(190, 228, 226), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Smooth, rgb(60, 60, 66), rgb(30, 30, 36), rgb(8, 8, 12), rgb(255, 255, 255), rgb(248, 144, 208)},
    rgb(255, 80, 80),
    &wordmark, rgb(248, 160, 216), rgb(12, 80, 72)};

const Dip dips[16] {
    {Spread, "SPREAD", "The right repeats a little later than the left"},
    {Miso, "MISO", "Mono in, stereo out"},
    {LoFi, "LO-FI", "Repeats past 700 ms lose bits and bandwidth"},
    {Dirt, "DIRT", "More saturation in the feedback loop"},
    {Quantise, "QUANTISE", "The PITCH interval in whole semitones"},
    {KillDry, "KILL DRY", "No dry signal, for a send"},
    {PingPong, "PING PONG", "The feedback crosses from left to right"},
    {Diffuse, "DIFFUSE", "The repeats smear into a soft wash"},
    {-1, "", ""},
    {-1, "", ""},
    {-1, "", ""},
    {-1, "", ""},
    {-1, "", ""},
    {-1, "", ""},
    {-1, "", ""},
    {-1, "", ""}};

const Page pages[] {
    {"PEDAL", Side::Face, 3, {
        {knob(Time, "TIME"), knob(Mix, "MIX"), knob(Feedback, "FEEDBACK")},
        {knob(Control, "CONTROL"), choice(Mode, "MODE", "1", "2"), choice(Algorithm, "ALGORITHM", "MOD", "PITCH", "VERB")},
        {foot(Tap, "TAP", false), wordmark_of("RAINDROPLETZ"), foot(On, "ON", true)}},
     {60, 60, 42}},
    {"SHIFT", Side::Dark, 2, {
        {knob(EffectGain, "EFFECT GAIN"), knob(PostFeedback, "POST FEEDBACK"), knob(LowPass, "LOW PASS")},
        {knob(Level, "LEVEL"), list(TapDiv, "TAP DIV"), toggle(Tails, "TAILS")}},
     {60, 60}},
    {"DIPS", Side::Dips, 0, {}, {}},
    {"BENT", Side::Board, 3, {
        {knob(Starve, "Starve"), knob(Splash, "Splash"), knob(Drip, "Drip")},
        {knob(Puddle, "Puddle"), knob(Tear, "Tear"), knob(Flood, "Flood")},
        {choice(RAM, "RAM", "16b", "10b", "6b"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec raindropletz {&theme, pages, 4, Params, Tap, {{-1, Time}, {On, -1}}, dips, {"PEDAL", ""}};
KIT_PANEL(raindropletz)

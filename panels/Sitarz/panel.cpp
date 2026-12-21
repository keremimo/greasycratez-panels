// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Sitarz, GreasyCratez's effect: an electric sitar with thirteen strings that ring along. Colours and order from its
// own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Dry, Lead, Sympathetic, LeadTimbre, SymTimbre, Key, Scale, Decay, Modulation, Q, BendRange, Drone,
             Engage, Preset, Save, PitchExp, PitchExpOn, DroneExp, DroneExpOn, SymOut, Mix, Width, Bridge, Detune,
             Runaway, Clock, Tracker, Swell, Taraf, Bend, Params };

constexpr uint32_t maroon = rgb(122, 26, 34), cream = rgb(250, 244, 226);
const Theme theme {
    {rgb(218, 232, 196), rgb(190, 210, 162), rgb(52, 20, 22), rgb(92, 72, 58), maroon, cream},
    {rgb(66, 24, 28), rgb(34, 10, 12), cream, rgb(200, 182, 160), rgb(236, 184, 92), rgb(48, 16, 14)},
    {rgb(206, 88, 24), rgb(150, 54, 10), rgb(32, 14, 7), rgb(250, 226, 200), rgb(228, 196, 164), rgb(220, 180, 90), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(78, 78, 82), rgb(44, 44, 48), rgb(14, 14, 16), white, rgb(14, 14, 16)},
    rgb(255, 62, 44),
    &wordmark, maroon, maroon};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Dry, "DRY"), knob(Lead, "LEAD"), knob(Sympathetic, "SYMPATHETIC")},
        {knob(LeadTimbre, "LEAD TIMBRE"), knob(SymTimbre, "SYM TIMBRE"), knob(Decay, "DECAY")},
        {list(Key, "KEY"), list(Scale, "SCALE"), list(Preset, "PRESET")},
        {foot(Drone, "DRONE", true), wordmark_of("SITARZ"), foot(Engage, "BYPASS", true)}},
     {58, 58, 50, 44}},
    {"MORE", Side::Dark, 4, {
        {knob(Modulation, "MODULATION"), knob(Q, "Q"), list(BendRange, "BEND RANGE")},
        {knob(PitchExp, "PITCH EXP"), toggle(PitchExpOn, "PITCH IN"), toggle(SymOut, "SYM OUT")},
        {knob(DroneExp, "DRONE EXP"), toggle(DroneExpOn, "DRONE IN"), toggle(Save, "SAVE")},
        {knob(Level, "LEVEL"), knob(Mix, "MIX"), knob(Width, "WIDTH")}},
     {55, 55, 55, 55}},
    {"BENT", Side::Board, 3, {
        {knob(Bridge, "Bridge"), knob(Detune, "Detune"), knob(Runaway, "Runaway")},
        {knob(Clock, "Clock"), knob(Tracker, "Tracker"), knob(Swell, "Swell")},
        {choice(Taraf, "Taraf", "Stock", "Octaves", "Chromatic"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec sitarz {&theme, pages, 3, Params, Drone, {{Drone, -1}, {Engage, -1}}};
KIT_PANEL(sitarz)

// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Dead Starz, GreasyCratez's effect: a pad reverb with a pitch shifter in each side. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Volume, Filter, Pitch1, Pitch2, Crush, Lag, Multiply, Decay, Mix, Spread, On, Aux, Preset, AuxFunction,
             Routing, Trails, Expression, ExpTarget, ExpToe, MIDICh, Save, Wobble, Dust, Starve, Leak, Skip, Hum, RAM,
             Bend, Params };

const Theme theme {
    {rgb(28, 74, 108), rgb(18, 48, 70), rgb(238, 244, 250), rgb(169, 185, 198), rgb(104, 212, 244), rgb(20, 18, 22)},
    {rgb(16, 48, 78), rgb(10, 28, 48), rgb(246, 244, 240), rgb(171, 178, 183), rgb(88, 184, 244), rgb(20, 18, 22)},
    {rgb(96, 104, 196), rgb(34, 36, 84), rgb(16, 17, 46), rgb(236, 238, 255), rgb(214, 218, 250), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(112, 184, 255), rgb(44, 128, 224), rgb(16, 60, 120), rgb(255, 255, 255), rgb(10, 32, 56)},
    rgb(128, 240, 255),
    &wordmark, rgb(223, 244, 252), rgb(223, 244, 252), Art::Dome, rgb(12, 34, 54), rgb(104, 212, 244)};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Filter, "FILTER"), knob(Pitch1, "PITCH 1"), knob(Pitch2, "PITCH 2")},
        {knob(Lag, "LAG"), knob(Multiply, "MULTIPLY"), knob(Crush, "CRUSH")},
        {knob(Mix, "MIX"), knob(Decay, "DECAY"), knob(Spread, "SPREAD")},
        {foot(Aux, "AUX", false), wordmark_of("DEAD STARZ"), foot(On, "ON / OFF", true)}},
     {54, 54, 54, 38}},
    {"MORE", Side::Dark, 4, {
        {knob(Volume, "VOLUME"), knob(Expression, "EXPRESSION"), knob(ExpToe, "EXP TOE")},
        {list(ExpTarget, "EXP TARGET"), list(Preset, "PRESET"), knob(MIDICh, "MIDI CH")},
        {choice(Routing, "ROUTING", "MONO", "MONO IN STEREO OUT", "STEREO"), choice(AuxFunction, "AUX FUNCTION", "FILTER", "HOLD", "PITCH"), none()},
        {toggle(Trails, "TRAILS"), toggle(Save, "SAVE"), none()}},
     {60, 60, 38, 38}},
    {"BENT", Side::Board, 3, {
        {knob(Wobble, "Wobble"), knob(Dust, "Dust"), knob(Starve, "Starve")},
        {knob(Leak, "Leak"), knob(Skip, "Skip"), knob(Hum, "Hum")},
        {choice(RAM, "RAM", "16 bit", "12 bit", "8 bit"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec deadstarz {&theme, pages, 3, Params, On, {{-1, Filter}, {On, -1}}};
KIT_PANEL(deadstarz)

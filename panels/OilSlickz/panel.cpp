// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// OilSlickz, GreasyCratez's effect: a pitch shifter that feeds back into itself. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Pitch, Primary, Secondary, Tone, Tracking, Magic, Activate, MagicOn, ExpPedal, ExpOn, Dry, Mix,
             Width, PitchStep, SecVoice, Sync, Glide, Xtal, Splice, Address, Runaway, Drift, Backwards, Word, Bend,
             Params };

const Theme theme {
    {rgb(208, 68, 132), rgb(168, 44, 102), rgb(255, 255, 255), rgb(255, 255, 255), rgb(80, 16, 64), rgb(255, 255, 255)},
    {rgb(60, 36, 54), rgb(34, 18, 30), rgb(246, 244, 240), rgb(182, 175, 177), rgb(248, 136, 192), rgb(20, 18, 22)},
    {rgb(54, 40, 29), rgb(16, 11, 8), rgb(14, 10, 8), rgb(226, 216, 202), rgb(206, 192, 174), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Smooth, rgb(255, 250, 252), rgb(240, 220, 228), rgb(196, 156, 172), rgb(60, 20, 40), rgb(176, 48, 112)},
    rgb(255, 80, 160),
    &wordmark, rgb(255, 255, 255), rgb(152, 32, 92), Art::Dome, rgb(248, 240, 244), rgb(112, 200, 184)};

const Page pages[] {
    {"PEDAL", Side::Face, 3, {
        {knob(Primary, "PRIMARY"), knob(Pitch, "PITCH"), knob(Secondary, "SECONDARY")},
        {knob(Magic, "MAGIC"), knob(Tone, "TONE"), knob(Tracking, "TRACKING")},
        {foot(MagicOn, "MAGIC", true), wordmark_of("OIL SLICKZ"), foot(Activate, "ACTIVATE", true)}},
     {60, 60, 42}},
    {"OUTBOARD", Side::Dark, 4, {
        {knob(Glide, "GLIDE"), knob(Mix, "MIX"), knob(Dry, "DRY")},
        {knob(Width, "WIDTH"), knob(ExpPedal, "EXP PEDAL"), knob(Level, "LEVEL")},
        {choice(PitchStep, "PITCH STEP", "FREE", "SEMI"), choice(SecVoice, "SEC VOICE", "OCTAVE", "FIFTH", "CHORUS"), none()},
        {list(Sync, "SYNC"), toggle(ExpOn, "EXP ON"), none()}},
     {59, 59, 38, 44}},
    {"BENT", Side::Board, 3, {
        {knob(Xtal, "Xtal"), knob(Splice, "Splice"), knob(Address, "Address")},
        {knob(Runaway, "Runaway"), knob(Drift, "Drift"), knob(Backwards, "Backwards")},
        {choice(Word, "Word", "Stock", "12-bit", "8-bit"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec oilslickz {&theme, pages, 3, Params, Activate, {{-1, Pitch}, {Activate, -1}}};
KIT_PANEL(oilslickz)

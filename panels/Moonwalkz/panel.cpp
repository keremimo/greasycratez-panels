// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Moonwalkz, GreasyCratez's effect: a six-tap delay with flangers and a phaser. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Time, Feedback, Mix, Multiply, Dimension, Dynamics, Tap, Engage, EarlyMod, FbFilter, DelayLevel,
             LateMod, FlangerMode, FlangerSpeed, Dotted8th, HalfSpeed, FlangerFb, Phaser, KillDry, Trails, Glide,
             SyncMPC, Wander, BitRot, Starve, Leak, Hum, Shred, Word, Bend, Params };

const Theme theme {
    {rgb(232, 228, 218), rgb(204, 200, 190), rgb(26, 26, 28), rgb(87, 86, 84), rgb(160, 84, 28), rgb(255, 255, 255)},
    {rgb(84, 86, 95), rgb(56, 58, 66), rgb(246, 244, 240), rgb(200, 199, 198), rgb(240, 160, 64), rgb(20, 18, 22)},
    {rgb(104, 80, 164), rgb(40, 26, 78), rgb(20, 12, 42), rgb(238, 232, 252), rgb(216, 206, 240), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(58, 58, 60), rgb(32, 32, 34), rgb(10, 10, 12), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 160, 48),
    &wordmark, rgb(26, 26, 28), rgb(26, 26, 28)};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Time, "TIME"), knob(Feedback, "FEEDBACK"), knob(Mix, "MIX")},
        {knob(Multiply, "MULTIPLY"), knob(Dimension, "DIMENSION"), knob(Dynamics, "DYNAMICS")},
        {list(Phaser, "PHASER"), toggle(HalfSpeed, "HALF SPEED"), none()},
        {foot(Tap, "TAP", false), wordmark_of("MOONWALKZ"), foot(Engage, "BYPASS", true)}},
     {57, 57, 44, 42}},
    {"ALT", Side::Dark, 3, {
        {knob(EarlyMod, "EARLY MOD"), knob(FbFilter, "FB FILTER"), knob(DelayLevel, "DELAY LEVEL")},
        {knob(LateMod, "LATE MOD"), knob(FlangerMode, "FLANGER MODE"), knob(FlangerSpeed, "FLANGER SPEED")},
        {toggle(Dotted8th, "DOTTED 8TH"), toggle(FlangerFb, "FLANGER FB"), none()}},
     {60, 60, 38}},
    {"GLOBAL", Side::Dark, 2, {
        {knob(Level, "LEVEL"), toggle(SyncMPC, "SYNC MPC"), none()},
        {toggle(KillDry, "KILL DRY"), toggle(Trails, "TRAILS"), toggle(Glide, "GLIDE")}},
     {60, 38}},
    {"BENT", Side::Board, 3, {
        {knob(Wander, "Wander"), knob(BitRot, "Bit Rot"), knob(Starve, "Starve")},
        {knob(Leak, "Leak"), knob(Hum, "Hum"), knob(Shred, "Shred")},
        {choice(Word, "Word", "Float", "12 bit", "8 bit"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec moonwalkz {&theme, pages, 4, Params, Tap, {{-1, Time}, {Engage, -1}}};
KIT_PANEL(moonwalkz)

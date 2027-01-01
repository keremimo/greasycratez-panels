// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Overtimez, GreasyCratez's effect: a hybrid 80s rack echo. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Color, Time, Cluster, TiltEQ, Feedback, Wet, Scale, Motion, Mode, Voicing, State, Tap, On, Hold,
             Stop, Clear, Texture, Rate, Depth, Crossover, Diffuse, Dry, Spread, HalfRate, DiffType, Boost12, AfterRec,
             ScaleIgn, Step, Trails, DryKill, DryClean, Sync, Division, Preset, SaveLeft, SaveRight, Clock, BitRot,
             Starve, Finger, Dropout, Loopback, Diodes, Bend, Feel, Params };

const Theme theme {
    {rgb(92, 100, 108), rgb(68, 74, 82), rgb(244, 246, 248), rgb(211, 214, 217), rgb(192, 168, 248), rgb(20, 18, 22)},
    {rgb(52, 58, 66), rgb(30, 34, 40), rgb(246, 244, 240), rgb(180, 181, 180), rgb(168, 200, 248), rgb(20, 18, 22)},
    {rgb(70, 108, 160), rgb(16, 32, 60), rgb(12, 24, 48), rgb(238, 244, 252), rgb(208, 222, 242), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Smooth, rgb(232, 234, 236), rgb(180, 184, 188), rgb(108, 112, 118), rgb(20, 24, 28), rgb(48, 52, 58)},
    rgb(255, 80, 64),
    &wordmark, rgb(255, 240, 220), rgb(60, 28, 8), Art::Band, rgb(140, 76, 36), rgb(92, 44, 16)};

const Page pages[] {
    {"RACK", Side::Face, 4, {
        {knob(Color, "COLOR"), knob(Time, "TIME"), knob(Cluster, "CLUSTER")},
        {knob(TiltEQ, "TILT EQ"), knob(Feedback, "FEEDBACK"), knob(Wet, "WET")},
        {list(Scale, "SCALE"), list(Motion, "MOTION"), list(Mode, "MODE")},
        {list(Voicing, "VOICING"), list(State, "STATE"), list(Feel, "FEEL")}},
     {56, 56, 44, 44}},
    {"KEYS", Side::Face, 3, {
        {toggle(Hold, "HOLD"), toggle(Stop, "STOP"), toggle(Clear, "CLEAR")},
        {toggle(SaveLeft, "SAVE L"), choice(Preset, "PRESET", "L", "LIVE", "R"), toggle(SaveRight, "SAVE R")},
        {foot(Tap, "TAP", false), wordmark_of("OVERTIMEZ"), foot(On, "ON", true)}},
     {38, 38, 42}},
    {"ALT", Side::Dark, 4, {
        {knob(Texture, "TEXTURE"), knob(Rate, "RATE"), knob(Depth, "DEPTH")},
        {knob(Crossover, "CROSSOVER"), knob(Diffuse, "DIFFUSE"), knob(Dry, "DRY")},
        {knob(Level, "LEVEL"), choice(Spread, "SPREAD", "OFF", "WIDE", "PING"), choice(AfterRec, "AFTER REC", "PLAY", "DUB")},
        {toggle(HalfRate, "HALF RATE"), toggle(DiffType, "DIFF TYPE"), toggle(Boost12, "BOOST 12")}},
     {54, 54, 54, 38}},
    {"MIDI", Side::Dark, 3, {
        {choice(Sync, "SYNC", "FREE", "MPC"), list(Division, "DIVISION"), toggle(Step, "STEP")},
        {toggle(ScaleIgn, "SCALE IGN"), toggle(Trails, "TRAILS"), toggle(DryKill, "DRY KILL")},
        {toggle(DryClean, "DRY CLEAN"), none(), none()}},
     {44, 38, 38}},
    {"BENT", Side::Board, 3, {
        {knob(Clock, "Clock"), knob(BitRot, "Bit Rot"), knob(Starve, "Starve")},
        {knob(Finger, "Finger"), knob(Dropout, "Dropout"), knob(Loopback, "Loopback")},
        {choice(Diodes, "Diodes", "Si", "Ge", "LED"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec overtimez {&theme, pages, 5, Params, Tap, {{-1, Time}, {On, -1}}};
KIT_PANEL(overtimez)

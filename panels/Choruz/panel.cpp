// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Choruz, GreasyCratez's effect: a chorus, ensemble and flanger that follows how you play. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, LevelMode, FxLevel, LevelAuto, Depth, DepthAuto, Dynamics, DynMode, Auto, InputLevel, Rate,
             RateAuto, Feedback, FbAuto, Pitch, PitchMode, On, Shape, Algorithm, AutoMode, PatchLevel, PatchRate,
             PatchDepth, PatchFback, Release, Ramp, CenterNote, SetInputLvl, SetCenter, TrackTempo, ExtLFORate,
             SyncMPC, SyncDiv, Width, LiveScreen, InputCal, ToneCal, DynInput, DynCV, PitchCursor, PitchCV, CVInLevel,
             CVInRate, CVInDepth, CVInFback, Wander, BitRot, Starve, Leak, Hum, Short, Word, Bend, Params };

const Theme theme {
    {rgb(44, 90, 156), rgb(30, 66, 120), rgb(244, 244, 244), rgb(190, 201, 216), rgb(244, 208, 96), rgb(20, 18, 22)},
    {rgb(34, 36, 46), rgb(18, 20, 28), rgb(246, 244, 240), rgb(176, 175, 175), rgb(111, 168, 240), rgb(20, 18, 22)},
    {rgb(206, 112, 96), rgb(122, 52, 50), rgb(54, 20, 22), rgb(255, 236, 226), rgb(244, 206, 190), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(60, 60, 64), rgb(34, 34, 38), rgb(12, 12, 16), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 80, 64),
    &wordmark, rgb(244, 244, 244), rgb(244, 244, 244), Art::Band, rgb(34, 34, 38), rgb(16, 16, 20)};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(FxLevel, "LEVEL"), knob(Rate, "RATE"), knob(Depth, "DEPTH")},
        {knob(Feedback, "FEEDBACK"), knob(Dynamics, "DYNAMICS"), knob(Pitch, "PITCH")},
        {choice(DynMode, "DYN MODE", "FAST", "RISE", "GATE"), choice(Shape, "SHAPE", "SAW", "SINE", "RAMP"), choice(Algorithm, "ALGORITHM", "CHORUS", "ENSEMBLE", "FLANGE")},
        {foot(Auto, "AUTO", true), wordmark_of("CHORUZ"), foot(On, "ON", true)}},
     {60, 60, 38, 42}},
    {"AUTO", Side::Dark, 3, {
        {knob(LevelAuto, "LEVEL AUTO"), knob(RateAuto, "RATE AUTO"), knob(DepthAuto, "DEPTH AUTO")},
        {knob(FbAuto, "FB AUTO"), knob(Release, "RELEASE"), knob(Ramp, "RAMP")},
        {choice(AutoMode, "AUTO MODE", "SUM", "EXT", "ALT"), choice(PitchMode, "PITCH MODE", "NOTE", "TONE", "V/OCT"), none()}},
     {60, 60, 38}},
    {"PATCH", Side::Dark, 3, {
        {choice(PatchLevel, "PATCH LEVEL", "NONE", "DYN", "PITCH"), choice(PatchRate, "PATCH RATE", "NONE", "DYN", "PITCH"), choice(PatchDepth, "PATCH DEPTH", "NONE", "DYN", "PITCH")},
        {choice(PatchFback, "PATCH FBACK", "NONE", "DYN", "PITCH"), choice(LevelMode, "LEVEL MODE", "IN", "WET", "MIX"), choice(InputLevel, "INPUT LEVEL", "INST", "LINE", "EU")},
        {toggle(SetInputLvl, "SET INPUT LVL"), toggle(SetCenter, "SET CENTER"), none()}},
     {38, 38, 38}},
    {"HIDDEN", Side::Dark, 3, {
        {knob(Level, "LEVEL"), knob(Width, "WIDTH"), knob(CenterNote, "CENTER NOTE")},
        {knob(ExtLFORate, "EXT LFO RATE"), list(SyncDiv, "SYNC DIV"), none()},
        {toggle(TrackTempo, "TRACK TEMPO"), toggle(SyncMPC, "SYNC MPC"), none()}},
     {60, 60, 38}},
    {"BENT", Side::Board, 3, {
        {knob(Wander, "Wander"), knob(BitRot, "Bit Rot"), knob(Starve, "Starve")},
        {knob(Leak, "Leak"), knob(Hum, "Hum"), knob(Short, "Short")},
        {choice(Word, "Word", "Float", "12 bit", "8 bit"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec choruz {&theme, pages, 5, Params, On, {{-1, Rate}, {On, -1}}};
KIT_PANEL(choruz)

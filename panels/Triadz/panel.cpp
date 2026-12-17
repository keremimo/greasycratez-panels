// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Triadz, GreasyCratez's effect: a three-voice rhythmic pitch shifter. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Key, MicroTune, Mix, Pitch1, Pitch2, Pitch3, Tap, Engage, Mode, Scale, Correct, Feedback,
             Division1, Division2, Division3, HalfSpeed, Smoothing, Swell, KillDry, Trails, Glide, SyncMPC, Tempo,
             Wander, BitRot, Starve, Splice, Hum, Leak, Word, Bend, Params };

const Theme theme {
    {rgb(188, 190, 194), rgb(156, 158, 164), rgb(24, 24, 26), rgb(54, 54, 57), rgb(160, 64, 20), rgb(255, 255, 255)},
    {rgb(84, 86, 95), rgb(56, 58, 66), rgb(246, 244, 240), rgb(200, 199, 198), rgb(240, 160, 64), rgb(20, 18, 22)},
    {rgb(170, 54, 30), rgb(62, 16, 8), rgb(30, 8, 4), rgb(255, 232, 220), rgb(236, 200, 186), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(228, 228, 232), rgb(180, 180, 186), rgb(100, 100, 108), rgb(20, 20, 24), rgb(52, 52, 60)},
    rgb(255, 160, 48),
    &wordmark, rgb(28, 28, 32), rgb(28, 28, 32)};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Key, "KEY"), knob(MicroTune, "MICRO TUNE"), knob(Mix, "MIX")},
        {knob(Pitch1, "PITCH 1"), knob(Pitch2, "PITCH 2"), knob(Pitch3, "PITCH 3")},
        {list(Mode, "MODE"), none(), none()},
        {foot(Tap, "TAP", false), wordmark_of("TRIADZ"), foot(Engage, "BYPASS", true)}},
     {57, 57, 44, 42}},
    {"ALT", Side::Dark, 3, {
        {knob(Scale, "SCALE"), knob(Correct, "CORRECT"), knob(Feedback, "FEEDBACK")},
        {knob(Division1, "DIVISION 1"), knob(Division2, "DIVISION 2"), knob(Division3, "DIVISION 3")},
        {toggle(HalfSpeed, "HALF SPEED"), toggle(Swell, "SWELL"), toggle(Smoothing, "SMOOTHING")}},
     {60, 60, 38}},
    {"GLOBAL", Side::Dark, 2, {
        {knob(Level, "LEVEL"), knob(Tempo, "TEMPO"), toggle(SyncMPC, "SYNC MPC")},
        {toggle(KillDry, "KILL DRY"), toggle(Trails, "TRAILS"), toggle(Glide, "GLIDE")}},
     {60, 38}},
    {"BENT", Side::Board, 3, {
        {knob(Wander, "Wander"), knob(BitRot, "Bit Rot"), knob(Starve, "Starve")},
        {knob(Splice, "Splice"), knob(Hum, "Hum"), knob(Leak, "Leak")},
        {choice(Word, "Word", "Float", "12 bit", "8 bit"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec triadz {&theme, pages, 4, Params, Tap, {{-1, Pitch1}, {Engage, -1}}};
KIT_PANEL(triadz)

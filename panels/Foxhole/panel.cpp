// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Foxhole, GreasyCratez's effect: a pedal that grabs a grain and repeats it. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Size, Preamp, Duration, Mix, PitchMode, Threshold, Stomp, Expression, ExpSize, ExpDuration,
             ExpPitch, ExpThresh, Filter, Tone, Reso, Hold, Capture, Trails, Reverse, Spread, Grain, Sync, BitRot,
             Crystal, Scatter, Loopback, Sag, Ghost, RAM, Bend, Params };

const Theme theme {
    {rgb(184, 178, 162), rgb(154, 148, 132), rgb(32, 28, 26), rgb(51, 47, 43), rgb(160, 48, 32), rgb(255, 255, 255)},
    {rgb(92, 88, 79), rgb(60, 57, 51), rgb(246, 244, 240), rgb(202, 199, 194), rgb(240, 136, 104), rgb(20, 18, 22)},
    {rgb(66, 90, 76), rgb(26, 38, 32), rgb(16, 24, 20), rgb(228, 238, 230), rgb(204, 218, 208), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(60, 60, 62), rgb(34, 34, 36), rgb(12, 12, 14), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 80, 64),
    &wordmark, rgb(156, 212, 238), rgb(42, 38, 34)};

const Page pages[] {
    {"PEDAL", Side::Face, 3, {
        {knob(Size, "SIZE"), knob(Duration, "DURATION"), list(PitchMode, "PITCH MODE")},
        {knob(Preamp, "PREAMP"), knob(Mix, "MIX"), knob(Threshold, "THRESHOLD")},
        {none(), wordmark_of("FOXHOLE"), foot(Stomp, "STOMP", true)}},
     {60, 60, 42}},
    {"OURS", Side::Dark, 4, {
        {knob(Grain, "GRAIN"), knob(Reverse, "REVERSE"), knob(Spread, "SPREAD")},
        {knob(Level, "LEVEL"), knob(Expression, "EXPRESSION"), none()},
        {toggle(Hold, "HOLD"), toggle(Trails, "TRAILS"), toggle(Sync, "SYNC")},
        {toggle(Capture, "CAPTURE"), none(), none()}},
     {60, 60, 38, 38}},
    {"EXP", Side::Dark, 3, {
        {knob(ExpSize, "EXP SIZE"), knob(ExpDuration, "EXP DURATION"), knob(ExpPitch, "EXP PITCH")},
        {knob(ExpThresh, "EXP THRESH"), knob(Tone, "TONE"), knob(Reso, "RESO")},
        {list(Filter, "FILTER"), none(), none()}},
     {60, 60, 44}},
    {"BENT", Side::Board, 3, {
        {knob(BitRot, "Bit Rot"), knob(Crystal, "Crystal"), knob(Scatter, "Scatter")},
        {knob(Loopback, "Loopback"), knob(Sag, "Sag"), knob(Ghost, "Ghost")},
        {choice(RAM, "RAM", "16 bit", "12 bit", "8 bit"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec foxhole {&theme, pages, 4, Params, Stomp, {{-1, Size}, {Stomp, -1}}};
KIT_PANEL(foxhole)

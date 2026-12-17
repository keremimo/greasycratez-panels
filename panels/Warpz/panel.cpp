// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Warpz, GreasyCratez's effect: a tape stop, rewind, stretch and loop. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Speed, Time, Pitch, Blend, Rand, HoldMode, Direction, HoldML, OnML, Hold, On, Drift, LoopDecay,
             Semitone, Glide, Expression, Splice, Sync, HoldStyle, Ramp, Capstan, Pinch, Azimuth, Bias, Sand, Leak,
             Rails, Bend, Params };

const Theme theme {
    {rgb(84, 86, 90), rgb(58, 60, 64), rgb(248, 248, 248), rgb(191, 192, 193), rgb(240, 216, 32), rgb(20, 18, 22)},
    {rgb(40, 40, 42), rgb(20, 20, 22), rgb(246, 244, 240), rgb(177, 176, 173), rgb(240, 216, 32), rgb(20, 18, 22)},
    {rgb(184, 180, 16), rgb(56, 54, 6), rgb(30, 29, 4), rgb(252, 254, 240), rgb(244, 240, 190), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(56, 56, 58), rgb(30, 30, 32), rgb(8, 8, 10), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(80, 160, 255),
    &wordmark, rgb(248, 248, 248), rgb(248, 248, 248), Art::Band, rgb(42, 42, 44), rgb(240, 216, 32)};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Speed, "SPEED"), knob(Time, "TIME"), knob(Pitch, "PITCH")},
        {knob(Blend, "BLEND"), knob(Rand, "RAND"), knob(Splice, "SPLICE")},
        {choice(HoldMode, "HOLD MODE", "NEXT", "REPLACE", "OVERDUB"), choice(Direction, "DIRECTION", "REV", "ALT", "FWD"), choice(HoldStyle, "HOLD STYLE", "PEDAL", "GATE")},
        {foot(Hold, "HOLD", true), wordmark_of("WARPZ"), foot(On, "ON", true)}},
     {60, 60, 38, 42}},
    {"MORE", Side::Dark, 4, {
        {knob(Expression, "EXPRESSION"), knob(Ramp, "RAMP"), knob(LoopDecay, "LOOP DECAY")},
        {knob(Semitone, "SEMITONE"), knob(Glide, "GLIDE"), knob(Level, "LEVEL")},
        {choice(HoldML, "HOLD SWITCH", "MOMENT", "LATCH"), choice(OnML, "ON SWITCH", "MOMENT", "LATCH"), none()},
        {toggle(Drift, "DRIFT"), toggle(Sync, "SYNC"), none()}},
     {60, 60, 38, 38}},
    {"BENT", Side::Board, 3, {
        {knob(Capstan, "Capstan"), knob(Pinch, "Pinch"), knob(Azimuth, "Azimuth")},
        {knob(Bias, "Bias"), knob(Sand, "Sand"), knob(Leak, "Leak")},
        {choice(Rails, "Rails", "9V", "6V", "Starve"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec warpz {&theme, pages, 3, Params, Hold, {{-1, Speed}, {On, -1}}};
KIT_PANEL(warpz)

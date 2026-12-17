// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Swoopz, GreasyCratez's effect: a treadle pitch shifter. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Treadle, Mode, Engine, Mix, Rise, Fall, Curve, Quantize, Heel, Toe, Tone, Kick, Engage, Motion,
             Rate, Shape, Depth, Rec, Length, Step1, Step2, Step3, Step4, Step5, Step6, Step7, Step8, Sag, Spring,
             Splice, Clock, Flutter, Spiral, Tracker, Bend, Params };

const Theme theme {
    {rgb(192, 52, 48), rgb(146, 32, 32), rgb(255, 248, 240), rgb(243, 219, 212), rgb(44, 10, 10), rgb(255, 255, 255)},
    {rgb(40, 40, 42), rgb(20, 20, 22), rgb(246, 244, 240), rgb(177, 176, 173), rgb(240, 96, 88), rgb(20, 18, 22)},
    {rgb(152, 128, 62), rgb(58, 46, 18), rgb(34, 27, 10), rgb(252, 246, 228), rgb(242, 234, 208), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(56, 56, 58), rgb(30, 30, 32), rgb(8, 8, 10), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 64, 48),
    &wordmark, rgb(40, 8, 10), rgb(240, 112, 104), Art::Lines, rgb(255, 240, 232), rgb(112, 20, 20)};

const Page pages[] {
    {"PEDAL", Side::Face, 3, {
        {knob(Treadle, "TREADLE"), knob(Mix, "MIX"), knob(Tone, "TONE")},
        {list(Mode, "MODE"), choice(Engine, "ENGINE", "CLASSIC", "CHORDS"), list(Quantize, "QUANTIZE")},
        {foot(Kick, "KICK", false), wordmark_of("SWOOPZ"), foot(Engage, "ENGAGE", true)}},
     {60, 44, 42}},
    {"SWOOP", Side::Dark, 2, {
        {knob(Rise, "RISE"), knob(Fall, "FALL"), list(Curve, "CURVE")},
        {knob(Heel, "HEEL"), knob(Toe, "TOE"), knob(Level, "LEVEL")}},
     {60, 60}},
    {"MOTION", Side::Dark, 3, {
        {knob(Depth, "DEPTH"), knob(Length, "LENGTH"), none()},
        {list(Motion, "MOTION"), list(Rate, "RATE"), list(Shape, "SHAPE")},
        {toggle(Rec, "REC"), none(), none()}},
     {60, 44, 38}},
    {"STEPS", Side::Dark, 3, {
        {knob(Step1, "STEP 1"), knob(Step2, "STEP 2"), knob(Step3, "STEP 3")},
        {knob(Step4, "STEP 4"), knob(Step5, "STEP 5"), knob(Step6, "STEP 6")},
        {knob(Step7, "STEP 7"), knob(Step8, "STEP 8"), none()}},
     {56, 56, 56}, -1, nullptr, 32, nullptr, false, Step1, 8},
    {"BENT", Side::Board, 3, {
        {knob(Sag, "Sag"), knob(Spring, "Spring"), knob(Splice, "Splice")},
        {knob(Clock, "Clock"), knob(Flutter, "Flutter"), knob(Spiral, "Spiral")},
        {knob(Tracker, "Tracker"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec swoopz {&theme, pages, 5, Params, Engage, {{-1, Treadle}, {Engage, -1}}};
KIT_PANEL(swoopz)

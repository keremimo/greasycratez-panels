// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Bugz, GreasyCratez's effect: a six-mode glitch box with a four-step sequencer. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Volume, Mode, ASamp, BParam1, XParam2, YParam3, Mix, Pitch, PMix, Tone, Engage, Run, StepA, StepB, StepC,
             StepD, Rate, Glide, Space, Trig, Target, Pattern, Sync, Rot, Stick, Leak, Skew, Fuse, Fold, Gen, Bend,
             Params };

const Theme theme {
    {rgb(198, 198, 196), rgb(176, 176, 174), rgb(26, 26, 28), rgb(68, 68, 69), rgb(168, 48, 56), rgb(255, 255, 255)},
    {rgb(42, 44, 48), rgb(22, 24, 28), rgb(246, 244, 240), rgb(178, 177, 175), rgb(143, 208, 196), rgb(20, 18, 22)},
    {rgb(20, 130, 134), rgb(6, 52, 56), rgb(4, 30, 34), rgb(228, 252, 250), rgb(190, 232, 228), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(58, 58, 60), rgb(34, 34, 36), rgb(12, 12, 14), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(200, 255, 80),
    &wordmark, rgb(255, 255, 255), rgb(92, 20, 32), Art::Band, rgb(168, 48, 56), rgb(232, 200, 80)};

const Page pages[] {
    {"PEDAL", Side::Face, 3, {
        {knob(ASamp, "A"), knob(BParam1, "B"), knob(XParam2, "X")},
        {knob(YParam3, "Y"), list(Mode, "MODE"), knob(Mix, "MIX")},
        {foot(Run, "RUN", true), wordmark_of("BUGZ"), foot(Engage, "BYPASS", true)}},
     {60, 60, 42}},
    {"ALT", Side::Dark, 2, {
        {knob(Pitch, "PITCH"), knob(PMix, "P.MIX"), knob(Tone, "TONE")},
        {knob(Volume, "VOLUME"), none(), none()}},
     {60, 60}},
    {"STEPS", Side::Dark, 2, {
        {knob(StepA, "STEP A"), knob(StepB, "STEP B"), knob(StepC, "STEP C")},
        {knob(StepD, "STEP D"), knob(Space, "SPACE"), knob(Glide, "GLIDE")}},
     {60, 60}, -1, nullptr, 32, nullptr, false, StepA, 4},
    {"SEQ", Side::Dark, 2, {
        {knob(Rate, "RATE"), list(Pattern, "PATTERN"), list(Target, "TARGET")},
        {list(Trig, "TRIG"), toggle(Sync, "SYNC"), none()}},
     {60, 44}},
    {"BENT", Side::Board, 3, {
        {knob(Rot, "Rot"), knob(Stick, "Stick"), knob(Leak, "Leak")},
        {knob(Skew, "Skew"), knob(Fuse, "Fuse"), knob(Fold, "Fold")},
        {choice(Gen, "Gen", "Stock", "Shuffle", "Drunk"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec bugz {&theme, pages, 5, Params, Engage, {{-1, Mode}, {Engage, -1}}};
KIT_PANEL(bugz)

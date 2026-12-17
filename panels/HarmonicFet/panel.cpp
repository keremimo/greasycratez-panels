// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// HarmonicFet, GreasyCratez's effect: a generator of second and third harmonics. Colours and order from its own skin.
#include "../../kit/panel.h"
using namespace kit;
namespace {
enum : int { Output, Input, Mix, P2ndHarmonic, P2ndDrive, P2ndLevel, P2ndShape, P2ndFocus, P2ndWorksOn, P3rdHarmonic,
             P3rdDrive, P3rdLevel, P3rdShape, P3rdFocus, P3rdWorksOn, SignalPath, StereoMode, ListenTo, Quality,
             GateBias, Rectify, Ring, Regen, Body, Bloom, Rail, Bend, Params };

const Theme theme {
    {rgb(244, 176, 44), rgb(216, 140, 20), rgb(32, 24, 12), rgb(72, 51, 16), rgb(28, 76, 148), rgb(255, 255, 255)},
    {rgb(76, 52, 16), rgb(46, 31, 8), rgb(246, 244, 240), rgb(187, 179, 167), rgb(248, 192, 80), rgb(20, 18, 22)},
    {rgb(156, 108, 28), rgb(56, 36, 6), rgb(28, 19, 5), rgb(248, 234, 204), rgb(238, 218, 176), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(58, 56, 52), rgb(32, 32, 28), rgb(10, 10, 8), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 64, 48),
    nullptr, 0, 0, Art::Frame, rgb(32, 24, 12), rgb(216, 140, 20)};

const Page pages[] {
    {"2ND", Side::Face, 2, {
        {knob(P2ndDrive, "DRIVE"), knob(P2ndLevel, "LEVEL"), knob(P2ndShape, "SHAPE")},
        {list(P2ndFocus, "FOCUS"), choice(P2ndWorksOn, "WORKS ON", "BOTH", "L/MID", "R/SIDE"), toggle(P2ndHarmonic, "IN")}},
     {60, 44}, P2ndHarmonic},
    {"3RD", Side::Face, 2, {
        {knob(P3rdDrive, "DRIVE"), knob(P3rdLevel, "LEVEL"), knob(P3rdShape, "SHAPE")},
        {list(P3rdFocus, "FOCUS"), choice(P3rdWorksOn, "WORKS ON", "BOTH", "L/MID", "R/SIDE"), toggle(P3rdHarmonic, "IN")}},
     {60, 44}, P3rdHarmonic},
    {"OUTPUT", Side::Face, 3, {
        {knob(Input, "INPUT"), knob(Mix, "MIX"), knob(Output, "OUTPUT")},
        {list(ListenTo, "LISTEN TO"), choice(StereoMode, "STEREO MODE", "L / R", "MID / SIDE"), none()},
        {choice(SignalPath, "SIGNAL PATH", "PARALLEL", "SERIAL"), choice(Quality, "QUALITY", "ECO", "HQ 2X"), none()}},
     {60, 44, 38}},
    {"BENT", Side::Board, 3, {
        {knob(GateBias, "Gate Bias"), knob(Rectify, "Rectify"), knob(Ring, "Ring")},
        {knob(Regen, "Regen"), knob(Body, "Body"), knob(Bloom, "Bloom")},
        {choice(Rail, "Rail", "18V", "9V", "Starve"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec harmonicfet {&theme, pages, 4, Params, P2ndHarmonic, {{-1, P2ndDrive}, {P2ndHarmonic, -1}}};
KIT_PANEL(harmonicfet)

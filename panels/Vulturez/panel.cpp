// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Vulturez, GreasyCratez's effect: an EQ, preamp and filter. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Volume, Gain, Freq, Bass, Mids, LPF, BassTog, MidsTog, LPFTog, Drive, Preset, Engage, Ramp, ClockDiv,
             MIDIClock, Expression, ExpActive, DriveTone, Spread, RampFreq, RampVolume, RampBass, RampMids, RampLPF,
             Bounce, Buffer, MoToByp, DirFreq, DirVolume, DirBass, DirMids, DirLPF, DriveMode, ResetMode, Sweep,
             MIDICh, SaveLeft, SaveRight, Rail, Slew, Crackle, Bleed, Drift, Bias, LPFCap, Bend, Params };

const Theme theme {
    {rgb(236, 232, 220), rgb(208, 204, 192), rgb(22, 26, 26), rgb(86, 87, 84), rgb(28, 104, 96), rgb(255, 255, 255)},
    {rgb(44, 56, 56), rgb(24, 32, 32), rgb(246, 244, 240), rgb(178, 180, 177), rgb(120, 208, 184), rgb(20, 18, 22)},
    {rgb(16, 66, 72), rgb(6, 28, 32), rgb(5, 19, 23), rgb(206, 224, 224), rgb(178, 206, 208), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(56, 56, 58), rgb(30, 30, 32), rgb(8, 8, 10), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(96, 255, 144),
    &wordmark, rgb(22, 26, 26), rgb(22, 26, 26)};

const Dip dips[16] {
    {RampFreq, "FREQ", "Ramp and expression move FREQ"},
    {RampVolume, "VOLUME", "Ramp and expression move VOLUME"},
    {RampBass, "BASS", "Ramp and expression move BASS"},
    {RampMids, "MIDS", "Ramp and expression move MIDS"},
    {RampLPF, "LPF", "Ramp and expression move LPF"},
    {Bounce, "BOUNCE", "On: back and forth. Off: one ramp each time"},
    {Buffer, "BUFFER", "Does nothing here: the pedal's own buffered bypass"},
    {MoToByp, "MOTOBYP", "Momentary on the pedal; here the switch latches"},
    {DirFreq, "FREQ", "Which way the ramp moves FREQ", "RISE", "FALL"},
    {DirVolume, "VOLUME", "Which way the ramp moves VOLUME", "RISE", "FALL"},
    {DirBass, "BASS", "Which way the ramp moves BASS", "RISE", "FALL"},
    {DirMids, "MIDS", "Which way the ramp moves MIDS", "RISE", "FALL"},
    {DirLPF, "LPF", "Which way the ramp moves LPF", "RISE", "FALL"},
    {DriveMode, "DRIVE", "HOLD: the DRIVE switch holds the ramp instead", "DRIVE", "HOLD"},
    {ResetMode, "RESET", "HOLD: ramps while held. RESET: starts again on a press", "HOLD", "RESET"},
    {Sweep, "SWEEP", "Bottom: 0 to the knob. Top: the knob to full", "BOTTOM", "TOP"}};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Gain, "GAIN"), knob(Freq, "FREQ"), knob(Volume, "VOLUME")},
        {knob(Bass, "BASS"), knob(Mids, "MIDS"), knob(LPF, "LPF")},
        {choice(BassTog, "BASS TOG", "SMALL", "MODERATE", "BIG"), choice(MidsTog, "MIDS TOG", "WIDE", "FOCUSED", "NARROW"), choice(LPFTog, "LPF TOG", "1-POLE", "2-POLE", "RESONANT")},
        {foot(Drive, "DRIVE", true), wordmark_of("VULTUREZ"), foot(Engage, "BYPASS", true)}},
     {60, 60, 38, 42}},
    {"HIDDEN", Side::Dark, 4, {
        {knob(Ramp, "RAMP"), knob(DriveTone, "DRIVE TONE"), knob(Spread, "SPREAD")},
        {list(ClockDiv, "CLOCK DIV"), knob(Expression, "EXPRESSION"), knob(MIDICh, "MIDI CH")},
        {choice(MIDIClock, "MIDI CLOCK", "IGNORE", "FOLLOW"), toggle(ExpActive, "EXP ON"), choice(Preset, "PRESET", "L", "LIVE", "R")},
        {toggle(SaveLeft, "SAVE L"), toggle(SaveRight, "SAVE R"), none()}},
     {60, 60, 38, 38}},
    {"DIPS", Side::Dips, 0, {}, {}},
    {"BENT", Side::Board, 3, {
        {knob(Rail, "Rail"), knob(Slew, "Slew"), knob(Crackle, "Crackle")},
        {knob(Bleed, "Bleed"), knob(Drift, "Drift"), knob(Bias, "Bias")},
        {choice(LPFCap, "LPF Cap", "Stock", "Fat", "Tiny"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec vulturez {&theme, pages, 4, Params, Drive, {{-1, Freq}, {Engage, -1}}, dips, {"ASSIGN", "DIRECTION"}};
KIT_PANEL(vulturez)

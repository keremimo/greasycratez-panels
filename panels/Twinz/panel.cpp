// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Twinz, GreasyCratez's effect: a two-channel overdrive with a treble booster. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Gain1, Tone1, Vol1, Mode1, Gain2, Tone2, Vol2, Mode2, Presence1, Presence2, Treble, Ch1On, Ch2On,
             Preset, ExpVol1, ExpVol2, ExpGain1, ExpGain2, ExpTone1, ExpTone2, Sweep, Polarity, HiGain1, HiGain2,
             MotoByp1, MotoByp2, PresLink1, PresLink2, Master, Bank, Impedance, TBOutput, TBBias, Expression,
             ExpActive, MIDICh, SaveLeft, SaveRight, Ch1Hold, Ch2Hold, Starve, Velcro, Octave, Squeal, Touch,
             ColdJoint, Diodes, Bend, Params };

const Theme theme {
    {rgb(140, 44, 116), rgb(104, 28, 86), rgb(255, 255, 255), rgb(212, 185, 206), rgb(248, 184, 56), rgb(20, 18, 22)},
    {rgb(72, 24, 56), rgb(42, 12, 34), rgb(246, 244, 240), rgb(186, 172, 178), rgb(248, 184, 56), rgb(20, 18, 22)},
    {rgb(14, 88, 90), rgb(6, 36, 38), rgb(5, 22, 23), rgb(204, 232, 228), rgb(178, 218, 214), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(208, 72, 96), rgb(160, 28, 52), rgb(72, 8, 20), rgb(248, 208, 112), rgb(42, 4, 16)},
    rgb(255, 176, 96),
    &wordmark, rgb(255, 255, 255), rgb(72, 12, 56)};

const Dip dips[16] {
    {Bank, "BANK", "The preset switch reaches slots 3 and 4"},
    {Master, "MASTER", "VOL 2 sets the output; VOL 1 only with both on"},
    {PresLink2, "P LINK 2", "TONE 2 turns PRESENCE 2 up too"},
    {PresLink1, "P LINK 1", "TONE 1 turns PRESENCE 1 up too"},
    {MotoByp2, "MOTOBYP 2", "The channel 2 switch works while it is held"},
    {MotoByp1, "MOTOBYP 1", "The channel 1 switch works while it is held"},
    {HiGain2, "HI GAIN 2", "About 25 % more gain on channel 2"},
    {HiGain1, "HI GAIN 1", "About 25 % more gain on channel 1"},
    {Polarity, "POLARITY", "Which way EXPRESSION moves the knobs", "FALL", "RISE"},
    {Sweep, "SWEEP", "Bottom: 0 to the knob. Top: the knob to full", "BOTTOM", "TOP"},
    {ExpTone2, "TONE 2", "Ramp and expression move TONE 2"},
    {ExpTone1, "TONE 1", "Ramp and expression move TONE 1"},
    {ExpGain2, "GAIN 2", "Ramp and expression move GAIN 2"},
    {ExpGain1, "GAIN 1", "Ramp and expression move GAIN 1"},
    {ExpVol2, "VOL 2", "Ramp and expression move VOL 2"},
    {ExpVol1, "VOL 1", "Ramp and expression move VOL 1"}};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Gain2, "GAIN 2"), knob(Vol2, "VOL 2"), knob(Gain1, "GAIN 1")},
        {knob(Tone2, "TONE 2"), knob(Vol1, "VOL 1"), knob(Tone1, "TONE 1")},
        {choice(Mode2, "MODE 2", "BOOST", "OD", "DIST"), choice(Treble, "TREBLE", "BRIGHT", "OFF", "CLASSIC"), choice(Mode1, "MODE 1", "DIST", "OD", "BOOST")},
        {foot(Ch2On, "CHANNEL 2", true), wordmark_of("TWINZ"), foot(Ch1On, "CHANNEL 1", true)}},
     {60, 60, 38, 42}},
    {"HIDDEN", Side::Dark, 3, {
        {knob(Presence2, "PRESENCE 2"), knob(Impedance, "IMPEDANCE"), knob(Presence1, "PRESENCE 1")},
        {knob(TBBias, "TB BIAS"), knob(TBOutput, "TB OUTPUT"), knob(Level, "LEVEL")},
        {toggle(Ch2Hold, "CH 2 HOLD"), none(), toggle(Ch1Hold, "CH 1 HOLD")}},
     {60, 60, 38}},
    {"MIDI", Side::Dark, 2, {
        {knob(Expression, "EXPRESSION"), knob(MIDICh, "MIDI CH"), choice(Preset, "PRESET", "L", "LIVE", "R")},
        {toggle(ExpActive, "EXP ON"), toggle(SaveLeft, "SAVE L"), toggle(SaveRight, "SAVE R")}},
     {60, 38}},
    {"DIPS", Side::Dips, 0, {}, {}},
    {"BENT", Side::Board, 3, {
        {knob(Starve, "Starve"), knob(Velcro, "Velcro"), knob(Octave, "Octave")},
        {knob(Squeal, "Squeal"), knob(Touch, "Touch"), knob(ColdJoint, "Cold Joint")},
        {choice(Diodes, "Diodes", "Si", "Ge", "LED"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec twinz {&theme, pages, 5, Params, Ch1On, {{-1, Gain1}, {Ch1On, -1}}, dips, {"CUSTOMIZE", "CONTROL"}};
KIT_PANEL(twinz)

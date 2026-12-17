// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// The Lost Hertz, GreasyCratez's effect: data loss: spectral artifacts, lost packets and a codec. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Filter, Freq, Slope, Freeze, Global, Speed, Packets, FreezeSolid, Verb, Loss, Mode, Engage, Mix, Output,
             Gate, Codec, Bitrate, Bandwidth, Algorithm, Conceal, Drop, DropMode, Disorder, Crunch, CrunchFreq,
             CrunchWidth, Noise, NoiseColor, Regen, RegenTime, RegenFdbk, RegenSync, RampFilter, RampFreq, RampSpeed,
             RampLoss, RampVerb, Bounce, Sweep, RampSync, MISO, Spread, Trails, PrePost, Slow, Invert, AllWet,
             GateThresh, LimitThresh, RampRate, Input, Freezer, AutoGain, Weighting, Stereo, VerbDecay, LossGain,
             BitFlip, HeaderHit, Wound, Sled, PreEcho, Swing, Bins, Bend, Params };

const Theme theme {
    {rgb(248, 188, 208), rgb(228, 156, 184), rgb(92, 12, 52), rgb(121, 44, 81), rgb(176, 20, 88), rgb(255, 255, 255)},
    {rgb(128, 28, 80), rgb(84, 16, 52), rgb(246, 244, 240), rgb(201, 173, 184), rgb(255, 168, 204), rgb(20, 18, 22)},
    {rgb(94, 18, 54), rgb(40, 6, 22), rgb(26, 4, 14), rgb(236, 200, 216), rgb(230, 186, 206), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Smooth, rgb(255, 252, 252), rgb(236, 220, 228), rgb(176, 148, 164), rgb(56, 16, 31), rgb(160, 80, 120)},
    rgb(255, 64, 64),
    &wordmark, rgb(176, 20, 88), rgb(176, 20, 88)};

const Dip dips[16] {
    {RampFilter, "FILTER", "Ramp and expression move FILTER"},
    {RampFreq, "FREQ", "Ramp and expression move FREQ"},
    {RampSpeed, "SPEED", "Ramp and expression move SPEED"},
    {RampLoss, "LOSS", "Ramp and expression move LOSS"},
    {RampVerb, "VERB", "Ramp and expression move VERB"},
    {Bounce, "BOUNCE", "On: back and forth. Off: one ramp each time"},
    {Sweep, "SWEEP", "The ramp goes to the bottom or top of the range", "BOTTOM", "TOP"},
    {RampSync, "RAMP SYNC", "The ramp follows the MPC tempo"},
    {MISO, "MISO", "Mono in, stereo out"},
    {Spread, "SPREAD", "Drop-outs alternate between left and right"},
    {Trails, "TRAILS", "The tails go on after bypass"},
    {PrePost, "PRE/POST", "The reverb first, or at the end", "PRE", "POST"},
    {Slow, "SLOW", "Four times longer frames: bigger, darker, later"},
    {Invert, "INVERT", "The filter cuts the band"},
    {AllWet, "ALL WET", "VERB becomes the dry / wet mix of the reverb"},
    {-1, "", ""}};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Filter, "FILTER"), knob(Global, "GLOBAL"), knob(Verb, "VERB")},
        {knob(Freq, "FREQ"), knob(Speed, "SPEED"), knob(Loss, "LOSS")},
        {choice(Slope, "SLOPE", "6 DB", "24 DB", "96 DB"), choice(Packets, "PACKETS", "REPEAT", "CLEAN", "LOSS"), choice(Mode, "MODE", "INVERSE", "STD", "JITTER")},
        {foot(Freeze, "FREEZE", true), wordmark_of("THE LOST HERTZ"), foot(Engage, "BYPASS", true)}},
     {60, 60, 38, 42}},
    {"HIDDEN", Side::Dark, 3, {
        {knob(GateThresh, "GATE THRESH"), knob(Freezer, "FREEZER"), knob(VerbDecay, "VERB DECAY")},
        {knob(LimitThresh, "LIMIT THRESH"), knob(AutoGain, "AUTO GAIN"), knob(LossGain, "LOSS GAIN")},
        {choice(Stereo, "STEREO", "STEREO", "JOINT", "MONO"), choice(Weighting, "WEIGHTING", "DARK", "NEUTRAL", "BRIGHT"), toggle(FreezeSolid, "FREEZE SOLID")}},
     {60, 60, 38}},
    {"OUTPUT", Side::Dark, 2, {
        {knob(Mix, "MIX"), knob(Output, "OUTPUT"), knob(Input, "INPUT")},
        {knob(RampRate, "RAMP RATE"), toggle(Gate, "GATE"), toggle(Codec, "CODEC")}},
     {60, 60}},
    {"CODEC", Side::Dark, 4, {
        {knob(Bitrate, "BITRATE"), knob(Drop, "DROP"), knob(Disorder, "DISORDER")},
        {knob(Regen, "REGEN"), knob(RegenTime, "REGEN TIME"), knob(RegenFdbk, "REGEN FDBK")},
        {list(Bandwidth, "BANDWIDTH"), choice(DropMode, "DROP MODE", "RANDOM", "SMOOTH", "REPEAT"), choice(Algorithm, "ALGORITHM", "VOICE", "MUSIC")},
        {toggle(Conceal, "CONCEAL"), toggle(RegenSync, "REGEN SYNC"), none()}},
     {59, 59, 44, 38}},
    {"CRUNCH", Side::Dark, 2, {
        {knob(Crunch, "CRUNCH"), knob(CrunchFreq, "CRUNCH FREQ"), knob(CrunchWidth, "CRUNCH WIDTH")},
        {knob(Noise, "NOISE"), knob(NoiseColor, "NOISE COLOR"), none()}},
     {60, 60}},
    {"DIPS", Side::Dips, 0, {}, {}},
    {"BENT", Side::Board, 3, {
        {knob(BitFlip, "Bit Flip"), knob(HeaderHit, "Header Hit"), knob(Wound, "Wound")},
        {knob(Sled, "Sled"), knob(PreEcho, "Pre-Echo"), knob(Swing, "Swing")},
        {choice(Bins, "Bins", "Norm", "Flip", "Mirr"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec thelosthertz {&theme, pages, 7, Params, Freeze, {{-1, Loss}, {Engage, -1}}, dips, {"RAMP", "CUSTOMIZE"}};
KIT_PANEL(thelosthertz)

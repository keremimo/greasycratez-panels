// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Old Habits, GreasyCratez's effect: an echo with three minutes of memory. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Modify, ModNumber, Tap, Repeats, Spread, ModBank, Preset, Size, Scan, Mode, Engage, RampSpeed,
             DryKillType, MIDIClock, ScanHold, Glide, MemoryDry, Ramping, Clear, Expression, Trails, ExpActive, Loop,
             Manual, Collect, DryKill, Always, Latch, Wipe, Sweep, Polarity, RampRepeats, RampSize, RampModify,
             RampSpread, RampScan, Bounce, Random, Shape, MIDICh, SaveLeft, SaveRight, TapLED, PresetLED, BypassLED,
             Rot, BitStick, AddrXOR, Ghost, Splice, Leak, RAM, Bend, Params };

const Theme theme {
    {rgb(248, 204, 40), rgb(228, 176, 16), rgb(28, 28, 40), rgb(83, 70, 37), rgb(28, 76, 156), rgb(255, 255, 255)},
    {rgb(28, 44, 100), rgb(16, 26, 64), rgb(246, 244, 240), rgb(174, 177, 189), rgb(128, 168, 240), rgb(20, 18, 22)},
    {rgb(22, 40, 92), rgb(10, 18, 44), rgb(7, 12, 30), rgb(196, 206, 232), rgb(176, 190, 226), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Smooth, rgb(252, 252, 250), rgb(220, 220, 216), rgb(160, 160, 156), rgb(24, 24, 24), rgb(112, 96, 32)},
    rgb(255, 80, 64),
    &wordmark, rgb(248, 120, 168), rgb(28, 36, 80)};

const Dip dips[16] {
    {Polarity, "POLARITY", "The ramp's direction", "RISE", "FALL"},
    {Sweep, "SWEEP", "Bottom: 0 to the knob. Top: the knob to full", "BOTTOM", "TOP"},
    {Wipe, "WIPE", "No echo: you hear the memory directly"},
    {Latch, "LATCH", "Saved only: the hold keys always latch here"},
    {Always, "ALWAYS", "The memory records while bypassed too"},
    {DryKill, "DRY KILL", "No dry signal; DRY KILL TYPE says when"},
    {Collect, "COLLECT", "The memory overdubs: new on top of old"},
    {Manual, "MANUAL", "SCAN sets a fixed place in the memory"},
    {Shape, "SHAPE", "With RANDOM: alone square, both stepped random"},
    {Random, "RANDOM", "Smooth random ramp; with SHAPE, stepped"},
    {Bounce, "BOUNCE", "On: back and forth. Off: one ramp each time"},
    {RampScan, "SCAN", "Ramp and expression move SCAN"},
    {RampSpread, "SPREAD", "Ramp and expression move SPREAD"},
    {RampModify, "MODIFY", "Ramp and expression move MODIFY"},
    {RampSize, "SIZE", "Ramp and expression move SIZE"},
    {RampRepeats, "REPEATS", "Ramp and expression move REPEATS"}};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Level, "LEVEL"), knob(Repeats, "REPEATS"), knob(Size, "SIZE")},
        {knob(Modify, "MODIFY"), knob(Spread, "SPREAD"), knob(Scan, "SCAN")},
        {choice(ModNumber, "MOD NUMBER", "1", "2", "3"), choice(ModBank, "MOD BANK", "A", "OFF", "B"), choice(Mode, "MODE", "IN", "OUT", "FEED")},
        {foot(Tap, "TAP", false), wordmark_of("OLD HABITS"), foot(Engage, "BYPASS", true)}},
     {60, 60, 38, 42}},
    {"HIDDEN", Side::Dark, 4, {
        {knob(RampSpeed, "RAMP SPEED"), knob(Glide, "GLIDE"), knob(Expression, "EXPRESSION")},
        {choice(DryKillType, "DRY KILL TYPE", "TRUE", "SERIES"), choice(MemoryDry, "MEMORY DRY", "OFF", "SCAN", "ON"), choice(Trails, "TRAILS", "OFF", "ON")},
        {choice(Ramping, "RAMPING", "STOP", "RUN"), choice(ExpActive, "EXP ON", "OFF", "ON"), choice(MIDIClock, "MIDI CLOCK", "IGNORE", "LISTEN")},
        {toggle(ScanHold, "SCAN HOLD"), toggle(Clear, "CLEAR"), toggle(Loop, "LOOP")}},
     {60, 38, 38, 38}},
    {"HOLD", Side::Dark, 2, {
        {knob(MIDICh, "MIDI CH"), choice(Preset, "PRESET", "L", "LIVE", "R"), none()},
        {toggle(SaveLeft, "SAVE L"), toggle(SaveRight, "SAVE R"), none()}},
     {60, 38}},
    {"DIPS", Side::Dips, 0, {}, {}},
    {"BENT", Side::Board, 3, {
        {knob(Rot, "Rot"), knob(BitStick, "Bit Stick"), knob(AddrXOR, "Addr XOR")},
        {knob(Ghost, "Ghost"), knob(Splice, "Splice"), knob(Leak, "Leak")},
        {choice(RAM, "RAM", "16", "12", "8"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec oldhabits {&theme, pages, 5, Params, Tap, {{-1, Size}, {Engage, -1}}, dips, {"CUSTOMIZE", "EXPRESSION / RAMP"}};
KIT_PANEL(oldhabits)

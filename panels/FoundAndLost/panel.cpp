// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Found & Lost, GreasyCratez's effect: two channels of twelve effect modes. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { WetVol, LTime, LModify, LMode, LOn, Mix, Blend, Routing, Preset, RTime, RModify, RMode, ROn, LAlt, Spill,
             RAlt, LEQ, Glue, REQ, DryKill, SpreadTo, ResType, LHold, RHold, RampLTime, RampLMod, RampBlend, RampRMod,
             RampRTime, Bounce, Sweep, Polarity, Miso, Spread, Latch, LSwap, RSwap, Unsync, Trails, Bank, Ramping,
             Expression, ExpActive, RampSpeed, Clock, Tempo, MIDICh, SaveLeft, SaveRight, Xtal, AddrSlip, Lost, Found,
             ModeHop, XTalk, Bits, Bend, Params };

const Theme theme {
    {rgb(140, 184, 144), rgb(112, 160, 120), rgb(18, 48, 30), rgb(27, 58, 38), rgb(28, 90, 52), rgb(255, 255, 255)},
    {rgb(20, 81, 58), rgb(12, 52, 38), rgb(246, 244, 240), rgb(172, 187, 179), rgb(204, 232, 88), rgb(20, 18, 22)},
    {rgb(40, 92, 62), rgb(12, 36, 26), rgb(6, 24, 16), rgb(214, 234, 200), rgb(184, 212, 176), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(70, 70, 74), rgb(42, 42, 46), rgb(14, 14, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(240, 255, 128),
    &wordmark, rgb(248, 248, 232), rgb(28, 74, 44), Art::Band, rgb(90, 140, 98), rgb(204, 232, 88)};

const Dip dips[16] {
    {RampLTime, "L TIME", "Ramp and expression move L TIME"},
    {RampLMod, "L MOD", "Ramp and expression move L MOD"},
    {RampBlend, "BLEND", "Ramp and expression move BLEND"},
    {RampRMod, "R MOD", "Ramp and expression move R MOD"},
    {RampRTime, "R TIME", "Ramp and expression move R TIME"},
    {Bounce, "BOUNCE", "On: back and forth. Off: one ramp at each switch-on"},
    {Sweep, "SWEEP", "Bottom: 0 to the knob. Top: the knob to full", "BOTTOM", "TOP"},
    {Polarity, "POLARITY", "The ramp's direction", "FWD", "REV"},
    {Miso, "MISO", "Mono in, stereo out"},
    {Spread, "SPREAD", "Stereo modes; SPREAD TO picks L, both or R"},
    {Latch, "LATCH", "Does nothing here: the HOLD keys always latch"},
    {LSwap, "L SWAP", "The left channel plays modes 4, 5 and 6"},
    {RSwap, "R SWAP", "The right channel plays modes 1, 2 and 3"},
    {Unsync, "UNSYNC", "The TIME knobs run free of the tempo"},
    {Trails, "TRAILS", "The tails go on after bypass"},
    {Bank, "BANK", "The preset switch recalls a second pair of slots"}};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(LTime, "L TIME"), knob(Mix, "MIX"), knob(RTime, "R TIME")},
        {knob(LModify, "L MODIFY"), knob(Blend, "BLEND"), knob(RModify, "R MODIFY")},
        {choice(LMode, "L MODE", "1", "2", "3"), choice(Routing, "ROUTING", "L>R", "L+R", "L<R"), choice(RMode, "R MODE", "4", "5", "6")},
        {foot(LOn, "LEFT", true), wordmark_of("FOUND & LOST"), foot(ROn, "RIGHT", true)}},
     {60, 60, 38, 42}},
    {"HIDDEN", Side::Dark, 4, {
        {knob(LAlt, "L ALT"), knob(Spill, "SPILL"), knob(RAlt, "R ALT")},
        {knob(LEQ, "L EQ"), knob(Glue, "GLUE"), knob(REQ, "R EQ")},
        {toggle(DryKill, "DRY KILL"), choice(SpreadTo, "SPREAD TO", "L", "BOTH", "R"), choice(ResType, "RES TYPE", "HYBRID", "CLEAN", "CLIPPED")},
        {toggle(LHold, "L HOLD"), knob(WetVol, "WET VOL"), toggle(RHold, "R HOLD")}},
     {54, 54, 38, 54}},
    {"MIDI", Side::Dark, 4, {
        {knob(Expression, "EXPRESSION"), knob(RampSpeed, "RAMP SPEED"), knob(Tempo, "TEMPO")},
        {knob(MIDICh, "MIDI CH"), choice(Preset, "PRESET", "L", "LIVE", "R"), none()},
        {choice(Ramping, "RAMPING", "STOP", "RUN"), choice(Clock, "CLOCK", "HOST", "FREE"), toggle(ExpActive, "EXP ON")},
        {toggle(SaveLeft, "SAVE L"), toggle(SaveRight, "SAVE R"), none()}},
     {60, 60, 38, 38}},
    {"DIPS", Side::Dips, 0, {}, {}},
    {"BENT", Side::Board, 3, {
        {knob(Xtal, "Xtal"), knob(AddrSlip, "Addr Slip"), knob(Lost, "Lost")},
        {knob(Found, "Found"), knob(ModeHop, "Mode Hop"), knob(XTalk, "X-Talk")},
        {choice(Bits, "Bits", "24", "12", "8"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec foundandlost {&theme, pages, 5, Params, LOn, {{-1, LTime}, {LOn, -1}}, dips, {"CONTROL", "CUSTOMIZE"}};
KIT_PANEL(foundandlost)

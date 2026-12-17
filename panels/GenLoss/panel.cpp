// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// GenLoss, GreasyCratez's tape machine. Grey-blue box with navy print and white caps; torn tape lines behind the
// footswitches.
#include "../../kit/panel.h"
using namespace kit;
namespace {
enum : int { Wow, Flutter, AuxMode, Aux, Volume, Saturate, Dry, Preset, Model, Failure, Noise, Engage,
             AuxOnset, Hiss, RampSpeed, MechNoise, InputGain, BypassType, Crinkle,
             DipWow, DipFlutter, DipSat, DipFailure, DipModel, DipBounce, DipRandom, DipSweep,
             DipPolarity, DipClassic, DipMiso, DipSpread, DipDryType, DipDropByp, DipSnagByp, DipHumByp,
             Ramping, Expression, ExpActive, MidiCh, SaveL, SaveR,
             BCapstan, BPinch, BAzimuth, BDemag, BWhack, BHeadSw, BBatt, Bend, NoiseGate, Params };

constexpr uint32_t navy = rgb(28, 42, 62);
const Theme theme {
    {rgb(176, 194, 212), rgb(118, 141, 166), navy, rgb(46, 64, 90), navy, rgb(236, 243, 250)},
    {rgb(46, 61, 84), rgb(26, 36, 54), rgb(226, 236, 247), rgb(158, 184, 212), rgb(158, 196, 236), rgb(18, 28, 44)},
    {rgb(44, 44, 50), rgb(18, 18, 22), rgb(8, 8, 10), rgb(214, 218, 226), rgb(176, 182, 194), rgb(196, 112, 52), rgb(226, 44, 40)},
    {Cap::Ridged, white, rgb(234, 237, 241), rgb(168, 178, 192), rgb(34, 46, 64), 0},
    rgb(255, 70, 60)};

void pedal(Canvas& g, const Shown&, const int* y, int rows) {
    g.rrect(6, float(y[0]), float(g.w() - 12), float(y[2] - y[0] - 1), 9, navy, 0.85f, 1.4f);
    unsigned n = 19; // the tape's torn lines, always the same ones
    for (int yy = y[rows - 1] - 4; yy < g.h(); yy += 3) {
        const float deep = float(yy - y[rows - 1] + 4) / float(g.h() - y[rows - 1] + 4);
        for (int x = 0; x < g.w();) {
            n = n * 1664525u + 1013904223u;
            const int run = 12 + int((n >> 10) % 70u), gap = 4 + int((n >> 20) % 40u);
            g.fill(x, yy, run, (n >> 28) & 1 ? 2 : 1, rgb(246, 249, 252), 0.18f + 0.4f * deep);
            x += run + gap;
        }
    }
    for (float cx : {float(g.w()) / 6 + 1, float(g.w()) * 5 / 6 + 1}) { // the reels
        const float cy = float(y[rows - 1]) + 14;
        g.disc(cx, cy, 21, rgb(140, 162, 186));
        g.ring(cx, cy, 21, 1.6f, rgb(246, 249, 252));
        for (int i = 0; i < 12; ++i) {
            const float a = float(i) * pi / 6;
            g.line(cx + std::sin(a) * 15.5f, cy - std::cos(a) * 15.5f, cx + std::sin(a) * 19, cy - std::cos(a) * 19, 1.4f, rgb(246, 249, 252));
        }
    }
}

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Wow, "WOW"), knob(Volume, "VOLUME"), knob(Model, "MODEL")},
        {knob(Flutter, "FLUTTER"), knob(Saturate, "SATURATE"), knob(Failure, "FAILURE")},
        {choice(AuxMode, "AUX", "STOP", "FILT", "FAIL"), choice(Dry, "DRY", "NONE", "SML", "UNI"), choice(Noise, "NOISE", "NONE", "MILD", "HVY")},
        {foot(Aux, "AUX", true), choice(Preset, "PRESET", "L", "LIVE", "R"), foot(Engage, "BYPASS", true)}},
     {60, 60, 38, 42}, -1, nullptr, 0, pedal},
    {"HIDDEN", Side::Dark, 3, {
        {knob(AuxOnset, "AUX ONSET"), knob(RampSpeed, "RAMP SPEED"), knob(BypassType, "BYPASS TYPE")},
        {knob(Hiss, "HISS LEVEL"), knob(MechNoise, "MECH NOISE"), knob(Crinkle, "CRINKLE / POP")},
        {none(), choice(InputGain, "INPUT GAIN", "LINE", "INST", "HIGH"), toggle(NoiseGate, "NOISE GATE")}},
     {74, 74, 50}},
    {"DIPS", Side::Dips, 0, {}, {}},
    {"BENT", Side::Board, 3, {
        {knob(BCapstan, "Capstan"), knob(BPinch, "Pinch"), knob(BAzimuth, "Azimuth")},
        {knob(BDemag, "Demag"), knob(BWhack, "Whack"), knob(BHeadSw, "Head Sw")},
        {choice(BBatt, "Batt", "9V", "6V", "3V"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
    {"MIDI", Side::Dark, 2, {
        {choice(Ramping, "RAMPING", "STOP", "RUN"), knob(Expression, "EXPRESSION"), list(MidiCh, "MIDI CH")},
        {toggle(ExpActive, "EXP ON"), toggle(SaveL, "SAVE L"), toggle(SaveR, "SAVE R")}},
     {110, 90}},
};
const Dip dips[16] {
    {DipWow, "WOW", "Ramp and expression move WOW"},
    {DipFlutter, "FLUTTER", "Ramp and expression move FLUTTER"},
    {DipSat, "SAT/GEN", "Ramp and expression move SATURATE"},
    {DipFailure, "FAIL/HP", "Ramp and expression move FAILURE"},
    {DipModel, "MODEL/LP", "Ramp and expression move MODEL"},
    {DipBounce, "BOUNCE", "On: keeps moving. Off: one ramp when engaged"},
    {DipRandom, "RANDOM", "Bounce jumps to random levels"},
    {DipSweep, "SWEEP", "Bottom: the knob is the top. Top: the knob is the bottom", "BOTTOM", "TOP"},
    {DipPolarity, "POLARITY", "Ramp and expression direction", "FORWARD", "REVERSE"},
    {DipClassic, "CLASSIC", "The first pedal: MODEL = LP, SATURATE = GEN, FAILURE = HP"},
    {DipMiso, "MISO", "Mono in, stereo out"},
    {DipSpread, "SPREAD", "Failures differ left and right"},
    {DipDryType, "DRY TYPE", "Dry also gets saturation, the model and the drops"},
    {DipDropByp, "DROP BYP", "No volume drops from FAILURE"},
    {DipSnagByp, "SNAG BYP", "No pitch snags from FAILURE"},
    {DipHumByp, "HUM BYP", "No mechanical noise, hiss only"},
};
} // namespace
constexpr Spec genloss {&theme, pages, 5, Params, Aux, {{Aux, AuxMode}, {Engage, Model}}, dips, {"CONTROL", "CUSTOMIZE"}};
KIT_PANEL(genloss)

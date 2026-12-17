// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Loopsy, GreasyCratez's effect: a looper with eight layers and twelve modifiers. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Volume, Layers, Repeats, ModA, Stability, ModB, SlotA, Mode, SlotB, ModAOn, ModBOn, Ramp, RecDub,
             PlayStop, OneShot, Undo, Redo, Erase, SmpLoop, RampLayers, RampRepeat, RampStab, RampModA, RampModB,
             Bounce, Random, Wiggle, DryKill, ClockSync, PlayDub, BankA, BankB, Sync, Sweep, Polarity, Expression,
             ExpActive, StabNoise, AddAssist, LiveScreen, LoopState, LayerView, LoopPos, Xtal, Rot, AddrXOR, Skip,
             Ghosts, Howl, RAM, Bend, Params };

const Theme theme {
    {rgb(180, 216, 234), rgb(148, 192, 216), rgb(24, 48, 62), rgb(52, 79, 95), rgb(36, 100, 160), rgb(255, 255, 255)},
    {rgb(28, 64, 88), rgb(16, 40, 56), rgb(246, 244, 240), rgb(174, 183, 186), rgb(124, 208, 248), rgb(20, 18, 22)},
    {rgb(146, 112, 20), rgb(44, 34, 6), rgb(26, 20, 6), rgb(248, 240, 214), rgb(240, 226, 186), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Smooth, rgb(252, 252, 252), rgb(220, 224, 228), rgb(152, 164, 174), rgb(16, 24, 32), rgb(72, 96, 112)},
    rgb(255, 176, 64),
    &wordmark, rgb(24, 64, 92), rgb(24, 64, 92)};

// What the loop does: its state, where it plays, and its eight layers; a layer undone is an outline. Layer View packs
// n layers and k playing as n(n + 1) / 2 + k (loopsy_params.h).
void loop_picture(Canvas& g, const Shown& s, const Area& at) {
    const int x = at.x + 10, y = at.y + 3, w = at.w - 20, h = at.h - 7;
    g.rrect(float(x), float(y), float(w), float(h), 5, rgb(8, 22, 32));
    static const char* const words[] {"EMPTY", "RECORDING", "PLAYING", "OVERDUB", "STOPPED", "ONE-SHOT"};
    static const uint32_t colours[] {rgb(120, 150, 168), rgb(255, 92, 76), rgb(96, 220, 130), rgb(255, 176, 64), rgb(120, 150, 168), rgb(124, 208, 248)};
    const int state = s.option(LoopState, 6);
    lamp(g, float(x + 14), float(y + 15), colours[state], state != 0 && state != 4);
    g.text(x + 25, y + 15 - value.height / 2, words[state], colours[state], value);
    const int by = y + h - 14, bw = w / 2 - 12;
    g.fill(x + 10, by, bw, 4, rgb(40, 68, 84));
    if (state) g.fill(x + 10, by, int(std::lround(s.value[LoopPos] * float(bw))), 4, colours[state]);
    int packed = s.option(LayerView, 45), layers = 0;
    while (packed > layers) packed -= ++layers;
    const int left = x + w / 2 + 14, room = w / 2 - 24;
    for (int i = 0; i < 8; ++i) {
        const float cx = float(left + i * room / 8), cw = float(room) / 8 - 3, top = float(y + 8), ch = float(h - 30);
        if (i < packed) g.rrect(cx, top, cw, ch, 2, rgb(255, 208, 120));
        else g.rrect(cx, top, cw, ch, 2, i < layers ? rgb(255, 208, 120) : rgb(40, 68, 84), 1, 1.2f);
    }
    char count[32];
    std::snprintf(count, sizeof(count), "%d of %d layers", packed, layers);
    g.centre(left + room / 2, y + h - 18, count, rgb(170, 200, 214), small);
}

const Dip dips[16] {
    {Polarity, "POLARITY", "The ramp's direction", "RISE", "FALL"},
    {Sweep, "SWEEP", "Bottom: 0 to the knob. Top: the knob to full", "BOTTOM", "TOP"},
    {Sync, "SYNC", "RAMP follows the loop: x32 to /4 loops per ramp"},
    {BankB, "BANK B", "MOD B plays its other three modifiers"},
    {BankA, "BANK A", "MOD A plays its other three modifiers"},
    {PlayDub, "PLAY/DUB", "Closing a recording starts an overdub"},
    {ClockSync, "CLOCK", "The loop keys wait for the next MPC beat"},
    {DryKill, "DRY KILL", "No dry signal: the loop only"},
    {Wiggle, "WIGGLE", "The ramp moves each knob only a little"},
    {Random, "RANDOM", "Each ramp goes to a new random position"},
    {Bounce, "BOUNCE", "On: back and forth. Off: one ramp each time"},
    {RampModB, "MOD B", "Ramp and expression move MOD B"},
    {RampModA, "MOD A", "Ramp and expression move MOD A"},
    {RampStab, "STAB", "Ramp and expression move STAB"},
    {RampRepeat, "REPEAT", "Ramp and expression move REPEAT"},
    {RampLayers, "LAYERS", "Ramp and expression move LAYERS"}};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Volume, "VOLUME"), knob(Layers, "LAYERS"), knob(Repeats, "REPEATS")},
        {knob(ModA, "MOD A"), knob(Stability, "STABILITY"), knob(ModB, "MOD B")},
        {choice(SlotA, "SLOT A", "1", "2", "3"), choice(Mode, "MODE", "NORM", "ADD", "SAMP"), choice(SlotB, "SLOT B", "4", "5", "6")},
        {foot(RecDub, "REC / DUB", true), wordmark_of("LOOPSY"), foot(PlayStop, "PLAY / STOP", true)}},
     {60, 60, 38, 42}},
    {"LOOP", Side::Dark, 3, {
        {toggle(OneShot, "ONE-SHOT"), toggle(Undo, "UNDO"), toggle(Redo, "REDO")},
        {toggle(Erase, "ERASE"), toggle(SmpLoop, "SAMPLE LOOP"), toggle(AddAssist, "ADD ASSIST")},
        {toggle(ModAOn, "MOD A ON"), toggle(ModBOn, "MOD B ON"), toggle(ExpActive, "EXP ON")}},
     {38, 38, 38}, -1, loop_picture, 62},
    {"RAMP", Side::Dark, 2, {
        {knob(Ramp, "RAMP"), knob(Expression, "EXPRESSION"), knob(StabNoise, "STAB NOISE")},
        {toggle(LiveScreen, "LIVE SCREEN"), none(), none()}},
     {60, 38}},
    {"DIPS", Side::Dips, 0, {}, {}},
    {"BENT", Side::Board, 3, {
        {knob(Xtal, "Xtal"), knob(Rot, "Rot"), knob(AddrXOR, "Addr XOR")},
        {knob(Skip, "Skip"), knob(Ghosts, "Ghosts"), knob(Howl, "Howl")},
        {choice(RAM, "RAM", "16", "12", "8"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec loopsy {&theme, pages, 5, Params, RecDub, {{-1, Layers}, {PlayStop, -1}}, dips, {"CUSTOMIZE", "EXPRESSION / RAMP"}};
KIT_PANEL(loopsy)

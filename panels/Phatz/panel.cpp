// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Phatz, GreasyCratez's fattening multi-effect. Gold-edged navy rack plates, lavender lit keys. PATCH picks its 419
// patches with the wheel; the pages after it follow the chain.
#include "../../kit/panel.h"
using namespace kit;
namespace {
enum : int { Level, BpOn, Low, High, LowRes, HighRes, BrMix, LinkOn, DistOn, Crush, Mech, Tube, Excite,
             MmOn, Type, Cutoff, Res, Attack, Release, Env, MmMix, FlgOn, FlgAmt, FlgRate, EqOn, EqAmt, EqTune, EqPhat,
             CompOn, Amount, CompRel, CompPhat, Master, Volume, MixKnob,
             L1On, L1Target, L1Shape, L1Depth, L1Rate, L1Sync, L2On, L2Target, L2Shape, L2Depth, L2Rate, L2Sync,
             XTarget, YTarget, PadX, PadY, Input, LowKeep, Width,
             LfoView, OpenList, Patch, Shelf, Prev, Next, Random, // the MPC skin's own window; PATCH does their work
             BDrunk, BStuck, BGrowl, BRegen, BGulp, BDroop, BChain, Bend, Params };

constexpr uint32_t gold_hi = rgb(224, 184, 78), gold = rgb(188, 147, 46), gold_lo = rgb(140, 102, 26), lavender = rgb(176, 186, 250);
constexpr Ink plate {rgb(50, 48, 74), rgb(30, 29, 46), rgb(236, 231, 216), rgb(170, 166, 184), lavender, rgb(30, 36, 110)};
const Theme theme {
    plate, plate,
    {rgb(130, 115, 141), rgb(62, 53, 70), rgb(25, 21, 29), rgb(242, 236, 244), rgb(220, 210, 226), rgb(206, 162, 52), rgb(226, 44, 40)},
    {Cap::Dotted, rgb(84, 82, 112), rgb(50, 48, 72), rgb(20, 19, 30), rgb(240, 228, 190), gold_hi},
    lavender};

// The brushed gold edge and a line between the plates.
void rack(Canvas& g, const Shown&, const int* y, int rows) {
    for (int i = 0; i < 4; ++i) {
        const uint32_t c = i == 0 ? gold_hi : i == 3 ? gold_lo : gold;
        g.fill(i, i, g.w() - 2 * i, 1, c);
        g.fill(i, g.h() - 1 - i, g.w() - 2 * i, 1, i == 0 ? gold_lo : c);
        g.fill(i, i, 1, g.h() - 2 * i, c);
        g.fill(g.w() - 1 - i, i, 1, g.h() - 2 * i, i == 0 ? gold_lo : c);
    }
    for (int r = 1; r < rows; ++r) { g.fill(4, y[r] - 1, g.w() - 8, 1, black, 0.5f); g.fill(4, y[r], g.w() - 8, 1, white, 0.1f); }
}
void glass(Canvas& g, int x, int y, int w, int h) {
    g.rrect(float(x), float(y), float(w), float(h), 5, rgb(8, 8, 18));
    g.rrect(float(x), float(y), float(w), float(h), 5, gold, 1, 1.4f);
}

void patch(Canvas& g, const Shown& s, const Area& at) {
    const int x = at.x + 12, y = at.y + 6, w = at.w - 24, h = at.h - 12, cx = g.w() / 2;
    glass(g, x, y, w, h);
    char place[32];
    std::snprintf(place, sizeof(place), "%d / %d", s.program + 1, s.programs);
    const int mid = y + h / 2;
    g.centre(cx, mid - value.height - 12, s.program >= 0 ? place : "", rgb(140, 148, 210), small);
    g.fit(cx, mid - value.height / 2, s.program_name[0] ? s.program_name : "No patch", lavender, value, w - 70);
    for (int i = 0; i < 7; ++i) // turn me
        for (int side : {-1, 1}) g.fill(cx + side * (w / 2 - 18 + i), mid - 6 + i, 1, 13 - 2 * i, gold_hi);
    g.centre(cx, mid + value.height - 4, "Wheel: patch     Push: randomize", rgb(150, 146, 170), small);
    if (s.programs > 1) {
        const float bar = float(w - 40);
        g.fill(x + 20, y + h - 9, int(bar), 1, rgb(90, 96, 160));
        g.disc(float(x + 20) + bar * float(std::max(0, s.program)) / float(s.programs - 1), float(y + h) - 8.5f, 2.6f, lavender);
    }
}

void pad(Canvas& g, const Shown& s, const Area& at) {
    const int side = at.h - 8, x = (g.w() - 190) / 2, w = 190, y = at.y + 4;
    glass(g, x, y, w, side);
    for (int i = 1; i < 8; ++i) g.fill(x + w * i / 8, y + 3, 1, side - 6, lavender, 0.13f);
    for (int i = 1; i < 4; ++i) g.fill(x + 3, y + side * i / 4, w - 6, 1, lavender, 0.13f);
    const float px = float(x + 9) + s.value[PadX] * float(w - 18), py = float(y + side - 9) - s.value[PadY] * float(side - 18);
    g.fill(x + 3, int(py), w - 6, 1, lavender, 0.45f);
    g.fill(int(px), y + 3, 1, side - 6, lavender, 0.45f);
    g.disc(px, py, 7, lavender, 0.3f);
    g.disc(px, py, 4, white);
}

const Page pages[] {
    {"PATCH", Side::Dark, 1, {
        {knob(Volume, "VOLUME"), knob(MixKnob, "MIX"), knob(Level, "LEVEL")}},
     {78}, Random, patch, 120, rack, true},
    {"CHAIN", Side::Dark, 3, {
        {toggle(BpOn, "BP FILTER"), toggle(DistOn, "DISTORTION"), toggle(MmOn, "MM FILTER")},
        {toggle(FlgOn, "FLANGER"), toggle(EqOn, "MAGIC EQ"), toggle(CompOn, "COMP")},
        {toggle(EqPhat, "EQ PHAT"), toggle(CompPhat, "COMP PHAT"), toggle(Master, "MASTER")}},
     {66, 66, 66}, -1, nullptr, 0, rack},
    {"BP FILTER", Side::Dark, 2, {
        {knob(Low, "LOW"), knob(High, "HIGH"), knob(BrMix, "BR MIX")},
        {knob(LowRes, "LOW RES"), knob(HighRes, "HIGH RES"), toggle(LinkOn, "LINK")}},
     {100, 100}, BpOn, nullptr, 0, rack},
    {"DISTORTION", Side::Dark, 2, {
        {knob(Crush, "CRUSH"), knob(Mech, "MECH"), knob(Tube, "TUBE")},
        {knob(Excite, "EXCITE"), knob(Input, "INPUT"), knob(LowKeep, "LOW KEEP")}},
     {100, 100}, DistOn, nullptr, 0, rack},
    {"MM FILTER", Side::Dark, 3, {
        {list(Type, "TYPE"), knob(Cutoff, "CUTOFF"), knob(Res, "RES")},
        {knob(Attack, "ATTACK"), knob(Release, "RELEASE"), knob(Env, "ENV")},
        {none(), knob(MmMix, "MMF MIX"), none()}},
     {66, 66, 66}, MmOn, nullptr, 0, rack},
    {"FLANGER  EQ  COMP", Side::Dark, 3, {
        {knob(FlgAmt, "FLG AMOUNT"), knob(FlgRate, "FLG RATE"), knob(Width, "WIDTH")},
        {knob(EqAmt, "EQ AMOUNT"), knob(EqTune, "EQ TUNE"), none()},
        {knob(Amount, "COMP AMT"), knob(CompRel, "COMP REL"), none()}},
     {66, 66, 66}, -1, nullptr, 0, rack},
    {"LFO 1 + 2", Side::Dark, 4, {
        {list(L1Target, "LFO 1 TARGET"), list(L1Shape, "SHAPE"), toggle(L1On, "LFO 1")},
        {knob(L1Depth, "DEPTH"), knob(L1Rate, "RATE"), toggle(L1Sync, "SYNC")},
        {list(L2Target, "LFO 2 TARGET"), list(L2Shape, "SHAPE"), toggle(L2On, "LFO 2")},
        {knob(L2Depth, "DEPTH"), knob(L2Rate, "RATE"), toggle(L2Sync, "SYNC")}},
     {42, 58, 42, 58}, -1, nullptr, 0, rack},
    {"X/Y PAD", Side::Dark, 2, {
        {knob(PadX, "PAD X"), knob(PadY, "PAD Y"), none()},
        {list(XTarget, "X TARGET"), list(YTarget, "Y TARGET"), none()}},
     {60, 52}, -1, pad, 88, rack},
    {"BENT", Side::Board, 3, {
        {knob(BDrunk, "Drunk"), knob(BStuck, "Stuck"), knob(BGrowl, "Growl")},
        {knob(BRegen, "Regen"), knob(BGulp, "Gulp"), knob(BDroop, "Droop")},
        {choice(BChain, "Chain", "Stock", "Rev", "EQ 1st"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec phatz {&theme, pages, 9, Params, Master, {{-1, Type}, {Master, -1}}};
KIT_PANEL(phatz)

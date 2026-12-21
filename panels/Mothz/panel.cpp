// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Mothz, GreasyCratez's effect: four stereo granular loopers. XY shows its four pads (position across, grain size
// up), a loop's page the part of the tape it plays. Colours and order from its own skin.
#include "../../kit/panel.h"
using namespace kit;
namespace {
enum : int { Volume, Mix, Input, LoopBus, APosition, ALength, ASpeed, AReverse, AGrain, ADensity, ASpray, AAttack,
             ATune, AEffect, AAmount, APan, ALevel, ARetain, ASource, AWait, AMode, BPosition, BLength, BSpeed,
             BReverse, BGrain, BDensity, BSpray, BAttack, BTune, BEffect, BAmount, BPan, BLevel, BRetain, BSource,
             BWait, BMode, CPosition, CLength, CSpeed, CReverse, CGrain, CDensity, CSpray, CAttack, CTune, CEffect,
             CAmount, CPan, CLevel, CRetain, CSource, CWait, CMode, DPosition, DLength, DSpeed, DReverse, DGrain,
             DDensity, DSpray, DAttack, DTune, DEffect, DAmount, DPan, DLevel, DRetain, DSource, DWait, DMode, Xtal,
             Rot, AddrXOR, Skip, Ghosts, Howl, RAM, Bend, Params };

constexpr uint32_t colours[4] {rgb(84, 232, 196), rgb(250, 164, 84), rgb(156, 136, 252), rgb(250, 104, 166)};
constexpr int each = BPosition - APosition; // the four loops have the same parameters in the same order
const Theme theme {
    {rgb(24, 32, 48), rgb(10, 13, 22), rgb(238, 242, 248), rgb(156, 166, 186), colours[0], rgb(6, 22, 20)},
    {rgb(24, 32, 48), rgb(10, 13, 22), rgb(238, 242, 248), rgb(156, 166, 186), colours[0], rgb(6, 22, 20)},
    {rgb(62, 50, 122), rgb(34, 26, 74), rgb(14, 11, 30), rgb(216, 212, 244), rgb(184, 178, 224), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Smooth, rgb(70, 76, 90), rgb(40, 44, 56), rgb(14, 16, 22), white, rgb(84, 232, 196)},
    colours[0]};

void pads(Canvas& g, const Shown& s, const Area& at) {
    const int pitch = (at.w - 8) / 4, y = at.y + 3, h = at.h - 8;
    for (int i = 0; i < 4; ++i) {
        const int x = at.x + 4 + i * pitch + 2, w = pitch - 4, from = i * each;
        g.rrect(float(x), float(y), float(w), float(h), 5, rgb(7, 10, 17));
        for (int l = 1; l < 4; ++l) { g.fill(x + l * w / 4, y + 3, 1, h - 6, colours[i], 0.13f); g.fill(x + 3, y + l * h / 4, w - 6, 1, colours[i], 0.13f); }
        g.rrect(float(x), float(y), float(w), float(h), 5, colours[i], 1, 1.3f);
        const char name[2] {char('A' + i), 0};
        g.text(x + 6, y + 3, name, colours[i], value);
        g.fit(x + w / 2 + 6, y + 5, s.text[AMode + from], theme.dark.text, small, w - 26);
        const float px = float(x + 8) + s.value[APosition + from] * float(w - 16), py = float(y + h - 8) - s.value[AGrain + from] * float(h - 34);
        g.fill(int(px), y + 20, 1, h - 23, colours[i], 0.35f);
        g.fill(x + 3, int(py), w - 6, 1, colours[i], 0.35f);
        g.ring(px, py, 7, 1.6f, colours[i]);
        g.disc(px, py, 3, white);
    }
}
// The tape: LENGTH of it from POSITION on, round the end.
void loop(Canvas& g, const Shown& s, const Area& at) {
    const int i = s.page - 1, from = i * each, x = at.x + 40, y = at.y + 6, w = at.w - 50, h = at.h - 14;
    const char name[2] {char('A' + i), 0};
    g.rrect(float(at.x + 8), float(y), 26, float(h), 5, colours[i]);
    g.centre(at.x + 21, y + (h - value.height) / 2, name, rgb(8, 12, 20), value);
    g.rrect(float(x), float(y), float(w), float(h), 4, rgb(7, 10, 17));
    const float start = s.value[APosition + from], span = 0.01f + 0.99f * s.value[ALength + from];
    for (int p = 0; p < w - 4; ++p) {
        float t = float(p) / float(w - 4) - start;
        if (t < 0) t += 1;
        if (t <= span) g.fill(x + 2 + p, y + 3, 1, h - 6, colours[i], s.on(AReverse + from) ? 0.25f + 0.5f * (1 - t / span) : 0.25f + 0.5f * t / span);
    }
    g.fill(x + 2 + int(start * float(w - 6)), y + 1, 2, h - 2, white);
    g.rrect(float(x), float(y), float(w), float(h), 4, colours[i], 0.8f, 1.2f);
}

const Page pages[] {
    {"XY", Side::Dark, 2, {
        {knob(Mix, "MIX"), knob(Volume, "VOLUME"), knob(Input, "INPUT")},
        {knob(LoopBus, "LOOP BUS"), none(), none()}},
     {56, 56}, -1, pads, 108},
    {"LOOP A", Side::Dark, 3, {
        {list(AMode, "MODE"), list(AWait, "WAIT"), toggle(AReverse, "REVERSE")},
        {knob(APosition, "POSITION"), knob(ALength, "LENGTH"), list(ASpeed, "SPEED")},
        {knob(ATune, "TUNE"), list(AEffect, "EFFECT"), knob(AAmount, "AMOUNT")}},
     {54, 58, 58}, AReverse, loop, 46},
    {"LOOP B", Side::Dark, 3, {
        {list(BMode, "MODE"), list(BWait, "WAIT"), toggle(BReverse, "REVERSE")},
        {knob(BPosition, "POSITION"), knob(BLength, "LENGTH"), list(BSpeed, "SPEED")},
        {knob(BTune, "TUNE"), list(BEffect, "EFFECT"), knob(BAmount, "AMOUNT")}},
     {54, 58, 58}, BReverse, loop, 46},
    {"LOOP C", Side::Dark, 3, {
        {list(CMode, "MODE"), list(CWait, "WAIT"), toggle(CReverse, "REVERSE")},
        {knob(CPosition, "POSITION"), knob(CLength, "LENGTH"), list(CSpeed, "SPEED")},
        {knob(CTune, "TUNE"), list(CEffect, "EFFECT"), knob(CAmount, "AMOUNT")}},
     {54, 58, 58}, CReverse, loop, 46},
    {"LOOP D", Side::Dark, 3, {
        {list(DMode, "MODE"), list(DWait, "WAIT"), toggle(DReverse, "REVERSE")},
        {knob(DPosition, "POSITION"), knob(DLength, "LENGTH"), list(DSpeed, "SPEED")},
        {knob(DTune, "TUNE"), list(DEffect, "EFFECT"), knob(DAmount, "AMOUNT")}},
     {54, 58, 58}, DReverse, loop, 46},
    {"GRAINS A B", Side::Dark, 4, {
        {knob(AGrain, "A GRAIN"), knob(ADensity, "A DENSITY"), knob(ASpray, "A SPRAY")},
        {knob(AAttack, "A ATTACK"), knob(ARetain, "A RETAIN"), none()},
        {knob(BGrain, "B GRAIN"), knob(BDensity, "B DENSITY"), knob(BSpray, "B SPRAY")},
        {knob(BAttack, "B ATTACK"), knob(BRetain, "B RETAIN"), none()}},
     {55, 55, 55, 55}},
    {"GRAINS C D", Side::Dark, 4, {
        {knob(CGrain, "C GRAIN"), knob(CDensity, "C DENSITY"), knob(CSpray, "C SPRAY")},
        {knob(CAttack, "C ATTACK"), knob(CRetain, "C RETAIN"), none()},
        {knob(DGrain, "D GRAIN"), knob(DDensity, "D DENSITY"), knob(DSpray, "D SPRAY")},
        {knob(DAttack, "D ATTACK"), knob(DRetain, "D RETAIN"), none()}},
     {55, 55, 55, 55}},
    {"LEVELS", Side::Dark, 4, {
        {knob(ALevel, "A LEVEL"), knob(APan, "A PAN"), list(ASource, "A SOURCE")},
        {knob(BLevel, "B LEVEL"), knob(BPan, "B PAN"), list(BSource, "B SOURCE")},
        {knob(CLevel, "C LEVEL"), knob(CPan, "C PAN"), list(CSource, "C SOURCE")},
        {knob(DLevel, "D LEVEL"), knob(DPan, "D PAN"), list(DSource, "D SOURCE")}},
     {55, 55, 55, 55}},
    {"BENT", Side::Board, 3, {
        {knob(Xtal, "Xtal"), knob(Rot, "Rot"), knob(AddrXOR, "Addr XOR")},
        {knob(Skip, "Skip"), knob(Ghosts, "Ghosts"), knob(Howl, "Howl")},
        {choice(RAM, "RAM", "16", "12", "8"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec mothz {&theme, pages, 9, Params, -1, {{-1, AMode}, {-1, -1}}};
KIT_PANEL(mothz)

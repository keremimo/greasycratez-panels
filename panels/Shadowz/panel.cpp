// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Shadowz, GreasyCratez's effect: a three-mode subharmonic delay. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Time, Span, Filter, Mode, Preset, Recall, Save, Engage, Width, Sync, ExpTo, Exp, Umbra, Penumbra,
             Dusk, Flare, Gnomon, Zenith, Hours, Bend, Params };

const Theme theme {
    {rgb(112, 88, 184), rgb(88, 64, 152), rgb(255, 255, 255), rgb(224, 219, 238), rgb(36, 24, 72), rgb(255, 255, 255)},
    {rgb(72, 52, 136), rgb(46, 32, 96), rgb(246, 244, 240), rgb(186, 179, 200), rgb(216, 204, 255), rgb(20, 18, 22)},
    {rgb(128, 52, 40), rgb(54, 16, 12), rgb(34, 10, 8), rgb(250, 238, 230), rgb(232, 206, 194), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Smooth, rgb(244, 244, 246), rgb(200, 200, 204), rgb(128, 128, 136), rgb(24, 20, 32), rgb(56, 40, 104)},
    rgb(255, 80, 80),
    &wordmark, rgb(255, 255, 255), rgb(56, 32, 120)};

const Page pages[] {
    {"PEDAL", Side::Face, 3, {
        {knob(Time, "TIME"), knob(Span, "SPAN"), knob(Filter, "FILTER")},
        {choice(Mode, "MODE", "SUB", "WARP", "MULTI"), list(Preset, "PRESET"), toggle(Recall, "RECALL")},
        {toggle(Save, "SAVE"), wordmark_of("SHADOWZ"), foot(Engage, "BYPASS", true)}},
     {60, 44, 42}},
    {"DECK", Side::Dark, 2, {
        {knob(Level, "LEVEL"), knob(Width, "WIDTH"), knob(Exp, "EXP")},
        {list(ExpTo, "EXP TO"), toggle(Sync, "SYNC"), none()}},
     {60, 44}},
    {"BENT", Side::Board, 3, {
        {knob(Umbra, "Umbra"), knob(Penumbra, "Penumbra"), knob(Dusk, "Dusk")},
        {knob(Flare, "Flare"), knob(Gnomon, "Gnomon"), knob(Zenith, "Zenith")},
        {choice(Hours, "Hours", "Stock", "Stepped", "Crawl"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec shadowz {&theme, pages, 3, Params, Engage, {{-1, Mode}, {Engage, -1}}};
KIT_PANEL(shadowz)

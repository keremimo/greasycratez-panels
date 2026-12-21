// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Driftz, GreasyCratez's effect: drifting delays, halls and grains on one long tape. Colours and order from its own
// skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Output, Input, Mix, Feedback, Engine, Time, Blur, Drift, Drive, SupComp, HPF, LPF, Width, Reverse,
             Record, Erase, Params };

constexpr uint32_t plum = rgb(66, 22, 42);
const Theme theme {
    {rgb(230, 156, 172), rgb(208, 126, 146), plum, rgb(98, 44, 64), plum, rgb(255, 220, 228)},
    {rgb(66, 46, 56), rgb(38, 26, 33), rgb(250, 236, 240), rgb(200, 172, 182), rgb(236, 158, 178), rgb(44, 16, 28)},
    {},
    {Cap::Smooth, rgb(248, 244, 238), rgb(226, 218, 210), rgb(156, 146, 140), plum, rgb(44, 32, 38)},
    rgb(255, 40, 70),
    &wordmark, plum, plum};

const Page pages[] {
    {"MEMORY", Side::Face, 4, {
        {list(Engine, "ENGINE"), knob(Time, "TIME"), knob(Feedback, "FEEDBACK")},
        {knob(Blur, "BLUR"), knob(Drift, "DRIFT"), knob(Drive, "DRIVE")},
        {knob(SupComp, "SUP | COM"), knob(Mix, "MIX"), foot(Erase, "ERASE", false)},
        {foot(Reverse, "REVERSE", true), wordmark_of("DRIFTZ"), foot(Record, "RECORD", true)}},
     {56, 56, 56, 46}},
    {"DECK", Side::Dark, 2, {
        {knob(Input, "INPUT"), knob(Output, "OUTPUT"), knob(Width, "WIDTH")},
        {list(HPF, "HPF"), list(LPF, "LPF"), none()}},
     {64, 60}},
};
} // namespace
constexpr Spec driftz {&theme, pages, 2, Params, Record, {{-1, Engine}, {Record, -1}}};
KIT_PANEL(driftz)

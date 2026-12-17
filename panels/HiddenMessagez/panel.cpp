// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Hidden Messagez, GreasyCratez's effect: a chaotic reverser. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Size, Chaos, Mix, Feedback, Tone, Smear, Reverse, Jump, ChaosMode, Sync, Xtal, Rot, AddrXOR, Stick,
             Ghosts, Howl, RAM, Bend, Engage, Patch, Params };

const Theme theme {
    {rgb(214, 206, 188), rgb(184, 176, 158), rgb(58, 24, 64), rgb(86, 57, 86), rgb(184, 28, 136), rgb(255, 255, 255)},
    {rgb(58, 24, 80), rgb(32, 12, 48), rgb(246, 244, 240), rgb(182, 172, 184), rgb(240, 96, 208), rgb(20, 18, 22)},
    {rgb(44, 42, 50), rgb(24, 23, 28), rgb(16, 16, 20), rgb(240, 160, 48), rgb(200, 196, 204), rgb(240, 96, 208), rgb(240, 80, 192)},
    {Cap::Smooth, rgb(240, 128, 224), rgb(200, 48, 168), rgb(100, 16, 76), rgb(255, 255, 255), rgb(42, 10, 40)},
    rgb(255, 80, 208),
    &wordmark, rgb(184, 28, 136), rgb(184, 28, 136)};

const Page pages[] {
    {"PEDAL", Side::Face, 3, {
        {knob(Size, "SIZE"), knob(Chaos, "CHAOS"), knob(Mix, "MIX")},
        {knob(Feedback, "FEEDBACK"), knob(Tone, "TONE"), knob(Smear, "SMEAR")},
        {none(), wordmark_of("HIDDEN MESSAGEZ"), foot(Engage, "ENGAGE", true)}},
     {60, 60, 42}},
    {"DECK", Side::Dark, 2, {
        {knob(Reverse, "REVERSE"), knob(Jump, "JUMP"), knob(Level, "LEVEL")},
        {toggle(Sync, "SYNC"), toggle(ChaosMode, "CHAOS MODE"), none()}},
     {60, 38}},
    {"BENT", Side::Board, 3, {
        {knob(Xtal, "Xtal"), knob(Rot, "Rot"), knob(AddrXOR, "Addr XOR")},
        {knob(Stick, "Stick"), knob(Ghosts, "Ghosts"), knob(Howl, "Howl")},
        {choice(RAM, "RAM", "16", "12", "8"), choice(Patch, "Patch", "Norm", "Ping", "Ring"), toggle(Bend, "BEND")}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec hiddenmessagez {&theme, pages, 3, Params, Engage, {{-1, Size}, {Engage, -1}}};
KIT_PANEL(hiddenmessagez)

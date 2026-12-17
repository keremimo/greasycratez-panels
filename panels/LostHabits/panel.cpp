// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Lost Habits, GreasyCratez's effect: an echo with three heads that wander its memory. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Time, Repeats, Reach, Mix, Skip, Reverse, Stick, Loss, Slice, Warp, Space, Tone, Mode, Heads,
             Spread, Sync, Hold, Engage, XYX, XYY, Orbit, XYDepth, XYMode, BitRot, AddrJump, Wow, Ghost, Starve, Cross,
             RAM, Bend, LoCut, HiCut, Reso, Sway, Codec, Crush, Sharp, Glass, Twisted, Params };

const Theme theme {
    {rgb(244, 180, 204), rgb(224, 144, 176), rgb(76, 20, 48), rgb(108, 48, 76), rgb(168, 28, 96), rgb(255, 255, 255)},
    {rgb(108, 44, 76), rgb(70, 26, 50), rgb(246, 244, 240), rgb(196, 177, 183), rgb(255, 168, 204), rgb(20, 18, 22)},
    {rgb(150, 50, 92), rgb(54, 12, 32), rgb(30, 8, 20), rgb(246, 214, 228), rgb(240, 200, 218), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Smooth, rgb(255, 250, 248), rgb(240, 220, 224), rgb(184, 152, 164), rgb(48, 16, 30), rgb(156, 80, 112)},
    rgb(255, 64, 64),
    &wordmark, rgb(255, 255, 255), rgb(152, 48, 92)};

const Page pages[] {
    {"LOST", Side::Face, 4, {
        {knob(Time, "TIME"), knob(Repeats, "REPEATS"), knob(Reach, "REACH")},
        {knob(Mix, "MIX"), knob(Skip, "SKIP"), knob(Reverse, "REVERSE")},
        {knob(Stick, "STICK"), knob(Loss, "LOSS"), knob(Slice, "SLICE")},
        {foot(Hold, "HOLD", true), wordmark_of("LOST HABITS"), foot(Engage, "ENGAGE", true)}},
     {54, 54, 54, 38}},
    {"MORE", Side::Dark, 3, {
        {knob(Warp, "WARP"), knob(Space, "SPACE"), knob(Tone, "TONE")},
        {knob(Level, "LEVEL"), choice(Mode, "MODE", "ECHO", "WANDER", "SCATTER"), choice(Heads, "HEADS", "1", "2", "3")},
        {toggle(Spread, "SPREAD"), toggle(Sync, "SYNC"), none()}},
     {60, 60, 38}},
    {"XY", Side::Dark, 2, {
        {knob(XYX, "XY X"), knob(XYY, "XY Y"), knob(Orbit, "ORBIT")},
        {knob(XYDepth, "XY DEPTH"), choice(XYMode, "XY MODE", "DRIFT", "SCRUB", "TANGLE"), none()}},
     {60, 60}},
    {"TWISTED", Side::Dark, 3, {
        {knob(LoCut, "LO CUT"), knob(HiCut, "HI CUT"), knob(Reso, "RESO")},
        {knob(Sway, "SWAY"), knob(Codec, "CODEC"), knob(Crush, "CRUSH")},
        {knob(Sharp, "SHARP"), knob(Glass, "GLASS"), toggle(Twisted, "TWISTED")}},
     {60, 60, 60}},
    {"BENT", Side::Board, 3, {
        {knob(BitRot, "Bit Rot"), knob(AddrJump, "Addr Jump"), knob(Wow, "Wow")},
        {knob(Ghost, "Ghost"), knob(Starve, "Starve"), knob(Cross, "Cross")},
        {choice(RAM, "RAM", "16", "12", "8"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec losthabits {&theme, pages, 5, Params, Engage, {{-1, Time}, {Engage, -1}}};
KIT_PANEL(losthabits)

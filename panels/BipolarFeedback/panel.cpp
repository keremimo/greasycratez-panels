// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Bipolar Feedback, GreasyCratez's effect: a feedback loop round three effects of its own. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, Feed, Wet, Dry, FeedPol, WetPol, Engage, Slot1, Amount1, Slot2, Amount2, Slot3, Amount3, LoopDelay,
             LoopTone, Noise, Coil, Gnaw, Hiss, Skin, Shed, Twist, Route, Bend, Params };

const Theme theme {
    {rgb(180, 180, 178), rgb(154, 154, 152), rgb(26, 26, 26), rgb(54, 54, 54), rgb(44, 48, 16), rgb(255, 255, 255)},
    {rgb(52, 58, 24), rgb(32, 36, 14), rgb(246, 244, 240), rgb(181, 181, 169), rgb(200, 220, 92), rgb(20, 18, 22)},
    {rgb(100, 114, 44), rgb(30, 34, 12), rgb(20, 24, 8), rgb(240, 244, 220), rgb(222, 230, 192), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(76, 76, 80), rgb(44, 44, 48), rgb(16, 16, 18), rgb(240, 240, 240), rgb(0, 0, 0)},
    rgb(208, 240, 64),
    &wordmark, rgb(28, 28, 28), rgb(28, 28, 28)};

const Page pages[] {
    {"PEDAL", Side::Face, 3, {
        {knob(Feed, "FEED"), knob(Wet, "WET"), knob(Dry, "DRY")},
        {toggle(FeedPol, "FEED +/-"), toggle(WetPol, "WET +/-"), none()},
        {none(), wordmark_of("BIPOLAR"), foot(Engage, "BYPASS", true)}},
     {60, 38, 42}},
    {"TRAY", Side::Dark, 4, {
        {list(Slot1, "SLOT 1"), list(Slot2, "SLOT 2"), list(Slot3, "SLOT 3")},
        {knob(Amount1, "AMOUNT 1"), knob(Amount2, "AMOUNT 2"), knob(Amount3, "AMOUNT 3")},
        {knob(LoopDelay, "LOOP DELAY"), knob(LoopTone, "LOOP TONE"), knob(Level, "LEVEL")},
        {toggle(Noise, "NOISE FLOOR"), none(), none()}},
     {44, 59, 59, 38}},
    {"BENT", Side::Board, 3, {
        {knob(Coil, "Coil"), knob(Gnaw, "Gnaw"), knob(Hiss, "Hiss")},
        {knob(Skin, "Skin"), knob(Shed, "Shed"), knob(Twist, "Twist")},
        {choice(Route, "Route", "Stock", "Reverse", "Pair"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec bipolarfeedback {&theme, pages, 3, Params, Engage, {{-1, Feed}, {Engage, -1}}};
KIT_PANEL(bipolarfeedback)

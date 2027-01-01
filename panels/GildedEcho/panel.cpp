// SPDX-License-Identifier: MIT
// GildedEcho on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x602428, 0x36100f, 0xffffff, 0xd7cdcd, 0xffd890, 0x101012},
    {0x2e2826, 0x141110, 0xffffff, 0xcecdcd, 0xffc050, 0x101012},
    {0x6c3c30, 0x23130f, 0x130b09, 0xe2d8d6, 0xc7b5b0, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xff9030};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 5 / 6, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(1, "TIME L"), knob(2, "FEED L"), knob(11, "MIX")},
        {knob(5, "TIME R"), knob(6, "FEED R"), foot(18, "ACTIVE", true)}},
     {68, 68}, -1, banner, 52},
    {"LINES", Side::Dark, 3, {
        {knob(4, "MOD L"), knob(8, "MOD R"), knob(10, "TONE")},
        {knob(12, "RATE L"), knob(13, "RATE R"), knob(0, "LEVEL")},
        {choice(3, "DIV L", "1/4", "1/8 dot", "1/8"), choice(7, "DIV R", "1/4", "1/8 dot", "1/8"), list(9, "PATH")}},
     {68, 68, 60}},
    {"WAVES", Side::Dark, 2, {
        {list(14, "WAVE L"), list(15, "WAVE R"), list(16, "PHASE")},
        {choice(17, "CLOCK", "Free", "MPC"), toggle(19, "TRAILS"), none()}},
     {60, 54}, -1, nullptr, 0, brand},
    {"BENT", Side::Board, 3, {
        {knob(20, "Wear"), knob(21, "Jitter"), knob(22, "Drive")},
        {knob(23, "Smear"), knob(24, "Bleed"), knob(25, "Starve")},
        {choice(26, "Poles", "Stock", "Flip L", "Flip R"), toggle(27, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 4, 28, 18, {{-1, 1}, {18, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

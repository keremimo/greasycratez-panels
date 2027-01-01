// SPDX-License-Identifier: MIT
// Mementoz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x2a2b2e, 0x101113, 0xffffff, 0xcdcece, 0xf04030, 0x101012},
    {0x34353a, 0x191a1d, 0xffffff, 0xcfd0d1, 0xf04838, 0x101012},
    {0x6c4040, 0x231414, 0x130c0c, 0xe2d9d9, 0xc7b6b6, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xff4020};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 5 / 6, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(6, "DELAY"), knob(3, "FEEDBACK"), knob(1, "BLEND")},
        {knob(5, "DEPTH"), knob(2, "LEVEL"), foot(7, "ON", true)}},
     {68, 68}, -1, banner, 41},
    {"MORE", Side::Dark, 3, {
        {knob(4, "CHORUS / VIBRATO"), knob(11, "TONE"), knob(12, "DUCKING")},
        {knob(13, "SPREAD"), knob(16, "AGE"), knob(17, "HISS")},
        {knob(18, "LOW CUT"), knob(0, "OUTPUT"), none()}},
     {66, 66, 66}, -1, nullptr, 0, brand},
    {"SYNC", Side::Dark, 2, {
        {list(9, "DIVISION"), toggle(8, "SYNC"), toggle(10, "LONG")},
        {toggle(14, "TAILS"), foot(15, "RUNAWAY", false), none()}},
     {60, 58}},
    {"BENT", Side::Board, 3, {
        {knob(19, "Clk Fing."), knob(20, "Leak"), knob(21, "Starve")},
        {knob(22, "Bias"), knob(23, "Bleed"), knob(24, "Pump")},
        {choice(25, "Chips", "STOCK", "TAP", "LOOP"), toggle(26, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 4, 28, 7, {{-1, 6}, {7, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

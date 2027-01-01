// SPDX-License-Identifier: MIT
// Blinkerz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x4a4b4e, 0x2c2d30, 0xffffff, 0xd4d4d5, 0xd8f03c, 0x101012},
    {0x36373a, 0x1c1d20, 0xffffff, 0xd0d0d1, 0xd8f03c, 0x101012},
    {0x5a6428, 0x1d200d, 0x101207, 0xdee0d4, 0xc0c4ad, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0x40ff60};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 5 / 6, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 3, {
        {knob(1, "DRIVE"), knob(2, "MIX"), knob(3, "OUTPUT")},
        {knob(6, "ENVELOPE"), list(7, "PATTERN"), knob(8, "RATE")},
        {toggle(4, "LFO"), choice(5, "FREQ", "Bass", "Mids"), foot(17, "ON", true)}},
     {57, 57, 47}, -1, banner, 38},
    {"FILTERS", Side::Dark, 3, {
        {knob(9, "110/200"), knob(10, "160/300"), knob(11, "240/450")},
        {knob(12, "350/675"), knob(13, "525/1K"), knob(14, "775/1.5K")},
        {knob(15, "1.2K/2.2K"), knob(16, "1.8K/3.4K"), none()}},
     {55, 55, 55}, -1, nullptr, 35, nullptr, false, 9, 8},
    {"MORE", Side::Dark, 3, {
        {toggle(18, "SYNC"), list(19, "DIVISION"), knob(20, "SWING")},
        {knob(21, "SWEEP"), knob(22, "SWEEP RATE"), knob(23, "SPREAD")},
        {knob(24, "RESONANCE"), knob(0, "LEVEL"), none()}},
     {66, 66, 66}, -1, nullptr, 0, brand},
    {"BENT", Side::Board, 3, {
        {knob(25, "Stumble"), knob(26, "Bit Rot"), knob(27, "Addr")},
        {knob(28, "Starve"), knob(29, "Squeal"), knob(30, "Cross")},
        {choice(31, "Caps", "Stock", "Big", "Tiny"), toggle(32, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 4, 33, 17, {{-1, 1}, {17, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

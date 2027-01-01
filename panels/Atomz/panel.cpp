// SPDX-License-Identifier: MIT
// Atomz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0xf0eeea, 0xcecac4, 0x101012, 0x3e3d3d, 0xc82c30, 0xffffff},
    {0x2c3038, 0x15181d, 0xffffff, 0xcecfd0, 0x80c0ff, 0x101012},
    {0x5c5c64, 0x1d1d20, 0x111112, 0xdedee0, 0xc1c1c4, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0x50a8ff};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 5 / 6, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 3, {
        {knob(1, "BLEND"), knob(2, "CHOP"), knob(3, "DELAY/PITCH")},
        {knob(4, "FDBK"), list(5, "MODE"), knob(6, "PARAM")},
        {foot(7, "FREEZE", true), none(), foot(8, "ON", true)}},
     {54, 54, 44}, -1, banner, 46},
    {"TONE", Side::Dark, 3, {
        {knob(9, "TONE"), knob(12, "SPREAD"), knob(13, "PAN")},
        {knob(20, "SHAPE"), knob(21, "DUCK"), knob(22, "LOW KEEP")},
        {list(10, "FDBK TYPE"), list(11, "QUANTIZE"), knob(0, "LEVEL")}},
     {66, 66, 66}},
    {"SYNC", Side::Dark, 3, {
        {list(16, "CHOP"), list(17, "DELAY"), list(18, "DENSITY")},
        {list(19, "LFO"), choice(14, "FREEZE TYPE", "Grain", "Delay"), toggle(15, "TRAILS")},
        {list(23, "PRESET"), foot(24, "SAVE", false), none()}},
     {60, 60, 60}, -1, nullptr, 0, brand},
    {"BENT", Side::Board, 3, {
        {knob(25, "Bit Rot"), knob(26, "Skip"), knob(27, "Warp")},
        {knob(28, "Stick"), knob(29, "Leak"), knob(30, "Starve")},
        {choice(31, "Clock", "48K", "24K", "12K"), toggle(32, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 4, 34, 8, {{-1, 1}, {8, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

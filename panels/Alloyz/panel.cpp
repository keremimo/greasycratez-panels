// SPDX-License-Identifier: MIT
// Alloyz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x24503c, 0x12301f, 0xffffff, 0xcdd5d1, 0xa0f03c, 0x101012},
    {0x1e3a2c, 0x0f2018, 0xffffff, 0xccd1ce, 0xa0f03c, 0x101012},
    {0x3c5c34, 0x131d11, 0x0b1109, 0xd8ded6, 0xb5c1b2, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xff4030};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 2 / 3, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 3, {
        {knob(1, "MIX"), knob(5, "TRACK"), knob(4, "FREQ")},
        {knob(2, "BALANCE"), knob(8, "RATE"), knob(9, "DEPTH")},
        {choice(7, "DOUBLE", "Off", "Lower", "Upper"), list(11, "WAVE"), foot(3, "ACTIVE", true)}},
     {55, 55, 47}, -1, banner, 41},
    {"MORE", Side::Dark, 3, {
        {knob(12, "FM"), knob(13, "RATIO"), knob(14, "FEEDBACK")},
        {knob(6, "GLIDE"), knob(10, "SENSE"), choice(15, "RANGE", "Fine", "Full")},
        {knob(0, "LEVEL"), none(), none()}},
     {66, 66, 66}, -1, nullptr, 0, brand},
    {"BENT", Side::Board, 3, {
        {knob(16, "Drift"), knob(17, "Skew"), knob(18, "Bleed")},
        {knob(19, "Step"), knob(20, "Spread"), knob(21, "Fold")},
        {choice(22, "Loop", "Both", "Down", "Up"), toggle(23, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 3, 24, 3, {{-1, 1}, {3, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

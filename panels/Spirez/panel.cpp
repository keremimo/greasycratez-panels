// SPDX-License-Identifier: MIT
// Spirez on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x2890b0, 0x14607c, 0xffffff, 0xffffff, 0xf4f0d4, 0x101012},
    {0x1c5c74, 0x0e3444, 0xffffff, 0xccd7db, 0xf0e8c0, 0x101012},
    {0x2c6070, 0x0e1f24, 0x081114, 0xd5dfe2, 0xafc3c9, 0xc8a046, 0xe22c28},
    {Cap::Grooved, 0xf0f0f0, 0xb4b4b8, 0x606066, 0x202024, 0x000000},
    0xff3020};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 1 / 2, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(1, "LENGTH"), choice(3, "MODE", "Man", "Env", "LFO"), knob(2, "FREQUENCY")},
        {knob(4, "MIX"), list(5, "PRESET"), knob(6, "FILTER")}},
     {55, 55}, -1, banner, 90},
    {"DECK", Side::Dark, 3, {
        {knob(9, "MORPH"), knob(10, "RESO"), knob(11, "WIDTH")},
        {knob(12, "LO CUT"), toggle(13, "TAILS"), knob(0, "LEVEL")},
        {foot(7, "STRETCH", true), none(), foot(8, "ACTIVATE", true)}},
     {68, 68, 58}, -1, nullptr, 0, brand},
    {"BENT", Side::Board, 3, {
        {knob(14, "Xtal"), knob(15, "Jitter"), knob(16, "Addr")},
        {knob(17, "Rot"), knob(18, "Squeal"), knob(19, "Starve")},
        {choice(20, "Matrix", "Stock", "Cross", "Invert"), toggle(21, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 3, 22, 8, {{-1, 1}, {8, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

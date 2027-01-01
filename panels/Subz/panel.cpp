// SPDX-License-Identifier: MIT
// Subz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x302e2c, 0x121110, 0xffffff, 0xcecece, 0xffa840, 0x101012},
    {0x2a2826, 0x110f0e, 0xffffff, 0xcecdcd, 0xffa840, 0x101012},
    {0x5c4c34, 0x1d1811, 0x110e09, 0xdedbd6, 0xc1bbb2, 0xc8a046, 0xe22c28},
    {Cap::Grooved, 0xf0f0f0, 0xb4b4b8, 0x606066, 0x202024, 0x000000},
    0xff9030};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 2 / 3, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"SUB", Side::Face, 2, {
        {knob(3, "SUB"), knob(2, "LOW BOOST"), knob(6, "TAIL")},
        {knob(4, "24-36 HZ"), knob(5, "36-56 HZ"), foot(1, "OPERATE", true)}},
     {63, 63}, -1, banner, 74},
    {"MORE", Side::Dark, 4, {
        {knob(9, "DRIVE"), knob(11, "TIGHT"), knob(12, "MONO LOWS")},
        {knob(14, "THRESHOLD"), knob(15, "MIX"), knob(8, "TUNE")},
        {knob(0, "OUTPUT"), choice(7, "MODE", "Follow", "Note"), choice(10, "PHASE", "Auto", "Plus", "Minus")},
        {toggle(13, "LISTEN"), none(), none()}},
     {54, 54, 54, 36}, -1, nullptr, 0, brand},
    {"BENT", Side::Board, 3, {
        {knob(16, "Skip"), knob(17, "Leak"), knob(18, "Droop")},
        {knob(19, "Mains"), knob(20, "Rattle"), knob(21, "Wobble")},
        {choice(22, "Chip", "Two", "Three", "Swap"), toggle(23, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 3, 105, 1, {{-1, 3}, {1, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

// SPDX-License-Identifier: MIT
// Divide on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x7ca8cc, 0x5480a8, 0x101012, 0x101012, 0x0c1c3c, 0xffffff},
    {0x24385c, 0x111d33, 0xffffff, 0xcdd0d7, 0xf05838, 0x101012},
    {0x3c5478, 0x131b26, 0x0b0f16, 0xd8dde4, 0xb5becc, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0x80d0ff};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 2 / 3, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(1, "RATE"), knob(2, "DEPTH"), knob(3, "TONE")},
        {knob(4, "SYMMETRY"), list(5, "SHAPE"), foot(11, "ACTIVE", true)}},
     {59, 59}, -1, banner, 81},
    {"MORE", Side::Dark, 3, {
        {knob(8, "SENSE"), knob(12, "SPLIT"), knob(0, "LEVEL")},
        {list(6, "MODE"), choice(7, "MULTIPLY", "x1", "x2", "x4"), list(9, "ENVELOPE")},
        {choice(10, "CLOCK", "Free", "MPC"), none(), none()}},
     {68, 60, 54}, -1, nullptr, 0, brand},
    {"BENT", Side::Board, 3, {
        {knob(13, "Sag"), knob(14, "Chase"), knob(15, "Steps")},
        {knob(16, "Bleed"), knob(17, "Bias"), none()},
        {choice(18, "Lamp", "Stock", "Mirror", "Offset"), toggle(19, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 3, 20, 11, {{-1, 1}, {11, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

// SPDX-License-Identifier: MIT
// Moltenz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x48494e, 0x26272a, 0xffffff, 0xd3d3d4, 0xff8048, 0x101012},
    {0x34353b, 0x191a1e, 0xffffff, 0xcfd0d1, 0xff8048, 0x101012},
    {0x7c4830, 0x28170f, 0x160d09, 0xe5dad6, 0xcdb9b0, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xff3020};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 2 / 3, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(6, "DIST"), knob(4, "MIDDLE"), knob(5, "MID FREQ")},
        {knob(3, "LOW"), knob(2, "HIGH"), foot(7, "ON", true)}},
     {68, 68}, -1, banner, 63},
    {"MORE", Side::Dark, 4, {
        {knob(1, "LEVEL"), knob(8, "TIGHT"), knob(9, "GATE")},
        {knob(10, "SUB BLEND"), knob(11, "BLEND"), knob(13, "FIZZ")},
        {knob(0, "OUT TRIM"), choice(12, "MODE", "Stock", "Custom"), none()},
        {toggle(14, "STACK"), none(), none()}},
     {54, 54, 54, 36}, -1, nullptr, 0, brand},
    {"BENT", Side::Board, 3, {
        {knob(15, "Howl"), knob(16, "Ring"), knob(17, "Melt")},
        {knob(18, "Wander"), knob(19, "Embers"), knob(20, "Cold Jt")},
        {choice(21, "Clip", "Si", "LED", "Ge"), toggle(22, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 3, 23, 7, {{-1, 6}, {7, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

// SPDX-License-Identifier: MIT
// Chainsawz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x48494c, 0x262729, 0xffffff, 0xd3d3d4, 0xff8a24, 0x101012},
    {0x3c302a, 0x1e1714, 0xffffff, 0xd1cfce, 0xff8a24, 0x101012},
    {0x8a4a1c, 0x2c1809, 0x190d05, 0xe8dbd2, 0xd3baa9, 0xc8a046, 0xe22c28},
    {Cap::Smooth, 0xffb060, 0xf07818, 0x8a3c08, 0xffffff, 0x1a1a1a},
    0xff3020};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 2 / 3, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(1, "LEVEL"), knob(2, "LOW"), knob(3, "HIGH")},
        {knob(4, "DIST"), toggle(6, "DIMED"), foot(5, "ON", true)}},
     {62, 62}, -1, banner, 76},
    {"DECK", Side::Dark, 2, {
        {choice(7, "MODE", "'83", "Custom"), knob(8, "RIP"), knob(9, "TIGHT")},
        {knob(10, "GATE"), knob(11, "SUB BLEND"), knob(12, "SUB FREQ")}},
     {68, 68}},
    {"OUT", Side::Dark, 2, {
        {knob(13, "HIGH FREQ"), knob(14, "AIR"), none()},
        {knob(0, "OUT TRIM"), none(), none()}},
     {68, 68}, -1, nullptr, 0, brand},
    {"BENT", Side::Board, 3, {
        {knob(15, "Howl"), knob(16, "Rectify"), knob(17, "Sag")},
        {knob(18, "Gyro"), knob(19, "2 Stroke"), knob(20, "Cold Jt")},
        {choice(21, "Clip", "Si", "LED", "Ge"), toggle(22, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 4, 23, 5, {{-1, 1}, {5, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

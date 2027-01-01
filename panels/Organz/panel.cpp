// SPDX-License-Identifier: MIT
// Organz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x34323c, 0x18171d, 0xffffff, 0xcfcfd1, 0xc8a0ff, 0x101012},
    {0x2a2832, 0x131218, 0xffffff, 0xcecdcf, 0xb48cff, 0x101012},
    {0x544470, 0x1b1624, 0x0f0c14, 0xdddae2, 0xbeb8c9, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xff8030};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 2 / 3, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(2, "ORGAN"), knob(1, "DRY"), knob(3, "MOD")},
        {knob(4, "CLICK"), list(5, "VOICE"), foot(6, "ON", true)}},
     {68, 68}, -1, banner, 61},
    {"TONE", Side::Dark, 3, {
        {knob(7, "TONE"), knob(8, "DRIVE"), knob(9, "ROTARY")},
        {knob(10, "ATTACK"), knob(11, "SUSTAIN"), knob(12, "SPREAD")},
        {knob(0, "LEVEL"), none(), none()}},
     {66, 66, 66}, -1, nullptr, 0, brand},
    {"BENT", Side::Board, 3, {
        {knob(13, "Slip"), knob(14, "Bleed"), knob(15, "Arc")},
        {knob(16, "Clock"), knob(17, "Hum"), knob(18, "Cross")},
        {choice(19, "Wheels", "Stock", "Worn", "Hot"), toggle(20, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 3, 21, 6, {{-1, 2}, {6, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

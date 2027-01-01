// SPDX-License-Identifier: MIT
// Hairz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0xdc3c30, 0xa42018, 0xffffff, 0xffffff, 0x2a1614, 0xffffff},
    {0xb4b6ba, 0x8c8e94, 0x101012, 0x27272a, 0xd02c24, 0xffffff},
    {0x8a3a30, 0x2c130f, 0x190a09, 0xe8d8d6, 0xd3b4b0, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xff3020};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 5 / 6, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(1, "VOLUME"), knob(4, "GUITAR"), knob(2, "FUZZ")},
        {list(5, "TYPE"), none(), foot(3, "ON", true)}},
     {59, 51}, -1, banner, 90},
    {"DECK", Side::Dark, 3, {
        {knob(6, "PICKUP"), knob(7, "BASS"), knob(8, "TONE")},
        {knob(9, "BLEND"), knob(10, "BIAS"), knob(11, "BATTERY")},
        {knob(12, "GATE"), knob(0, "OUTPUT"), none()}},
     {66, 66, 66}, -1, nullptr, 0, brand},
    {"BENT", Side::Board, 3, {
        {knob(13, "Blow Dry"), knob(14, "Static"), knob(15, "Split End")},
        {knob(16, "Cowlick"), knob(17, "Comb"), knob(18, "Shed")},
        {choice(19, "Part", "Combed", "Swapped", "Backwards"), toggle(20, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 3, 21, 3, {{-1, 1}, {3, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

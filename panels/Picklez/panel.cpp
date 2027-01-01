// SPDX-License-Identifier: MIT
// Picklez on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x28a070, 0x14704c, 0xffffff, 0xffffff, 0xf4fff4, 0x101012},
    {0x245c40, 0x123424, 0xffffff, 0xcdd7d2, 0x34d470, 0x101012},
    {0x2c6444, 0x0e2016, 0x08120c, 0xd5e0da, 0xafc4b8, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xff3020};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 5 / 6, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(1, "DRIVE"), knob(2, "TONE"), knob(3, "LEVEL")},
        {list(5, "VOICE"), toggle(12, "BOOST"), foot(4, "ON", true)}},
     {59, 51}, -1, banner, 90},
    {"DECK", Side::Dark, 3, {
        {knob(6, "BASS"), knob(7, "MIDS"), knob(8, "BLEND")},
        {knob(9, "GATE"), knob(10, "BITE"), knob(11, "TIGHT")},
        {knob(13, "BOOST AMT"), knob(0, "TRIM"), none()}},
     {66, 66, 66}, -1, nullptr, 0, brand},
    {"BENT", Side::Board, 3, {
        {knob(14, "Howl"), knob(15, "Starve"), knob(16, "Finger")},
        {knob(17, "Cold Jt"), knob(18, "Ripple"), knob(19, "Leak")},
        {choice(20, "Diodes", "Stock", "Ge", "OneLeg"), toggle(21, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 3, 22, 4, {{-1, 1}, {4, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

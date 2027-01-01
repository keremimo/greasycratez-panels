// SPDX-License-Identifier: MIT
// DriftRoom on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0xe0cfa8, 0xbca87e, 0x101012, 0x3a362e, 0x5c2c1c, 0xffffff},
    {0x46503c, 0x262d20, 0xffffff, 0xd3d5d1, 0xe08050, 0x101012},
    {0x6c5c3c, 0x231d13, 0x13110b, 0xe2ded8, 0xc7c1b5, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x6c4c40, 0x422a22, 0x1c0f0b, 0xffffff, 0x000000},
    0xff7030};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 2 / 3, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"ROOM", Side::Face, 2, {
        {knob(1, "CYCLE"), knob(2, "FEED"), knob(3, "MIX")},
        {knob(4, "RATE"), knob(5, "SWAY"), foot(11, "ACTIVE", true)}},
     {68, 68}, -1, banner, 46},
    {"MORE", Side::Dark, 3, {
        {knob(6, "SELF MOD"), knob(7, "TONE"), knob(8, "RESO")},
        {knob(9, "WIDTH"), knob(10, "TRIM"), none()},
        {knob(0, "LEVEL"), none(), none()}},
     {66, 66, 66}, -1, nullptr, 0, brand},
    {"BENT", Side::Board, 3, {
        {knob(12, "Kink"), knob(13, "Spill"), knob(14, "Grit")},
        {knob(15, "Drift"), knob(16, "Leak"), knob(17, "Rust")},
        {choice(18, "Loop", "Stock", "Invert", "Cross"), toggle(19, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 3, 20, 11, {{-1, 1}, {11, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

// SPDX-License-Identifier: MIT
// Reelz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0xdce0b8, 0xb4b98c, 0x101012, 0x383932, 0x181410, 0xffffff},
    {0x34302a, 0x181612, 0xffffff, 0xcfcfce, 0xf5c00d, 0x101012},
    {0x5c5834, 0x1d1c11, 0x111009, 0xdeded6, 0xc1c0b2, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xff4030};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 2 / 3, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"TAPE", Side::Face, 2, {
        {knob(7, "DRIVE"), list(5, "DECK"), knob(4, "MIX")},
        {knob(9, "BIAS"), knob(10, "ENHANCE"), list(6, "CALIBRATION")}},
     {63, 63}, -1, banner, 74},
    {"WEAR", Side::Dark, 3, {
        {knob(1, "WOW"), knob(2, "FLUTTER"), knob(3, "HISS")},
        {knob(11, "WIDTH"), choice(8, "HEADROOM", "Low", "Pro", "High"), none()},
        {knob(0, "LEVEL"), none(), none()}},
     {66, 66, 66}, -1, nullptr, 0, brand}};
} // namespace
constexpr Spec panel {&theme, pages, 2, 12, -1, {{-1, 7}, {-1, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

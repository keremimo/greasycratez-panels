// SPDX-License-Identifier: MIT
// Sneakz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0xb4dcc4, 0x8cbca4, 0x101012, 0x303936, 0x1c3c34, 0xffffff},
    {0x2c5044, 0x163028, 0xffffff, 0xced5d3, 0xf0cc30, 0x101012},
    {0x54744c, 0x1b2518, 0x0f150e, 0xdde3db, 0xbecabb, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xff3020};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 1 / 2, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(1, "A CURVE"), knob(3, "D CURVE"), knob(5, "LEVEL")},
        {knob(2, "A LENGTH"), knob(4, "D LENGTH"), knob(6, "AUTO THRESH")}},
     {55, 55}, -1, banner, 90},
    {"CLOCK", Side::Dark, 4, {
        {list(9, "KEY MODE"), list(10, "CLOCK"), choice(11, "DETECT", "Level", "Onset")},
        {choice(12, "RESTART", "Zero", "Glide"), choice(13, "STEREO", "Link", "Dual", "Pan"), knob(14, "HOLD")},
        {knob(15, "FLOOR"), knob(16, "KEY CUT"), knob(0, "OUTPUT")},
        {foot(8, "TRIGGER", false), none(), foot(7, "STOMP", true)}},
     {46, 54, 54, 44}, -1, nullptr, 0, brand},
    {"BENT", Side::Board, 3, {
        {knob(17, "Steps"), knob(18, "Bounce"), knob(19, "Starve")},
        {knob(20, "Thump"), knob(21, "Jitter"), knob(22, "Leak")},
        {choice(23, "Law", "Stock", "Flip", "Fold"), toggle(24, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 3, 27, 7, {{-1, 1}, {7, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

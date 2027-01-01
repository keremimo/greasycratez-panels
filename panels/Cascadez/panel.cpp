// SPDX-License-Identifier: MIT
// Cascadez on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0xeceef0, 0xc6cacd, 0x101012, 0x3c3d3f, 0x141518, 0xffffff},
    {0xb0b4b8, 0x8e9296, 0x101012, 0x27282a, 0x141518, 0xffffff},
    {0x54585c, 0x1b1c1d, 0x0f1011, 0xdddede, 0xbec0c1, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xff3020};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 2 / 3, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 3, {
        {knob(0, "VOLUME"), knob(3, "MIX"), knob(4, "SAG")},
        {knob(5, "DECAY"), knob(6, "DRIVE"), knob(7, "LEVEL")},
        {choice(1, "MODE", "Hall", "Spring", "Lofi"), choice(2, "AMP", "Flat", "Murk", "Raw"), foot(8, "ON", true)}},
     {58, 58, 48}, -1, banner, 34},
    {"SPACE", Side::Dark, 3, {
        {knob(9, "PRE-DELAY"), knob(10, "TONE"), knob(11, "LOW KEEP")},
        {knob(12, "DUCK"), knob(22, "WIDTH"), none()},
        {toggle(21, "FREEZE"), none(), none()}},
     {68, 68, 50}, -1, nullptr, 0, brand},
    {"MOVE", Side::Dark, 3, {
        {knob(13, "RATE"), knob(14, "DEPTH"), list(15, "SHAPE")},
        {list(16, "TARGET"), knob(17, "ENV"), knob(18, "ATTACK")},
        {knob(19, "RELEASE"), list(20, "SYNC"), none()}},
     {66, 66, 66}},
    {"BENT", Side::Board, 3, {
        {knob(23, "Drift"), knob(24, "Battery"), knob(25, "Kick")},
        {knob(26, "Clock"), knob(27, "Loop"), knob(28, "Bias")},
        {knob(29, "Relay"), choice(30, "Tail", "Fwd", "Chop", "Rev"), toggle(31, "Bend")}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 4, 32, 8, {{-1, 0}, {8, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

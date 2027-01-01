// SPDX-License-Identifier: MIT
// Frayz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0xa8e4c0, 0x7cbc98, 0x101012, 0x2d3a34, 0x10382a, 0xffffff},
    {0x2c5444, 0x152e24, 0xffffff, 0xced5d2, 0x7cf0c4, 0x101012},
    {0x4c6c50, 0x18231a, 0x0e130e, 0xdbe2dc, 0xbbc7bc, 0xc8a046, 0xe22c28},
    {Cap::Smooth, 0xffffff, 0xe6e2dc, 0xa8a29a, 0xc02824, 0x7a1a18},
    0x70c8ff};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 2 / 3, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(3, "CHANCE"), knob(4, "SMEAR"), knob(10, "MIX")},
        {knob(1, "RATE"), knob(2, "DEPTH"), foot(11, "ON", true)}},
     {64, 64}, -1, banner, 71},
    {"SMEAR", Side::Dark, 3, {
        {knob(6, "DISSOLVE"), knob(7, "GLITCH"), knob(8, "TIME")},
        {knob(9, "FILTER"), knob(21, "DUCK"), list(5, "SHAPE")},
        {foot(12, "HOLD", true), none(), none()}},
     {68, 68, 58}, -1, nullptr, 0, brand},
    {"MORE", Side::Dark, 4, {
        {knob(18, "SPREAD"), knob(0, "LEVEL"), none()},
        {list(17, "LFO DIV"), list(19, "SEED"), list(20, "BARS")},
        {choice(13, "MOD TYPE", "Vibrato", "Tremolo"), list(14, "FILTER TYPE"), choice(23, "MIX MODE", "Standard", "Split")},
        {toggle(15, "SYNC"), list(16, "DIVISION"), toggle(22, "TRAILS")}},
     {56, 48, 48, 48}},
    {"BENT", Side::Board, 3, {
        {knob(24, "Drops"), knob(25, "Finger"), knob(26, "Stuck Bit")},
        {knob(27, "Cross"), knob(28, "Moth Holes"), knob(29, "Hum")},
        {choice(30, "Address", "STOCK", "XOR", "SHORT"), toggle(31, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 4, 48, 11, {{-1, 3}, {11, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

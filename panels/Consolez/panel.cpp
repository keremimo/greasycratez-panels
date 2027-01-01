// SPDX-License-Identifier: MIT
// Consolez on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x6c4c38, 0x44281c, 0xffffff, 0xdad4d0, 0xffb060, 0x101012},
    {0x3c2418, 0x1e110a, 0xffffff, 0xd1cdcb, 0xff9040, 0x101012},
    {0x6c4c2c, 0x23180e, 0x130e08, 0xe2dbd5, 0xc7bbaf, 0xc8a046, 0xe22c28},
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
     {68, 68}, -1, banner, 52},
    {"TONE", Side::Dark, 3, {
        {knob(7, "TONE"), knob(8, "DRIVE"), knob(9, "SPACE")},
        {knob(10, "ATTACK"), knob(11, "SUSTAIN"), knob(12, "SPREAD")},
        {knob(0, "LEVEL"), none(), none()}},
     {66, 66, 66}, -1, nullptr, 0, brand},
    {"BENT", Side::Board, 3, {
        {knob(13, "Sag"), knob(14, "Ghost"), knob(15, "Flutter")},
        {knob(16, "Clock"), knob(17, "Ring"), knob(18, "Burn")},
        {choice(19, "Cap", "Stock", "Dark", "Glass"), toggle(20, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 3, 21, 6, {{-1, 2}, {6, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

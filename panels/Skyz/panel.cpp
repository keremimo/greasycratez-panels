// SPDX-License-Identifier: MIT
// Skyz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x2c9cc4, 0x14688c, 0xffffff, 0xffffff, 0xffffff, 0x101012},
    {0x24506c, 0x10293a, 0xffffff, 0xcdd4d9, 0x90e4ff, 0x101012},
    {0x3c6480, 0x132029, 0x0b1217, 0xd8e0e6, 0xb5c4cf, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xff4040};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 5 / 6, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(1, "DECAY"), knob(2, "PRE-DELAY"), knob(6, "MIX")},
        {knob(3, "LOW"), knob(4, "HIGH"), foot(10, "ON", true)}},
     {58, 58}, -1, banner, 84},
    {"MORE", Side::Dark, 3, {
        {knob(5, "SHIMMER"), knob(13, "SWELL"), knob(14, "DUCK")},
        {knob(16, "LOW KEEP"), knob(17, "WIDTH"), knob(0, "LEVEL")},
        {list(7, "VERB"), choice(8, "MOD", "Off", "Light", "Deep"), none()}},
     {68, 68, 60}, -1, nullptr, 0, brand},
    {"VOICE", Side::Dark, 2, {
        {list(11, "VOICE"), list(15, "SYNC"), toggle(18, "TRAILS")},
        {foot(12, "HOLD", true), foot(9, "FAV", true), foot(19, "SAVE FAV", false)}},
     {60, 58}},
    {"BENT", Side::Board, 3, {
        {knob(20, "Gravity"), knob(21, "Weather"), knob(22, "Leak")},
        {knob(23, "Ice"), knob(24, "Rust"), knob(25, "Swarm")},
        {choice(26, "Clock", "DAY", "DUSK", "NIGHT"), toggle(27, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 4, 28, 10, {{-1, 1}, {10, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

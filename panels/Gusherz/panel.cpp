// SPDX-License-Identifier: MIT
// Gusherz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x38322c, 0x1a1714, 0xffffff, 0xd0cfce, 0xf0e4c0, 0x101012},
    {0x403832, 0x221d19, 0xffffff, 0xd2d0cf, 0xffb040, 0x101012},
    {0x6c5434, 0x231b11, 0x130f09, 0xe2ddd6, 0xc7beb2, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xffb030};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 2 / 3, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(7, "TIME L"), knob(8, "FEEDBACK"), knob(9, "TIME R")},
        {knob(2, "WET"), knob(4, "DEPTH"), foot(12, "ON", true)}},
     {60, 60}, -1, banner, 80},
    {"MIX", Side::Dark, 3, {
        {knob(1, "DRY"), knob(3, "RATE"), knob(5, "TONE")},
        {knob(6, "GRIT"), knob(10, "SPACE"), knob(16, "OIL")},
        {knob(0, "LEVEL"), none(), none()}},
     {66, 66, 66}, -1, nullptr, 0, brand},
    {"PLAY", Side::Dark, 2, {
        {list(13, "VOICE"), choice(14, "ROUTE", "Mono", "Miso", "Stereo"), choice(15, "SYNC", "Free", "Tap", "MPC")},
        {foot(11, "TAP", false), none(), none()}},
     {60, 58}},
    {"BENT", Side::Board, 3, {
        {knob(17, "Slip"), knob(18, "Drag"), knob(19, "Leak")},
        {knob(20, "Spark"), knob(21, "Flood"), knob(22, "Swap")},
        {choice(23, "Gear", "Back", "Half", "Double"), toggle(24, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 4, 27, 12, {{-1, 7}, {12, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

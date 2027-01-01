// SPDX-License-Identifier: MIT
// Lowendz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x2c4c50, 0x142c30, 0xffffff, 0xced4d5, 0x80e8e8, 0x101012},
    {0x1c3034, 0x0c181a, 0xffffff, 0xcbcfcf, 0x70dce0, 0x101012},
    {0x34585c, 0x111c1d, 0x091011, 0xd6dede, 0xb2c0c1, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xff8030};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 2 / 3, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(2, "EFFECT"), knob(1, "DRY"), knob(3, "CTRL 1")},
        {knob(4, "CTRL 2"), list(5, "VOICE"), foot(6, "ON", true)}},
     {68, 68}, -1, banner, 56},
    {"TONE", Side::Dark, 3, {
        {knob(7, "TONE"), knob(8, "COMP"), knob(9, "DRIVE")},
        {knob(10, "TIGHT"), knob(11, "PUNCH"), knob(12, "SPREAD")},
        {knob(0, "LEVEL"), none(), none()}},
     {66, 66, 66}, -1, nullptr, 0, brand},
    {"BENT", Side::Board, 3, {
        {knob(13, "Slip"), knob(14, "Fuzz"), knob(15, "Clock")},
        {knob(16, "Growl"), knob(17, "Starve"), knob(18, "Hum")},
        {choice(19, "Divider", "Stock", "Square", "Sub5th"), toggle(20, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 3, 21, 6, {{-1, 2}, {6, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

// SPDX-License-Identifier: MIT
// Tubez on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x58788c, 0x364f60, 0xffffff, 0xffffff, 0xffe0a0, 0x101012},
    {0x364c5c, 0x1b2832, 0xffffff, 0xd0d4d7, 0xffcc78, 0x101012},
    {0x4c6070, 0x181f24, 0x0e1114, 0xdbdfe2, 0xbbc3c9, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xff4030};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 5 / 6, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PROGRAM", Side::Face, 2, {
        {knob(3, "LOW BOOST"), knob(4, "LOW CUT"), knob(6, "HIGH BOOST")},
        {knob(7, "BANDWIDTH"), knob(9, "HIGH CUT"), foot(1, "EQ IN", true)}},
     {68, 68}, -1, banner, 63},
    {"FREQ", Side::Dark, 3, {
        {knob(16, "DRIVE"), knob(17, "MIX"), knob(0, "OUTPUT")},
        {list(2, "LOW FREQ"), list(5, "HIGH FREQ"), list(8, "CUT FREQ")},
        {choice(18, "WORKS ON", "Stereo", "Mid", "Side"), toggle(19, "MATCH"), none()}},
     {68, 60, 54}, -1, nullptr, 0, brand},
    {"MIDS", Side::Dark, 2, {
        {knob(11, "LOW PEAK"), knob(13, "DIP"), knob(15, "HIGH PEAK")},
        {list(10, "LOW PEAK FREQ"), list(12, "DIP FREQ"), list(14, "HIGH PEAK FREQ")}},
     {68, 60}},
    {"BENT", Side::Board, 3, {
        {knob(20, "Ring"), knob(21, "Sag"), knob(22, "Bias")},
        {knob(23, "Wander"), knob(24, "Micro"), knob(25, "Hum")},
        {choice(26, "Caps", "Fresh", "Dry", "Leaky"), toggle(27, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 4, 194, 1, {{-1, 3}, {1, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

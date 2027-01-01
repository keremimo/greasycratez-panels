// SPDX-License-Identifier: MIT
// Jetz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x58b848, 0x348428, 0x101012, 0x101012, 0x0c1a0a, 0xffffff},
    {0x1e3c24, 0x0e2012, 0xffffff, 0xccd1cd, 0x70e058, 0x101012},
    {0x3c5c30, 0x131d0f, 0x0b1109, 0xd8ded6, 0xb5c1b0, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xff4030};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 5 / 6, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(3, "RATE"), knob(2, "RANGE"), knob(1, "COLOR")},
        {knob(6, "MANUAL"), knob(7, "MIX"), foot(5, "ENGAGE", true)}},
     {58, 58}, -1, banner, 84},
    {"MORE", Side::Dark, 3, {
        {knob(8, "STEREO"), knob(13, "LOW KEEP"), knob(14, "DRIVE")},
        {knob(15, "TONE"), knob(16, "ENVELOPE"), knob(17, "GLIDE")},
        {toggle(4, "MATRIX"), toggle(12, "INVERT"), none()}},
     {68, 68, 50}, -1, nullptr, 0, brand},
    {"ERA", Side::Dark, 2, {
        {knob(0, "LEVEL"), none(), none()},
        {list(11, "DIVISION"), choice(9, "ERA", "'76", "Deluxe", "18V"), toggle(10, "SYNC")}},
     {68, 60}},
    {"BENT", Side::Board, 3, {
        {knob(18, "Clk Leak"), knob(19, "Starve"), knob(20, "Limit Off")},
        {knob(21, "Divide"), knob(22, "Aud. Clock"), knob(23, "Wobble")},
        {choice(24, "Wiring", "STOCK", "CROSS", "ZERO"), toggle(25, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 4, 26, 5, {{-1, 3}, {5, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

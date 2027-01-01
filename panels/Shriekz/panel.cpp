// SPDX-License-Identifier: MIT
// Shriekz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x2c80c8, 0x165494, 0xffffff, 0xffffff, 0xf8fcff, 0x101012},
    {0x28505c, 0x142c34, 0xffffff, 0xced5d7, 0x38a0e8, 0x101012},
    {0x2c5478, 0x0e1b26, 0x080f16, 0xd5dde4, 0xafbecc, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xff3020};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 2 / 3, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(1, "VOLUME"), knob(2, "BOOST"), knob(4, "FOCUS")},
        {toggle(5, "OCTAVE"), list(6, "CIRCUIT"), foot(3, "ON", true)}},
     {59, 51}, -1, banner, 90},
    {"DECK", Side::Dark, 2, {
        {knob(7, "BALANCE"), knob(8, "TONE"), knob(9, "BLEND")},
        {knob(10, "OCTAVE 2"), knob(11, "STEADY"), knob(12, "LOW KEEP")}},
     {68, 68}},
    {"OUT", Side::Dark, 2, {
        {knob(13, "GATE"), toggle(14, "SCOOP"), none()},
        {knob(0, "TRIM"), none(), none()}},
     {68, 68}, -1, nullptr, 0, brand},
    {"BENT", Side::Board, 3, {
        {knob(15, "Howl"), knob(16, "Starve"), knob(17, "Cross")},
        {knob(18, "Finger"), knob(19, "Loose Leg"), knob(20, "Whistle")},
        {choice(21, "Diodes", "Stock", "Swap", "LED"), toggle(22, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 4, 23, 3, {{-1, 1}, {3, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

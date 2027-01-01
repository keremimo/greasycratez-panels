// SPDX-License-Identifier: MIT
// Microz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x26262a, 0x0e0e10, 0xffffff, 0xcdcdcd, 0xa88cff, 0x101012},
    {0x2c2a34, 0x141318, 0xffffff, 0xcececf, 0xa88cff, 0x101012},
    {0x5a4c84, 0x1d182a, 0x100e18, 0xdedbe6, 0xc0bbd0, 0xc8a046, 0xe22c28},
    {Cap::Smooth, 0xffffff, 0xe6e2dc, 0xa8a29a, 0xc02824, 0x7a1a18},
    0xff3c30};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 2 / 3, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"SWEEP", Side::Face, 2, {
        {knob(8, "START FREQ"), knob(9, "STOP FREQ"), knob(10, "RATE")},
        {knob(7, "RESONANCE"), knob(1, "TRIGGER"), foot(11, "ON", true)}},
     {68, 68}, -1, banner, 47},
    {"VOICES", Side::Dark, 3, {
        {knob(2, "SUB OCTAVE"), knob(3, "GUITAR"), knob(4, "OCTAVE")},
        {knob(5, "SQUARE WAVE"), knob(6, "ATTACK DELAY"), knob(13, "GAIN")},
        {choice(12, "VOICING", "Guitar", "Bass"), choice(14, "TRACKING", "Raw", "Clean"), list(15, "RETRIG")}},
     {68, 68, 60}},
    {"OUT", Side::Dark, 2, {
        {knob(16, "DRY"), knob(17, "WIDTH"), knob(0, "LEVEL")},
        {choice(18, "CURVE", "RC", "Linear"), none(), none()}},
     {68, 54}, -1, nullptr, 0, brand},
    {"BENT", Side::Board, 3, {
        {knob(19, "Starve"), knob(20, "Divide"), knob(21, "Leak")},
        {knob(22, "Finger"), knob(23, "Bleed"), knob(24, "Cold")},
        {choice(25, "Diodes", "Si", "Ge", "LED"), toggle(26, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 4, 27, 11, {{-1, 8}, {11, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

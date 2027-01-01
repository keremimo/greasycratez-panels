// SPDX-License-Identifier: MIT
// Whirlz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x8c3034, 0x5c1a1e, 0xffffff, 0xe0cfd0, 0xf8ecc8, 0x101012},
    {0x5c2422, 0x341210, 0xffffff, 0xd7cdcc, 0xffb040, 0x101012},
    {0x703428, 0x24110d, 0x140907, 0xe2d6d4, 0xc9b2ad, 0xc8a046, 0xe22c28},
    {Cap::Smooth, 0xfff8e4, 0xeadfc0, 0xa89c7c, 0x3a2a20, 0x5a2420},
    0xff4030};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 5 / 6, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {choice(9, "ROTOR", "Slow", "Fast", "Brake"), knob(1, "SPEED"), choice(3, "RAMP", "Slow", "Med", "Fast")},
        {knob(4, "VOLUME"), knob(7, "PREAMP DRIVE"), foot(10, "ON", true)}},
     {55, 55}, -1, banner, 90},
    {"CABINET", Side::Dark, 2, {
        {choice(2, "MIC", "Front", "Rear"), knob(5, "MIC DISTANCE"), knob(6, "HORN LEVEL")},
        {knob(12, "DRUM LEVEL"), knob(13, "SPREAD"), knob(8, "DRY")}},
     {68, 68}},
    {"SPEED + OUT", Side::Dark, 2, {
        {knob(11, "SLOW SPEED"), choice(15, "SYNC", "Free", "MPC"), list(16, "DIVISION")},
        {knob(14, "TONE"), knob(0, "LEVEL"), none()}},
     {68, 68}, -1, nullptr, 0, brand},
    {"BENT", Side::Board, 3, {
        {knob(17, "Belt Slip"), knob(18, "Wobble"), knob(19, "Rub")},
        {knob(20, "Starve"), knob(21, "Crossover"), knob(22, "Overrev")},
        {choice(23, "Motor", "Stock", "Same", "Chase"), toggle(24, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 4, 25, 10, {{-1, 9}, {10, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

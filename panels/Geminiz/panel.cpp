// SPDX-License-Identifier: MIT
// Geminiz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0xd0d2d6, 0xa4a6ac, 0x101012, 0x353638, 0x3028a0, 0xffffff},
    {0x3830a0, 0x1e185e, 0xffffff, 0xd0cfe3, 0xffd070, 0x101012},
    {0x4c4488, 0x18162c, 0x0e0c18, 0xdbdae7, 0xbbb8d2, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xff4030};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 2 / 3, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PHASE", Side::Face, 3, {
        {knob(1, "RATE 1"), knob(6, "DEPTH A"), knob(7, "FEEDBACK A")},
        {knob(5, "RATE 2"), knob(12, "DEPTH B"), knob(13, "FEEDBACK B")},
        {toggle(14, "PHASOR A"), toggle(15, "PHASOR B"), foot(16, "ENGAGE", true)}},
     {56, 56, 46}, -1, banner, 40},
    {"SWEEP", Side::Dark, 4, {
        {knob(17, "PEDAL"), knob(28, "ENV TO PEDAL"), none()},
        {choice(2, "RATE CONTROL", "MAN", "PED"), choice(3, "SHAPE 1", "SINE", "SQUARE"), choice(4, "SHAPE 2", "SINE", "SQUARE")},
        {choice(8, "SWEEP A", "GEN 1", "PED"), choice(9, "B INPUT", "IN A", "OUT A", "IN B"), choice(10, "SWEEP SYNC", "NORM", "REV")},
        {choice(11, "SWEEP B", "GEN 1", "GEN 2", "PED"), none(), none()}},
     {60, 46, 46, 46}, -1, nullptr, 0, brand},
    {"SYNC", Side::Dark, 2, {
        {toggle(18, "SYNC 1"), list(19, "DIVISION 1"), list(22, "GEN 2 LOCK")},
        {toggle(20, "SYNC 2"), list(21, "DIVISION 2"), none()}},
     {60, 60}},
    {"OUT", Side::Dark, 3, {
        {knob(23, "MIX"), knob(24, "WIDTH"), knob(25, "CENTER")},
        {knob(26, "DRIVE"), knob(27, "LAMP SPEED"), knob(29, "TONE")},
        {knob(0, "LEVEL"), none(), none()}},
     {66, 66, 66}},
    {"BENT", Side::Board, 3, {
        {knob(30, "Lamp Bl."), knob(31, "Stuck"), knob(32, "Flicker")},
        {knob(33, "Ripple"), knob(34, "Sag"), knob(35, "Overwind")},
        {choice(36, "Wiring", "STOCK", "CROSS", "FLIP"), toggle(37, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 5, 38, 16, {{-1, 1}, {16, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

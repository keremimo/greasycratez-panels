// SPDX-License-Identifier: MIT
// Octavez on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0xc83430, 0x981c1c, 0xffffff, 0xfbf4f4, 0xfff4e8, 0x101012},
    {0xe8e2d8, 0xcac2b6, 0x101012, 0x3c3b3a, 0xd03028, 0xffffff},
    {0x8a3434, 0x2c1111, 0x190909, 0xe8d6d6, 0xd3b2b2, 0xc8a046, 0xe22c28},
    {Cap::Smooth, 0xffffff, 0xe6e2dc, 0xa8a29a, 0xc02824, 0x7a1a18},
    0xff4030};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 5 / 6, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(1, "DRY OUTPUT"), knob(2, "-2 OCT"), knob(3, "-1 OCT")},
        {knob(4, "+1 OCT"), knob(5, "+2 OCT"), foot(11, "ON", true)}},
     {68, 68}, -1, banner, 57},
    {"DECK", Side::Dark, 2, {
        {list(6, "DRY FX"), list(7, "Q"), knob(8, "ATTACK")},
        {knob(9, "LP FILTER"), knob(10, "DETUNE"), knob(12, "WIDTH")}},
     {68, 68}},
    {"TONE", Side::Dark, 2, {
        {knob(13, "TIGHT"), knob(14, "TILT"), knob(15, "DRIVE")},
        {choice(16, "STEREO", "Mono", "Stereo"), knob(0, "LEVEL"), none()}},
     {68, 68}, -1, nullptr, 0, brand},
    {"BENT", Side::Board, 3, {
        {knob(17, "Slip"), knob(18, "Cross"), knob(19, "Bit Rot")},
        {knob(20, "Regen"), knob(21, "Bag"), knob(22, "Xtal")},
        {choice(23, "Stops", "Oct", "Quint", "Tierce"), toggle(24, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 4, 25, 11, {{-1, 1}, {11, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

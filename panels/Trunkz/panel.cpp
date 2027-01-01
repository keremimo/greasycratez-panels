// SPDX-License-Identifier: MIT
// Trunkz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0xb8b8b4, 0x8c8c88, 0x101012, 0x1f1f20, 0x1c1814, 0xffffff},
    {0x48443e, 0x24211d, 0xffffff, 0xd3d2d1, 0xf0b030, 0x101012},
    {0x6c5c3c, 0x231d13, 0x13110b, 0xe2ded8, 0xc7c1b5, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xffc030};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 5 / 6, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(3, "SPEED"), knob(4, "INTENSITY"), knob(5, "VOLUME")},
        {knob(2, "BASS"), knob(1, "TREBLE"), foot(7, "ON", true)}},
     {62, 62}, -1, banner, 76},
    {"MORE", Side::Dark, 3, {
        {knob(9, "BARK"), knob(10, "MIDS"), knob(11, "SPARKLE")},
        {knob(12, "WIDTH"), knob(13, "SHAPE"), knob(14, "CABINET")},
        {knob(18, "NOISE"), knob(19, "MIX"), knob(0, "LEVEL")}},
     {66, 66, 66}},
    {"SWITCHES", Side::Dark, 2, {
        {choice(8, "CIRCUIT", "Lamp", "Slide", "Mono"), list(16, "DIVISION"), toggle(15, "SYNC")},
        {toggle(6, "VIBRATO"), toggle(17, "KEY"), none()}},
     {60, 50}, -1, nullptr, 0, brand},
    {"BENT", Side::Board, 3, {
        {knob(20, "Hop"), knob(21, "Stuck Cell"), knob(22, "Loose Bulb")},
        {knob(23, "Aud. Lamp"), knob(24, "Mains"), knob(25, "Starve")},
        {choice(26, "Caps", "STOCK", "TINY", "HUGE"), toggle(27, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 4, 28, 7, {{-1, 3}, {7, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

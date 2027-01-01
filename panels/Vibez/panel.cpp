// SPDX-License-Identifier: MIT
// Vibez on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x26262a, 0x0c0c0e, 0xffffff, 0xcccccd, 0xf4f4f4, 0x101012},
    {0x3a3a3e, 0x1e1e22, 0xffffff, 0xd1d1d1, 0xff4c38, 0x101012},
    {0x5c5048, 0x1d1a17, 0x110e0d, 0xdedcda, 0xc1bcb9, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xff3020};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 5 / 6, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(1, "SPEED"), knob(2, "VOLUME"), knob(4, "INTENSITY")},
        {choice(3, "MODE", "Chorus", "Vibrato"), knob(6, "MIX"), foot(5, "ON", true)}},
     {56, 56}, -1, banner, 88},
    {"DECK", Side::Dark, 3, {
        {knob(7, "THROB"), knob(8, "DRIVE"), knob(9, "STEREO")},
        {knob(10, "TONE"), toggle(11, "SYNC"), list(12, "DIVISION")},
        {knob(13, "RAMP"), knob(0, "LEVEL"), none()}},
     {66, 66, 66}, -1, nullptr, 0, brand},
    {"BENT", Side::Board, 3, {
        {knob(14, "Flicker"), knob(15, "Sticky Cell"), knob(16, "Feedback")},
        {knob(17, "Mains"), knob(18, "Aud. Lamp"), knob(19, "Starve")},
        {choice(20, "Caps", "STOCK", "TINY", "HUGE"), toggle(21, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 3, 22, 5, {{-1, 1}, {5, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

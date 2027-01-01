// SPDX-License-Identifier: MIT
// Stringz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x5c302c, 0x321614, 0xffffff, 0xd7cfce, 0xffb890, 0x101012},
    {0x34201e, 0x180e0d, 0xffffff, 0xcfcccc, 0xff9068, 0x101012},
    {0x6c4038, 0x231412, 0x130c0a, 0xe2d9d7, 0xc7b6b3, 0xc8a046, 0xe22c28},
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
     {64, 64}, -1, banner, 72},
    {"TONE", Side::Dark, 3, {
        {knob(7, "TONE"), knob(8, "ENSEMBLE"), knob(9, "ATTACK")},
        {knob(10, "SPACE"), knob(11, "SPREAD"), knob(0, "LEVEL")},
        {toggle(12, "HOLD"), none(), none()}},
     {68, 68, 50}, -1, nullptr, 0, brand},
    {"BENT", Side::Board, 3, {
        {knob(13, "Rosin"), knob(14, "Drift"), knob(15, "Clock")},
        {knob(16, "Ghost"), knob(17, "Starve"), knob(18, "Flutter")},
        {choice(19, "Voicing", "Stock", "Aged", "Glass"), toggle(20, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 3, 21, 6, {{-1, 2}, {6, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

// SPDX-License-Identifier: MIT
// Bigfuzz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x2a282a, 0x0e0d0e, 0xffffff, 0xcdcdcd, 0xe03038, 0xffffff},
    {0x3a302c, 0x1e1816, 0xffffff, 0xd1cfce, 0xe03038, 0xffffff},
    {0x7a3030, 0x270f0f, 0x160909, 0xe4d6d6, 0xccb0b0, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xff3020};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 2 / 3, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(1, "VOLUME"), knob(2, "TONE"), knob(3, "SUSTAIN")},
        {list(5, "ERA"), none(), foot(4, "ON", true)}},
     {63, 55}, -1, banner, 82},
    {"DECK", Side::Dark, 3, {
        {knob(6, "MIDS"), knob(7, "BASS"), knob(8, "GATE")},
        {knob(9, "BLEND"), knob(10, "BIAS"), toggle(11, "TONE BYP")},
        {knob(0, "TRIM"), none(), none()}},
     {66, 66, 66}, -1, nullptr, 0, brand},
    {"BENT", Side::Board, 3, {
        {knob(12, "Howl"), knob(13, "Doubler"), knob(14, "Finger")},
        {knob(15, "Cold Jt"), knob(16, "Ripple"), knob(17, "Leak")},
        {choice(18, "Diodes", "Si", "Ge", "LED"), toggle(19, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 3, 20, 4, {{-1, 1}, {4, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

// SPDX-License-Identifier: MIT
// Mirrorz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x6c5038, 0x463020, 0xffffff, 0xdad5d1, 0xff70b0, 0x101012},
    {0x3c3028, 0x201914, 0xffffff, 0xd1cfce, 0xff60a8, 0x101012},
    {0x6a4c38, 0x221812, 0x130e0a, 0xe1dbd7, 0xc6bbb3, 0xc8a046, 0xe22c28},
    {Cap::Grooved, 0xf0f0f0, 0xb4b4b8, 0x606066, 0x202024, 0x000000},
    0xff50b0};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 5 / 6, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(1, "MIX"), knob(2, "AMOUNT"), knob(5, "ANIMATE")},
        {knob(4, "VOICES"), list(3, "MODE"), foot(6, "ON", true)}},
     {68, 68}, -1, banner, 38},
    {"FEEL", Side::Dark, 4, {
        {knob(7, "ATTACK"), knob(8, "RELEASE"), knob(9, "SENSE")},
        {knob(10, "GLIDE"), knob(11, "WIDTH"), knob(12, "LOW KEEP")},
        {knob(13, "TONE"), knob(0, "LEVEL"), none()},
        {toggle(14, "HOLD"), toggle(15, "SHIFT FREE"), none()}},
     {54, 54, 54, 36}, -1, nullptr, 0, brand},
    {"BENT", Side::Board, 3, {
        {knob(16, "Blind"), knob(17, "Stuck"), knob(18, "Crack")},
        {knob(19, "Starve"), knob(20, "Flip"), knob(21, "Loop")},
        {choice(22, "Bits", "Full", "8", "5"), toggle(23, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 3, 24, 6, {{-1, 1}, {6, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

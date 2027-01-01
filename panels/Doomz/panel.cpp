// SPDX-License-Identifier: MIT
// Doomz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0xa4a6a8, 0x7c7e80, 0x101012, 0x101012, 0x101214, 0xffffff},
    {0x3c3e42, 0x1e2023, 0xffffff, 0xd1d1d2, 0xf0a02e, 0x101012},
    {0x5c5a54, 0x1d1d1b, 0x11100f, 0xdededd, 0xc1c0be, 0xc8a046, 0xe22c28},
    {Cap::Grooved, 0xf0f0f0, 0xb4b4b8, 0x606066, 0x202024, 0x000000},
    0x50a8ff};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 5 / 6, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 3, {
        {knob(1, "BRITE"), knob(2, "NORMAL"), knob(3, "MASTER")},
        {knob(4, "BASS"), knob(5, "MIDRANGE"), knob(6, "TREBLE")},
        {choice(8, "FRONT", "Off", "Boost", "Fuzz"), knob(0, "LEVEL"), foot(7, "ON", true)}},
     {54, 54, 54}, -1, banner, 38},
    {"AMP", Side::Dark, 3, {
        {knob(9, "FRONT DRIVE"), knob(10, "PRESENCE"), knob(11, "SAG")},
        {knob(13, "GATE"), knob(14, "TIGHT"), knob(15, "LOW KEEP")},
        {knob(16, "BLEND"), list(12, "CAB"), none()}},
     {66, 66, 66}, -1, nullptr, 0, brand},
    {"BENT", Side::Board, 3, {
        {knob(17, "Starve"), knob(18, "Float"), knob(19, "Leak")},
        {knob(20, "Howl"), knob(21, "Cross"), knob(22, "Tear")},
        {choice(23, "Tube", "Fresh", "Tired", "Dead"), toggle(24, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 3, 25, 7, {{-1, 1}, {7, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

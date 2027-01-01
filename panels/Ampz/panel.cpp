// SPDX-License-Identifier: MIT
// Ampz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0xe87424, 0xb84c10, 0x101012, 0x101012, 0x20140c, 0xffffff},
    {0x40302a, 0x1e1612, 0xffffff, 0xd1cfce, 0xff8c34, 0x101012},
    {0x7c4420, 0x28160a, 0x160c06, 0xe5dad2, 0xcdb8aa, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xff4020};
void banner(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, s.option(1, art.frames), at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 5 / 6, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"AMP", Side::Face, 2, {
        {list(1, "AMP"), knob(2, "GAIN"), knob(3, "MASTER")},
        {knob(5, "BASS"), knob(6, "MIDDLE"), knob(7, "TREBLE")}},
     {55, 55}, -1, banner, 90},
    {"TONE", Side::Dark, 3, {
        {knob(4, "SAG"), knob(8, "PRESENCE"), knob(12, "WILD")},
        {knob(13, "INPUT"), knob(14, "GATE"), knob(15, "TIGHT")},
        {knob(16, "EDGE"), knob(0, "LEVEL"), none()}},
     {66, 66, 66}, -1, nullptr, 0, brand},
    {"CABINETS", Side::Dark, 3, {
        {list(9, "CABINET"), knob(10, "MIC PLACE"), knob(11, "AIR")},
        {list(17, "CABINET B"), knob(18, "BLEND"), knob(19, "MIC PLACE B")},
        {knob(20, "SPREAD"), toggle(21, "CABINETS"), knob(22, "THUMP")}},
     {66, 66, 66}},
    {"RIG", Side::Dark, 2, {
        {knob(23, "LOW CUT"), knob(24, "HIGH CUT"), toggle(25, "AMP POWER")},
        {choice(26, "AMPS", "One", "Two"), knob(27, "MIX"), none()}},
     {68, 68}},
    {"BENT", Side::Board, 3, {
        {knob(28, "Starve"), knob(29, "Crossover"), knob(30, "Choke")},
        {knob(31, "Howl"), knob(32, "Hum"), knob(33, "Loose Tube")},
        {choice(34, "Coupling Cap", "2n2", "22n", "220n"), toggle(35, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 5, 37, 25, {{-1, 1}, {25, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

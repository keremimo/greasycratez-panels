// SPDX-License-Identifier: MIT
// Doublez on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x343436, 0x151517, 0xffffff, 0xcfcfcf, 0x70e050, 0x101012},
    {0x262628, 0x101012, 0xffffff, 0xcdcdcd, 0x70e050, 0x101012},
    {0x4c5c34, 0x181d11, 0x0e1109, 0xdbded6, 0xbbc1b2, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0x70ff50};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 2 / 3, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"MICRO", Side::Face, 2, {
        {knob(1, "DETUNE A"), knob(2, "DELAY A"), knob(3, "FEEDBACK")},
        {knob(5, "DETUNE B"), knob(6, "DELAY B"), knob(4, "MIX")}},
     {68, 68}, -1, banner, 54},
    {"VOICE", Side::Dark, 4, {
        {knob(7, "TONE"), knob(8, "WIDTH"), knob(9, "BALANCE")},
        {knob(10, "DRIFT"), knob(11, "CONVERT"), knob(0, "OUTPUT")},
        {list(12, "ALGORITHM"), list(13, "KEY"), list(14, "SCALE")},
        {toggle(15, "SYNC"), none(), none()}},
     {56, 56, 48, 38}, -1, nullptr, 0, brand},
    {"BENT", Side::Board, 3, {
        {knob(16, "Clock"), knob(17, "Address"), knob(18, "Blind")},
        {knob(19, "Cross"), knob(20, "Rot"), knob(21, "Stick")},
        {choice(22, "Math", "Stock", "Wrap", "Fold"), toggle(23, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 3, 144, -1, {{-1, 1}, {-1, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

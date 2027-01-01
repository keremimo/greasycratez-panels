// SPDX-License-Identifier: MIT
// Spellz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0xa4b4bc, 0x80929c, 0x101012, 0x25282b, 0x7c1830, 0xffffff},
    {0x3c4454, 0x20262f, 0xffffff, 0xd1d3d5, 0xff70a8, 0x101012},
    {0x5c5060, 0x1d1a1f, 0x110e11, 0xdedcdf, 0xc1bcc3, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xff50a0};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 2 / 3, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(4, "TIME"), knob(2, "FEEDBACK"), knob(3, "MIX")},
        {knob(7, "COLOR"), knob(6, "DEPTH"), foot(9, "ON", true)}},
     {62, 62}, -1, banner, 76},
    {"PLAY", Side::Dark, 3, {
        {knob(1, "FILTER"), knob(5, "RATE"), knob(14, "SHAPE")},
        {knob(15, "CHAOS"), list(16, "ARP"), knob(17, "SPREAD")},
        {foot(8, "TAP", false), none(), none()}},
     {68, 68, 58}, -1, nullptr, 0, brand},
    {"TIME", Side::Dark, 2, {
        {choice(18, "SYNC", "Free", "Tap", "MPC"), toggle(13, "HALF CLOCK"), toggle(12, "TRAILS")},
        {choice(19, "MIX MODE", "Pan", "Norm"), toggle(11, "LFO SYNC"), knob(0, "TRIM")}},
     {54, 68}},
    {"SWELL", Side::Dark, 2, {
        {knob(20, "SWELL TIME"), knob(21, "SWELL TO"), knob(28, "DUCK")},
        {knob(29, "LOW CUT"), choice(10, "HOLD MODE", "Swell", "Hold"), toggle(22, "LATCH")}},
     {68, 68}},
    {"LFO TO", Side::Dark, 2, {
        {knob(23, "FILTER"), knob(24, "FEEDBACK"), knob(25, "COLOR")},
        {knob(26, "MIX"), knob(27, "SKEW"), none()}},
     {68, 68}},
    {"BENT", Side::Board, 3, {
        {knob(30, "Age"), knob(31, "Skip"), knob(32, "Starve")},
        {knob(33, "Bleed"), knob(34, "Rust"), knob(35, "Stuck")},
        {knob(36, "Flip"), choice(37, "Gear", "Half", "Third", "Quarter"), toggle(38, "Bend")}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 6, 41, 9, {{-1, 4}, {9, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

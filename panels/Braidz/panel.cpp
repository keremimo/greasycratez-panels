// SPDX-License-Identifier: MIT
// Braidz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x2478c8, 0x14508c, 0xffffff, 0xffffff, 0xf4f8ff, 0x101012},
    {0x204c7c, 0x102c4c, 0xffffff, 0xccd4dd, 0xa8b0ff, 0x101012},
    {0x34507c, 0x111a28, 0x090e16, 0xd6dce5, 0xb2bccd, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0x8090ff};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 5 / 6, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"BRAID", Side::Face, 2, {
        {knob(4, "BODY"), knob(8, "EDGE"), knob(12, "SPACE")},
        {knob(13, "TIME"), knob(1, "MIX"), foot(3, "ACTIVE", true)}},
     {68, 68}, -1, banner, 42},
    {"BLEND", Side::Dark, 3, {
        {knob(2, "BLEND"), knob(16, "UNDO"), knob(0, "LEVEL")},
        {knob(17, "ATTACK"), knob(18, "RELEASE"), knob(19, "GATE")},
        {knob(20, "GLIDE"), list(32, "ROUTE"), none()}},
     {66, 66, 66}, -1, nullptr, 0, brand},
    {"BODY", Side::Dark, 3, {
        {knob(5, "BODY TONE"), knob(21, "BODY DRIVE"), knob(22, "BODY CUT")},
        {knob(23, "BODY OCT"), list(6, "BODY RECIPE"), choice(24, "BODY MODE", "Drive", "Pulse")},
        {toggle(7, "BODY LOCK"), none(), none()}},
     {68, 68, 50}},
    {"EDGE", Side::Dark, 3, {
        {knob(9, "EDGE TONE"), knob(25, "EDGE DRIVE"), knob(26, "EDGE RESO")},
        {knob(27, "EDGE OCT"), list(10, "EDGE RECIPE"), choice(28, "EDGE MODE", "Rect", "Reso", "Saw")},
        {toggle(11, "EDGE LOCK"), none(), none()}},
     {68, 68, 50}},
    {"SPACE", Side::Dark, 2, {
        {knob(29, "SEND"), knob(30, "FEEDBACK"), knob(31, "DAMP")},
        {list(14, "SPACE RECIPE"), toggle(15, "SPACE LOCK"), none()}},
     {68, 60}},
    {"BENT", Side::Board, 3, {
        {knob(33, "Sag"), knob(34, "Fray"), knob(35, "Smear")},
        {knob(36, "Slip"), knob(37, "Swap"), knob(38, "Dust")},
        {choice(39, "Bus", "Clean", "Series", "Split"), toggle(40, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 6, 41, 3, {{-1, 4}, {3, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

// SPDX-License-Identifier: MIT
// Teeterz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x3c3860, 0x221f3c, 0xffffff, 0xd1d1d8, 0xff8654, 0x101012},
    {0x3a3450, 0x201c30, 0xffffff, 0xd1d0d5, 0x96e0ba, 0x101012},
    {0x4a4470, 0x181624, 0x0d0c14, 0xdbdae2, 0xbab8c9, 0xc8a046, 0xe22c28},
    {Cap::Smooth, 0xff9060, 0xe85028, 0x802010, 0xffffff, 0x301008},
    0xffc030};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 5 / 6, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {list(1, "TIME"), knob(2, "SPACE"), list(3, "SHAPE")},
        {knob(4, "BALANCE"), choice(7, "SIDE", "A", "B", "Both"), foot(10, "ON", true)}},
     {58, 58}, -1, banner, 84},
    {"LOOPS", Side::Dark, 3, {
        {knob(5, "LEVEL A"), knob(6, "LEVEL B"), list(8, "LINK")},
        {choice(12, "SYNC", "Free", "Tap", "MPC"), choice(13, "RANGE", "Swing", "Ring"), toggle(11, "SWAP")},
        {toggle(14, "FLIP B"), foot(9, "TAP", false), none()}},
     {68, 54, 58}, -1, nullptr, 0, brand},
    {"SHAPE", Side::Dark, 3, {
        {knob(16, "EDGE"), knob(17, "SKEW"), knob(19, "STAGGER")},
        {knob(0, "VOLUME"), none(), none()},
        {toggle(15, "STRAIGHT"), toggle(18, "RESTART"), none()}},
     {68, 68, 50}},
    {"BENT", Side::Board, 3, {
        {knob(20, "Stick"), knob(21, "Skip"), knob(22, "Leak")},
        {knob(23, "Thump"), knob(24, "Drop"), choice(25, "Ratchet", "x1", "x2", "x4")},
        {toggle(26, "Bend"), none(), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 4, 27, 10, {{-1, 1}, {10, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

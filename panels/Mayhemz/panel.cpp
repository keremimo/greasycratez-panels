// SPDX-License-Identifier: MIT
// Mayhemz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x4c545e, 0x2c3239, 0xffffff, 0xd4d6d8, 0xff5040, 0x101012},
    {0x3c434c, 0x20242a, 0xffffff, 0xd1d2d4, 0xff5040, 0x101012},
    {0x505860, 0x1a1c1f, 0x0e1011, 0xdcdedf, 0xbcc0c3, 0xc8a046, 0xe22c28},
    {Cap::Grooved, 0xf0f0f0, 0xb4b4b8, 0x606066, 0x202024, 0x000000},
    0xff4030};
void banner(Canvas& g, const Shown& s, const Area& at) {
    const int pw = 158, ph = at.h - 8, px = at.x + 8, py = at.y + 3;
    g.rrect(float(px), float(py), float(pw), float(ph), 5, 0x121214);
    for (int i = 1; i < 6; ++i) g.fill(px + i * pw / 6, py + 3, 1, ph - 6, white, 0.10f);
    for (int i = 1; i < 4; ++i) g.fill(px + 3, py + i * ph / 4, pw - 6, 1, white, 0.10f);
    const float dx = float(px + 10) + s.value[5] * float(pw - 20), dy = float(py + ph - 10) - s.value[6] * float(ph - 20);
    g.fill(int(dx), py + 2, 1, ph - 4, theme.dark.pick, 0.7f); g.fill(px + 2, int(dy), pw - 4, 1, theme.dark.pick, 0.7f);
    g.disc(dx, dy, 9, theme.dark.pick, 0.45f); g.disc(dx, dy, 5, white);
    const int tx = px + pw + 9;
    blit(g, art, 0, tx, py);
    g.text(tx, py + 30, "X", theme.face.soft, small); g.text(tx, py + 42, s.text[5], theme.face.text, value);
    g.text(tx, py + 59, "Y", theme.face.soft, small); g.text(tx, py + 71, s.text[6], theme.face.text, value);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 2 / 3, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PAD", Side::Face, 2, {
        {knob(5, "X"), knob(6, "Y"), knob(4, "DEPTH")},
        {knob(7, "TAIL"), toggle(10, "MUTE"), foot(8, "HOLD", true)}},
     {55, 55}, -1, banner, 90},
    {"EFFECTS", Side::Dark, 3, {
        {list(1, "EFFECT A"), list(2, "EFFECT B"), list(3, "EFFECT C")},
        {toggle(41, "SWITCH A"), toggle(42, "SWITCH B"), toggle(43, "SWITCH C")},
        {choice(12, "PICK FOR", "A", "B", "C"), none(), none()}},
     {60, 50, 54}, -1, nullptr, 0, brand},
    {"SLOTS", Side::Dark, 4, {
        {knob(13, "DEPTH A"), knob(17, "DEPTH B"), knob(21, "DEPTH C")},
        {list(14, "AXES A"), list(18, "AXES B"), list(22, "AXES C")},
        {list(15, "FLIP A"), list(19, "FLIP B"), list(23, "FLIP C")},
        {choice(16, "WHEN A", "Pad", "Always", "Never"), choice(20, "WHEN B", "Pad", "Always", "Never"), choice(24, "WHEN C", "Pad", "Always", "Never")}},
     {57, 49, 49, 43}},
    {"MOTION + MEM", Side::Dark, 3, {
        {choice(9, "MOTION", "Off", "Record", "Play"), list(29, "MOTION LENGTH"), list(30, "MOTION SPEED")},
        {list(31, "DIRECTION"), list(32, "MOTION STEPS"), none()},
        {list(44, "MEMORY"), toggle(11, "WRITE"), none()}},
     {60, 60, 60}},
    {"FEEL", Side::Dark, 3, {
        {knob(26, "RISE"), knob(27, "RELEASE"), knob(28, "GLIDE")},
        {knob(34, "TAIL TONE"), knob(35, "TAIL WIDE"), knob(36, "KEEP LOW")},
        {knob(0, "VOLUME"), list(33, "TAIL TIME"), choice(25, "ROUTE", "Series", "Parallel")}},
     {66, 66, 66}},
    {"SYNTH", Side::Dark, 2, {
        {list(37, "KEY"), list(38, "SCALE"), list(39, "RANGE")},
        {knob(40, "SYNTH LEVEL"), none(), none()}},
     {60, 68}}};
} // namespace
constexpr Spec panel {&theme, pages, 6, 55, 8, {{-1, 5}, {8, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

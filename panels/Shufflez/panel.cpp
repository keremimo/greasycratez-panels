// SPDX-License-Identifier: MIT
// Shufflez on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0xcfc6b6, 0xb5ab9a, 0x101012, 0x373533, 0xb4502c, 0xffffff},
    {0x3a3632, 0x242220, 0xffffff, 0xd1d1d0, 0xb4502c, 0xffffff},
    {0x6b5a48, 0x221d17, 0x13100d, 0xe1deda, 0xc7c0b9, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x64605c, 0x3a3836, 0x141312, 0xffffff, 0x000000},
    0xff5a40};
void banner(Canvas& g, const Shown& s, const Area& at) {
    const int pw = 158, ph = at.h - 8, px = at.x + 8, py = at.y + 3;
    g.rrect(float(px), float(py), float(pw), float(ph), 5, 0x121214);
    for (int i = 1; i < 6; ++i) g.fill(px + i * pw / 6, py + 3, 1, ph - 6, white, 0.10f);
    for (int i = 1; i < 4; ++i) g.fill(px + 3, py + i * ph / 4, pw - 6, 1, white, 0.10f);
    const float dx = float(px + 10) + s.value[2] * float(pw - 20), dy = float(py + ph - 10) - s.value[1] * float(ph - 20);
    g.fill(int(dx), py + 2, 1, ph - 4, theme.dark.pick, 0.7f); g.fill(px + 2, int(dy), pw - 4, 1, theme.dark.pick, 0.7f);
    g.disc(dx, dy, 9, theme.dark.pick, 0.45f); g.disc(dx, dy, 5, white);
    const int tx = px + pw + 9;
    blit(g, art, 0, tx, py);
    g.text(tx, py + 30, "DELAY", theme.face.soft, small); g.text(tx, py + 42, s.text[2], theme.face.text, value);
    g.text(tx, py + 59, "FRAGMENT", theme.face.soft, small); g.text(tx, py + 71, s.text[1], theme.face.text, value);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 2 / 3, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PLAY", Side::Face, 2, {
        {knob(1, "FRAGMENT"), knob(2, "DELAY"), knob(3, "DENSITY")},
        {knob(4, "FEEDBACK"), knob(5, "PITCH IN"), knob(6, "PITCH OUT")}},
     {55, 55}, -1, banner, 90},
    {"MORE", Side::Dark, 2, {
        {knob(7, "RAND PITCH"), knob(8, "ENVELOPE"), knob(9, "STEREO")},
        {knob(10, "REVERSE"), knob(11, "RAND SIZE"), toggle(12, "FREEZE")}},
     {68, 68}},
    {"OUT", Side::Dark, 2, {
        {knob(13, "MIX"), knob(14, "GLIDE"), knob(15, "WANDER")},
        {knob(0, "LEVEL"), none(), none()}},
     {68, 68}, -1, nullptr, 0, brand}};
} // namespace
constexpr Spec panel {&theme, pages, 3, 16, 12, {{-1, 1}, {12, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

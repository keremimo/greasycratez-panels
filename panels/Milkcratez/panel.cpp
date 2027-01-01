// SPDX-License-Identifier: MIT
// Milkcratez on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x3c3c5c, 0x1e1e34, 0xffffff, 0xd1d1d7, 0xffd640, 0x101012},
    {0x30304a, 0x17172a, 0xffffff, 0xcfcfd4, 0xffd640, 0x101012},
    {0x4c4c70, 0x181824, 0x0e0e14, 0xdbdbe2, 0xbbbbc9, 0xc8a046, 0xe22c28},
    {Cap::Grooved, 0xf0f0f0, 0xb4b4b8, 0x606066, 0x202024, 0x000000},
    0xffd640};
void banner(Canvas& g, const Shown& s, const Area& at) {
    blit(g, art, 0, at.x + (at.w - art.w) / 2, at.y + 2);
    const Area in = glass(g, {at.x, at.y + art.h + 3, at.w, at.h - art.h - 3}, theme.face.soft);
    const int gx = in.x + 6, gw = in.w - 12, gy = in.y + 4, gh = in.h - 8;
    for (int i = 0; i < 19; ++i) {
        const int x = gx + i * gw / 19, w = gw / 19 - 2, up = int(s.value[27 + i] * float(gh)), cap = int(s.value[46 + i] * float(gh - 2));
        g.fill(x, gy + gh - 2, w, 2, theme.dark.pick, 0.35f); // the floor, so the display is plain when nothing plays
        if (up > 0) g.fill(x, gy + gh - up, w, up, theme.dark.pick);
        if (cap > 0) g.fill(x, gy + gh - 2 - cap, w, 2, white);
    }
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 2 / 3, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"VISUAL", Side::Face, 2, {
        {list(1, "VISUAL"), list(2, "PRESET"), list(3, "AUTO")},
        {knob(5, "SPEED"), knob(6, "MOTION"), knob(4, "BLEND")}},
     {52, 60}, -1, banner, 88},
    {"TRIPS", Side::Dark, 2, {
        {toggle(22, "PREVIOUS"), toggle(21, "NEXT"), none()},
        {toggle(227, "FOLDER BACK"), toggle(228, "FOLDER ON"), none()}},
     {60, 60}},
    {"COLOR", Side::Dark, 3, {
        {knob(8, "WAVE"), knob(9, "HUE"), knob(10, "COLOR")},
        {knob(7, "TRAILS"), knob(11, "LIGHT"), knob(0, "SENS")},
        {list(13, "LOOK"), list(12, "MIRROR"), choice(14, "FALL", "Slow", "Medium", "Fast")}},
     {68, 68, 60}},
    {"SCREEN", Side::Dark, 3, {
        {choice(15, "WIDTH", "Thick", "Thin"), list(17, "ORDER"), choice(18, "DETAIL", "Low", "Medium", "High")},
        {list(19, "FRAMES"), choice(20, "SCREEN", "Normal", "Flipped"), none()},
        {toggle(16, "PEAKS"), none(), none()}},
     {60, 60, 50}, -1, nullptr, 0, brand}};
} // namespace
constexpr Spec panel {&theme, pages, 4, 229, -1, {{-1, 1}, {-1, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

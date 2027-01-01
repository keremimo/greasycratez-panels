// SPDX-License-Identifier: MIT
// Limitz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"

using namespace kit;
namespace {
const Theme theme {
    {0x38393c, 0x1c1d1f, 0xffffff, 0xd0d0d1, 0xffb03c, 0x101012},
    {0x2c2d30, 0x141516, 0xffffff, 0xcececf, 0xffb03c, 0x101012},
    {0x5c4c2c, 0x1d180e, 0x110e08, 0xdedbd5, 0xc1bbaf, 0xc8a046, 0xe22c28},
    {Cap::Grooved, 0xf0f0f0, 0xb4b4b8, 0x606066, 0x202024, 0x000000},
    0xffb03c};
void banner(Canvas& g, const Shown& s, const Area& at) {
    const Area in = glass(g, at, theme.face.soft);
    const int gx = in.x + 96, gw = in.w - 102, gy = in.y + 5, gh = in.h - 10;
    const char* names[4] {"INTEGRATED", "SHORT", "PEAK", "MOST CUT"};
    for (int i = 0; i < 4; ++i) {
        const int y = in.y + 6 + i * (in.h - 10) / 4;
        g.text(in.x + 7, y + 1, names[i], 0xa8a49c, small);
        g.text(gx - 8 - g.width(s.text[25 + i], small), y + 1, s.text[25 + i], i == 3 ? 0xff7050 : white, small);
    }
    for (int i = 1; i < 4; ++i) g.fill(gx, gy + i * gh / 4, gw, 1, white, 0.12f);
    for (int i = 0; i < 40; ++i) { // ten a second... 16 seconds: loudness from the bottom, what is cut from the top
        const int x = gx + i * gw / 40, w = std::max(2, gw / 40 - 1), loud = int(s.value[29 + i] * float(gh)), cut = int(s.value[69 + i] * float(gh));
        g.fill(x, gy + gh - loud, w, loud, theme.face.pick, 0.85f); g.fill(x, gy, w, cut, 0xff5038);
    }
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 2 / 3, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"LIMIT", Side::Face, 2, {
        {knob(1, "INPUT"), knob(2, "CEILING"), knob(6, "CLIP")},
        {list(5, "STYLE"), toggle(10, "AUTO RELEASE"), toggle(11, "MATCH")}},
     {59, 51}, -1, banner, 90},
    {"MORE", Side::Dark, 4, {
        {knob(3, "ATTACK"), knob(4, "RELEASE"), knob(7, "HEAT")},
        {knob(8, "BASS SAFE"), knob(9, "LINK"), knob(0, "OUTPUT")},
        {list(13, "METER"), list(14, "TARGET"), toggle(12, "HEAR CUT")},
        {foot(15, "ZERO", false), none(), none()}},
     {54, 54, 46, 44}, -1, nullptr, 0, brand},
    {"BENT", Side::Board, 3, {
        {knob(16, "Stairs"), knob(17, "Pump"), knob(18, "Howl")},
        {knob(19, "Rust"), knob(20, "Wander"), knob(21, "Hum")},
        {choice(22, "FET", "Q1", "Hot", "Blown"), toggle(23, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 3, 109, 11, {{-1, 1}, {11, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

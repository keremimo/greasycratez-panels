// SPDX-License-Identifier: MIT
// Otterz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"

using namespace kit;
namespace {
const Theme theme {
    {0x8ca4b8, 0x64809a, 0x101012, 0x101012, 0x14202c, 0xffffff},
    {0x283440, 0x141c24, 0xffffff, 0xced0d2, 0x58e0e4, 0x101012},
    {0x3c5464, 0x131b20, 0x0b0f12, 0xd8dde0, 0xb5bec4, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0xc8d0d8, 0x8c98a4, 0x3c4650, 0x101418, 0x000000},
    0x58e0e4};
void banner(Canvas& g, const Shown& s, const Area& at) {
    const Area in = glass(g, at, theme.face.soft);
    const char* names[3] {"H", "M", "L"};
    const int left = in.x + 22, w = in.w - 30, h = (in.h - 8) / 3; // -80 to 0 dB: lifted under the left edge, squashed over the right one
    for (int b = 0; b < 3; ++b) {
        const int y = in.y + 4 + b * h, below = int(s.value[13 + b * 4] * float(w)), above = int(s.value[12 + b * 4] * float(w));
        g.text(in.x + 8, y + (h - value.height) / 2, names[b], white, value);
        g.fill(left, y + 2, w, h - 4, 0x1c2024);
        g.fill(left, y + 2, below, h - 4, 0x9a6030); g.fill(left + below - 2, y + 2, 2, h - 4, 0xff9c48);
        g.fill(left + above, y + 2, w - above, h - 4, 0x2c7c48); g.fill(left + above, y + 2, 2, h - 4, 0x58f08c);
        const int level = int(s.value[36 + b] * float(w));
        if (level > 0) g.fill(left, y + h / 2 - 2, level, 4, white, 0.9f);
    }
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 2 / 3, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"MAIN", Side::Face, 2, {
        {knob(1, "DEPTH"), knob(2, "TIME"), knob(7, "MIX")},
        {knob(8, "UPWARD"), knob(9, "DOWNWARD"), knob(10, "DRIVE")}},
     {56, 56}, -1, banner, 88},
    {"LEVELS", Side::Dark, 2, {
        {knob(4, "HIGH"), knob(5, "MID"), knob(6, "LOW")},
        {knob(3, "IN GAIN"), knob(0, "OUT GAIN"), toggle(11, "SOFT CLIP")}},
     {68, 68}},
    {"SPLITS", Side::Dark, 2, {
        {knob(24, "LOW SPLIT"), knob(25, "HIGH SPLIT"), knob(26, "FLOOR")},
        {knob(27, "LINK"), none(), none()}},
     {68, 68}, -1, nullptr, 0, brand},
    {"BANDS", Side::Dark, 4, {
        {knob(12, "HIGH ABOVE"), knob(16, "MID ABOVE"), knob(20, "LOW ABOVE")},
        {knob(13, "HIGH BELOW"), knob(17, "MID BELOW"), knob(21, "LOW BELOW")},
        {knob(14, "HIGH SPEED"), knob(18, "MID SPEED"), knob(22, "LOW SPEED")},
        {toggle(15, "HIGH SOLO"), toggle(19, "MID SOLO"), toggle(23, "LOW SOLO")}},
     {54, 54, 54, 36}},
    {"BENT", Side::Board, 3, {
        {knob(28, "Swap"), knob(29, "Flip"), knob(30, "Swim")},
        {knob(31, "Drool"), knob(32, "Gurgle"), knob(33, "Starve")},
        {choice(34, "Mid Wire", "Norm", "Flip", "Cut"), toggle(35, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 5, 45, 11, {{-1, 1}, {11, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

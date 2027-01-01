// SPDX-License-Identifier: MIT
// Pumpz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"

using namespace kit;
namespace {
const Theme theme {
    {0x34343e, 0x18181e, 0xffffff, 0xcfcfd1, 0xffc83c, 0x101012},
    {0x28282e, 0x121216, 0xffffff, 0xcdcdce, 0xffc83c, 0x101012},
    {0x4c4460, 0x18161f, 0x0e0c11, 0xdbdadf, 0xbbb8c3, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xff4030};
void banner(Canvas& g, const Shown& s, const Area& at) {
    const Area in = glass(g, at, theme.face.soft);
    const int gx = in.x + 6, gw = in.w - 12, gy = in.y + 18, gh = in.h - 22;
    g.text(in.x + 8, in.y + 3, "COMING IN", 0x74e070, small);
    const char* cut = "TAKEN AWAY"; g.text(in.x + in.w - 8 - g.width(cut, small), in.y + 3, cut, 0xff6858, small);
    for (int i = 0; i < 20; ++i) {
        const int x = gx + i * gw / 20, w = gw / 20 - 2, up = int(s.value[51 + i] * float(gh)), down = int(s.value[71 + i] * float(gh));
        for (int y = 0; y < gh; y += 4) g.fill(x, gy + gh - 3 - y, w, 3, y < up ? 0x74e070 : 0x202226);
        for (int y = 0; y < down; y += 4) g.fill(x, gy + y, w, 3, 0xff5040);
    }
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 5 / 6, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"COMP", Side::Face, 2, {
        {knob(1, "THRESHOLD"), knob(2, "RATIO"), knob(3, "ATTACK")},
        {knob(4, "RELEASE"), knob(5, "OUTPUT"), choice(8, "DETECTOR", "RMS", "Peak")}},
     {56, 56}, -1, banner, 88},
    {"CH A", Side::Dark, 3, {
        {knob(6, "GATE"), knob(7, "GATE RATE"), choice(9, "KNEE", "Soft", "Hard")},
        {choice(10, "METER", "Output", "Input"), toggle(11, "BYPASS"), toggle(23, "STEREO LINK")},
        {knob(24, "INPUT"), knob(25, "MIX"), knob(0, "LEVEL")}},
     {68, 54, 68}},
    {"CH B", Side::Dark, 2, {
        {knob(12, "B THRESHOLD"), knob(13, "B RATIO"), knob(14, "B ATTACK")},
        {knob(15, "B RELEASE"), knob(16, "B OUTPUT"), knob(17, "B GATE")}},
     {68, 68}},
    {"CH B 2", Side::Dark, 2, {
        {knob(18, "B GATE RATE"), choice(19, "B DETECTOR", "RMS", "Peak"), choice(20, "B KNEE", "Soft", "Hard")},
        {choice(21, "B METER", "Output", "Input"), toggle(22, "B BYPASS"), none()}},
     {68, 54}, -1, nullptr, 0, brand},
    {"SIDE CHAIN", Side::Dark, 3, {
        {list(26, "SIDE CHAIN"), knob(27, "LOW CUT"), toggle(28, "LISTEN")},
        {list(29, "KICK RATE"), knob(30, "KICK LEVEL"), knob(31, "KICK LENGTH")},
        {knob(32, "KICK SHIFT"), none(), none()}},
     {66, 66, 66}},
    {"REAR", Side::Dark, 2, {
        {choice(33, "OP LEVEL", "+4 dBu", "-10 dBV"), choice(34, "VCA", "Stock", "Modded"), list(35, "HISS")},
        {knob(36, "THUMP"), none(), none()}},
     {60, 68}},
    {"BENT", Side::Board, 3, {
        {knob(37, "Sag"), knob(38, "Flip"), knob(39, "Cross")},
        {knob(40, "Motor"), knob(41, "Chatter"), knob(42, "Finger")},
        {choice(43, "C43 Cap", "22u", ".22u", "220u"), toggle(44, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 7, 91, 11, {{-1, 1}, {11, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

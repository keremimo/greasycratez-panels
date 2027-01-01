// SPDX-License-Identifier: MIT
// Levelz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x5c6064, 0x383b3e, 0xffffff, 0xe2e3e3, 0xffd880, 0x101012},
    {0x3c3f42, 0x1e2022, 0xffffff, 0xd1d1d2, 0xffcc68, 0x101012},
    {0x5c5644, 0x1d1c16, 0x110f0c, 0xdeddda, 0xc1bfb8, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xffb030};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 5 / 6, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"LEVEL", Side::Face, 2, {
        {knob(3, "THRESHOLD"), knob(4, "KNEE"), knob(16, "MIX")},
        {knob(13, "LOW CUT"), knob(14, "TUBE"), knob(15, "MAKE UP")}},
     {68, 68}, -1, banner, 60},
    {"SETUP", Side::Dark, 3, {
        {knob(2, "INPUT"), knob(12, "LINK"), knob(0, "OUTPUT")},
        {list(5, "TIME"), list(17, "SIDE CHAIN"), list(1, "CHANNEL 2")},
        {list(10, "MODE"), list(11, "METER"), none()}},
     {68, 60, 60}, -1, nullptr, 0, brand},
    {"CH 2", Side::Dark, 2, {
        {knob(6, "INPUT 2"), knob(7, "THRESHOLD 2"), knob(8, "KNEE 2")},
        {list(9, "TIME 2"), none(), none()}},
     {68, 60}},
    {"BENT", Side::Board, 3, {
        {knob(18, "Starve"), knob(19, "Thump"), knob(20, "Lag")},
        {knob(21, "Ping"), knob(22, "Doze"), knob(23, "Arc")},
        {choice(24, "Tubes", "Stock", "Sharp", "Gassy"), toggle(25, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 4, 110, -1, {{-1, 3}, {-1, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

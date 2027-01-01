// SPDX-License-Identifier: MIT
// Hallz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x3058c0, 0x182f78, 0xffffff, 0xdce1ef, 0xffffff, 0x101012},
    {0xece3cc, 0xc8bfa6, 0x101012, 0x3c3a37, 0xb02c1c, 0xffffff},
    {0x4c5880, 0x181c29, 0x0e1017, 0xdbdee6, 0xbbc0cf, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xff4030};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 2 / 3, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"HALL", Side::Face, 2, {
        {knob(2, "REVERB TIME"), knob(5, "SIZE"), knob(14, "MIX")},
        {knob(3, "SHAPE"), knob(4, "SPREAD"), foot(27, "ENGAGE", true)}},
     {66, 66}, -1, banner, 68},
    {"TANK", Side::Dark, 2, {
        {knob(6, "HF CUTOFF"), knob(10, "RT HF CUT"), knob(7, "PREDELAY")},
        {knob(8, "BASS MULT"), knob(9, "CROSSOVER"), knob(11, "DIFFUSION")}},
     {68, 68}},
    {"ROOM", Side::Dark, 3, {
        {knob(15, "SPIN"), knob(16, "WANDER"), knob(17, "SHELF")},
        {knob(12, "DECAY OPT"), list(1, "ALGORITHM"), none()},
        {foot(28, "HOLD", true), none(), none()}},
     {68, 68, 58}, -1, nullptr, 0, brand},
    {"ECHOES", Side::Dark, 3, {
        {knob(18, "ECHO L>L"), knob(19, "ECHO R>R"), knob(20, "ECHO R>L")},
        {knob(21, "ECHO L>R"), knob(22, "DELAY L>L"), knob(23, "DELAY R>R")},
        {knob(24, "DELAY R>L"), knob(25, "DELAY L>R"), none()}},
     {66, 66, 66}},
    {"OUT", Side::Dark, 3, {
        {knob(0, "OUTPUT"), knob(30, "DUCK"), knob(31, "WIDTH")},
        {knob(29, "LOW CUT"), knob(26, "TAIL LEVEL"), none()},
        {choice(13, "LINK", "Reverb", "Effects"), list(32, "SYNC"), none()}},
     {68, 68, 60}},
    {"BENT", Side::Board, 3, {
        {knob(33, "Convert"), knob(34, "Ring"), knob(35, "Spin Out")},
        {knob(36, "Backward"), knob(37, "Clock"), knob(38, "Bit Rot")},
        {knob(39, "Solder"), choice(40, "Wire", "Norm", "Cross", "Hot"), toggle(41, "Bend")}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 6, 92, 27, {{-1, 2}, {27, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

// SPDX-License-Identifier: MIT
// Mutantz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x5c30c0, 0x341478, 0xffffff, 0xd7cee9, 0xb8f040, 0x101012},
    {0x3c2080, 0x1e0e48, 0xffffff, 0xd1ccdd, 0xb8f040, 0x101012},
    {0x543c88, 0x1b132c, 0x0f0b18, 0xddd8e7, 0xbeb5d2, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0xc0f060, 0x78b020, 0x304c08, 0x101804, 0x000000},
    0x70ff50};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 5 / 6, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"FILTER", Side::Face, 2, {
        {knob(12, "L CUTOFF"), knob(13, "L RESO"), knob(11, "L ENV SWEEP")},
        {knob(25, "R CUTOFF"), knob(26, "R RESO"), knob(24, "R ENV SWEEP")}},
     {68, 68}, -1, banner, 52},
    {"LEFT", Side::Dark, 4, {
        {knob(4, "L SENS"), knob(5, "L ATTACK"), knob(6, "L RELEASE")},
        {knob(7, "L RATE"), knob(9, "L DEPTH"), knob(37, "L LOW CUT")},
        {list(2, "L ENV FROM"), choice(3, "L MODE", "Env", "Gate"), list(8, "L WAVE")},
        {choice(10, "L LFO TO", "VCF", "Both", "VCA"), choice(14, "L VCA", "Out", "In"), none()}},
     {55, 55, 47, 41}, -1, nullptr, 0, brand},
    {"RIGHT", Side::Dark, 4, {
        {knob(17, "R SENS"), knob(18, "R ATTACK"), knob(19, "R RELEASE")},
        {knob(20, "R RATE"), knob(22, "R DEPTH"), knob(38, "R LOW CUT")},
        {list(15, "R ENV FROM"), choice(16, "R MODE", "Env", "Gate"), list(21, "R WAVE")},
        {choice(23, "R LFO TO", "VCF", "Both", "VCA"), choice(27, "R VCA", "Out", "In"), none()}},
     {55, 55, 47, 41}},
    {"MIX", Side::Dark, 4, {
        {knob(28, "DRIVE"), knob(29, "MIX"), knob(39, "MAKE UP")},
        {knob(31, "PHASE"), knob(32, "SMOOTH"), knob(36, "OFFSET")},
        {knob(34, "CHOP"), knob(35, "CHOP WIDTH"), knob(0, "OUTPUT")},
        {toggle(1, "LINK"), toggle(30, "SYNC"), toggle(33, "RESTART")}},
     {54, 54, 54, 36}},
    {"BENT", Side::Board, 3, {
        {knob(40, "Split"), knob(41, "Cross"), knob(42, "Drip")},
        {knob(43, "Melt"), knob(44, "Choke"), knob(45, "Swap")},
        {choice(46, "Rail", "15V", "9V", "3V"), toggle(47, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 5, 96, -1, {{-1, 12}, {-1, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

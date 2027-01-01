// SPDX-License-Identifier: MIT
// Phantomz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x8cbc80, 0x689860, 0x101012, 0x1b1f1b, 0x10180e, 0xffffff},
    {0x30442f, 0x1a271a, 0xffffff, 0xcfd3cf, 0xb0ca9e, 0x101012},
    {0x4c6844, 0x182116, 0x0e130c, 0xdbe1da, 0xbbc6b8, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xff3020};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 5 / 6, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 3, {
        {knob(1, "TONE"), knob(2, "ROOT"), knob(3, "MIX")},
        {knob(4, "DECAY"), list(5, "CHORD"), knob(6, "VOLUME")},
        {list(7, "MODEL"), none(), foot(12, "ON", true)}},
     {54, 54, 46}, -1, banner, 46},
    {"TOUCH", Side::Dark, 3, {
        {knob(14, "POSITION"), knob(15, "TOUCH 1"), list(18, "TOUCH 2")},
        {knob(19, "TOUCH 3"), list(17, "VOICING"), knob(16, "TIME")},
        {toggle(8, "PULSE"), toggle(9, "LAYER"), toggle(11, "TOUCH")}},
     {68, 68, 50}},
    {"PATTERN", Side::Dark, 3, {
        {knob(26, "HUMAN"), knob(29, "SPREAD"), none()},
        {list(24, "MODE"), list(25, "PATTERN"), choice(28, "SYNC", "MPC", "Free")},
        {toggle(27, "FOLLOW"), foot(10, "STRIKE", false), none()}},
     {68, 60, 58}, -1, nullptr, 0, brand},
    {"SPACE", Side::Dark, 3, {
        {knob(13, "REVERB"), knob(20, "FILTER"), list(21, "LIMIT")},
        {knob(23, "EXCITER"), knob(30, "DUCK"), knob(31, "LOW CUT")},
        {knob(0, "LEVEL"), choice(22, "PLACE", "Pre", "Post"), none()}},
     {66, 66, 66}},
    {"NOTES", Side::Dark, 2, {
        {knob(32, "NOTE 1"), knob(33, "NOTE 2"), knob(34, "NOTE 3")},
        {knob(35, "NOTE 4"), knob(36, "NOTE 5"), knob(37, "NOTE 6")}},
     {68, 68}},
    {"BENT", Side::Board, 3, {
        {knob(38, "Crack"), knob(39, "Flat"), knob(40, "Tie")},
        {knob(41, "Bridge"), knob(42, "Stuck"), knob(43, "Pump")},
        {choice(44, "Bank", "Stock", "Up", "Mixed"), toggle(45, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 6, 46, 12, {{-1, 1}, {12, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

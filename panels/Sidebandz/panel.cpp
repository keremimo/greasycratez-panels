// SPDX-License-Identifier: MIT
// Sidebandz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0xfbf9f4, 0xe0dcd2, 0x101012, 0x414040, 0x2c3068, 0xffffff},
    {0x343868, 0x1a1c3c, 0xffffff, 0xcfd0d9, 0xff9430, 0x101012},
    {0x5c4470, 0x1d1624, 0x110c14, 0xdedae2, 0xc1b8c9, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xff9030};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 5 / 6, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(1, "SHIFT"), knob(2, "FEEDBACK"), knob(3, "DELAY")},
        {knob(4, "BLEND"), foot(12, "SHIFT", true), foot(13, "ON", true)}},
     {68, 68}, -1, banner, 57},
    {"SHIFT", Side::Dark, 3, {
        {knob(5, "RATE"), knob(6, "DEPTH"), list(11, "WAVE")},
        {list(7, "MODE"), list(10, "RANGE"), knob(31, "FINE")},
        {list(8, "REPEATS"), list(9, "LENGTH"), knob(15, "TONE")}},
     {66, 66, 66}},
    {"L + R", Side::Dark, 2, {
        {knob(14, "SHIFT L/R"), knob(16, "DELAY L/R"), knob(17, "BLEND L/R")},
        {knob(18, "PHASE L/R"), knob(19, "DEPTH L/R"), list(20, "MOD TO")}},
     {68, 68}},
    {"ROUTE", Side::Dark, 4, {
        {list(21, "STRUCTURE"), choice(22, "DELAY CLOCK", "Free", "Tap", "MPC"), choice(23, "RATE CLOCK", "Free", "Tap", "MPC")},
        {foot(24, "TAP", false), list(25, "BYPASS"), choice(26, "SPLIT", "Linked", "Split")},
        {knob(27, "SHIFT R"), choice(28, "INPUT", "Stereo", "Mono"), knob(0, "LEVEL")},
        {toggle(29, "HOLD SHIFT"), toggle(30, "HOLD ON"), none()}},
     {50, 50, 58, 40}, -1, nullptr, 0, brand},
    {"DIAL", Side::Dark, 3, {
        {knob(32, "SQUELCH"), knob(33, "MIXTURE"), knob(34, "REGEN")},
        {choice(35, "REGEN FROM", "Down", "Up", "Combi"), knob(36, "DENSITY"), list(37, "DIAL LAW")},
        {knob(38, "LOW KEEP"), knob(39, "CEILING"), knob(40, "SELF FM")}},
     {66, 66, 66}},
    {"BENT", Side::Board, 3, {
        {knob(41, "Leak"), knob(42, "Whine"), knob(43, "Drift")},
        {knob(44, "Lock"), knob(45, "Scramble"), knob(46, "Starve")},
        {choice(47, "Osc", "SINE", "SQUARE", "STEPS"), toggle(48, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 6, 49, 13, {{-1, 1}, {13, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

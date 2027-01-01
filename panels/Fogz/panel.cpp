// SPDX-License-Identifier: MIT
// Fogz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0xd2d8d6, 0xa8b2ae, 0x101012, 0x363839, 0x14402f, 0xffffff},
    {0x38504a, 0x1c2b27, 0xffffff, 0xd0d5d3, 0xa8dcc8, 0x101012},
    {0x4c6058, 0x181f1c, 0x0e1110, 0xdbdfde, 0xbbc3c0, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xffb030};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 2 / 3, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"FOG", Side::Face, 2, {
        {knob(3, "SPEED"), knob(4, "START"), list(5, "LENGTH")},
        {list(2, "MODE"), knob(1, "MIX"), foot(16, "FREEZE", true)}},
     {66, 66}, -1, banner, 67},
    {"LOOP", Side::Dark, 3, {
        {knob(7, "SLIP"), knob(8, "WINDOW"), knob(9, "WANDER")},
        {list(10, "SNAP"), choice(6, "SYNC", "Free", "Sync"), knob(20, "GLIDE")},
        {list(18, "CATCH SIZE"), foot(17, "CATCH", false), foot(19, "RESTORE", false)}},
     {68, 68, 60}},
    {"OUT", Side::Dark, 3, {
        {knob(11, "RATE"), knob(12, "PRESS"), knob(13, "ERODE")},
        {knob(14, "TONE"), knob(15, "CLIP"), knob(33, "WIDTH")},
        {knob(0, "VOLUME"), none(), none()}},
     {66, 66, 66}, -1, nullptr, 0, brand},
    {"TAPE", Side::Dark, 2, {
        {knob(21, "AGE"), knob(22, "WOW"), knob(23, "FLUTTER")},
        {knob(24, "NOISE"), knob(25, "BIAS"), knob(26, "DROPOUT")}},
     {68, 68}},
    {"GRAIN", Side::Dark, 2, {
        {knob(27, "GRAIN PITCH"), knob(28, "GRAIN SIZE"), knob(29, "DENSITY")},
        {knob(30, "SPRAY"), knob(31, "SCATTER"), knob(32, "BACKWARDS")}},
     {68, 68}},
    {"SPEC", Side::Dark, 3, {
        {knob(34, "FOCUS"), knob(35, "SPEC PITCH"), knob(36, "BLUR")},
        {knob(37, "GATE"), knob(38, "COMB"), knob(39, "DRIFT")},
        {knob(40, "SHIFT"), list(41, "KEY"), list(42, "CHORD")}},
     {66, 66, 66}},
    {"DICE", Side::Dark, 2, {
        {foot(43, "DICE", false), toggle(44, "LOCK LOOP"), toggle(45, "LOCK MOVE")},
        {toggle(46, "LOCK FOG"), toggle(47, "LOCK OUT"), none()}},
     {58, 50}},
    {"BENT", Side::Board, 3, {
        {knob(48, "Jump"), knob(49, "Xtal"), knob(50, "Bit Rot")},
        {knob(51, "Leak"), knob(52, "Starve"), knob(53, "Crackle")},
        {choice(54, "RAM", "16 Bit", "12 Bit", "8 Bit"), toggle(55, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 8, 152, 16, {{-1, 3}, {16, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

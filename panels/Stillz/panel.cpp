// SPDX-License-Identifier: MIT
// Stillz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x242a5c, 0x12163a, 0xffffff, 0xcdced7, 0x58f078, 0x101012},
    {0x283064, 0x141838, 0xffffff, 0xcecfd8, 0x58f078, 0x101012},
    {0x38507c, 0x121a28, 0x0a0e16, 0xd7dce5, 0xb3bccd, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0x40ff60};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 2 / 3, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(4, "DECAY"), knob(2, "EFFECT"), knob(3, "ATTACK")},
        {knob(7, "GLISS"), knob(1, "DRY"), foot(11, "EFFECTS", true)}},
     {60, 60}, -1, banner, 80},
    {"SYNTH", Side::Dark, 3, {
        {knob(5, "THRESHOLD"), knob(6, "LAYER"), knob(9, "DEPTH")},
        {knob(8, "RATE"), list(10, "TYPE"), list(12, "MODE")},
        {toggle(13, "FREEZE"), foot(14, "GRAB", false), toggle(15, "LOCK")}},
     {68, 68, 58}},
    {"OUT", Side::Dark, 2, {
        {knob(17, "LOW CUT"), knob(18, "WIDTH"), knob(0, "LEVEL")},
        {list(16, "CLOCK"), none(), none()}},
     {68, 60}, -1, nullptr, 0, brand},
    {"EXP", Side::Dark, 3, {
        {knob(19, "EXP"), knob(21, "TOE ATTACK"), knob(22, "TOE DECAY")},
        {knob(23, "TOE THRESH"), knob(24, "TOE LAYER"), knob(25, "TOE GLISS")},
        {knob(26, "TOE RATE"), knob(27, "TOE DEPTH"), choice(20, "EXP MODE", "Effect", "Morph")}},
     {66, 66, 66}},
    {"BENT", Side::Board, 3, {
        {knob(28, "Drift"), knob(29, "Stretch"), knob(30, "Rot")},
        {knob(31, "Stick"), knob(32, "Crush"), knob(33, "Bleed")},
        {choice(34, "Read", "All", "Odd", "High"), toggle(35, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 5, 36, 11, {{-1, 4}, {11, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

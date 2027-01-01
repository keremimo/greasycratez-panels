// SPDX-License-Identifier: MIT
// Scatterz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x3c3e3c, 0x202220, 0xffffff, 0xd1d1d1, 0xf0c464, 0x101012},
    {0x2c2e2e, 0x161818, 0xffffff, 0xcecfcf, 0xf0c464, 0x101012},
    {0x5c5434, 0x1d1b11, 0x110f09, 0xdeddd6, 0xc1beb2, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xff4030};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 5 / 6, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(1, "SPACE"), knob(2, "MIX"), knob(3, "PREAMP")},
        {knob(4, "FILTER"), knob(5, "DWELL"), foot(13, "ENGAGE", true)}},
     {58, 58}, -1, banner, 84},
    {"PLAY", Side::Dark, 3, {
        {knob(6, "RATE"), knob(7, "AMOUNT"), knob(0, "LEVEL")},
        {list(9, "MODE"), choice(10, "WAVE", "Sine", "Random"), list(11, "SYNC")},
        {choice(8, "AUX MODE", "Morph", "Freeze"), toggle(12, "AUX"), none()}},
     {68, 60, 54}, -1, nullptr, 0, brand},
    {"SPACE", Side::Dark, 3, {
        {knob(14, "SPREAD"), knob(15, "GRIT"), knob(29, "SMEAR")},
        {knob(30, "DUCK"), knob(31, "LOW CUT"), none()},
        {toggle(32, "DRY KILL"), toggle(33, "MONO IN"), toggle(34, "TRAILS")}},
     {68, 68, 50}},
    {"MORPH + FM", Side::Dark, 2, {
        {knob(25, "MORPH SPACE"), knob(26, "MORPH DWELL"), knob(27, "MORPH FILTER")},
        {knob(28, "MORPH MIX"), knob(16, "FM AMOUNT"), knob(17, "FM RATE")}},
     {68, 68}},
    {"LFO TO", Side::Dark, 3, {
        {knob(18, "SPACE"), knob(19, "DWELL"), knob(20, "FILTER")},
        {knob(21, "MIX"), knob(22, "PREAMP"), none()},
        {knob(23, "RISE"), knob(24, "FALL"), none()}},
     {66, 66, 66}},
    {"BENT", Side::Board, 3, {
        {knob(35, "Stick"), knob(36, "Slip"), knob(37, "Wires")},
        {knob(38, "Drop"), knob(39, "Back"), knob(40, "Starve")},
        {knob(41, "Cross"), toggle(42, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 6, 43, 13, {{-1, 1}, {13, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

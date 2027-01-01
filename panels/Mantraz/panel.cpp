// SPDX-License-Identifier: MIT
// Mantraz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x2c2a28, 0x121110, 0xffffff, 0xcececd, 0xd8a658, 0x101012},
    {0x2e2b27, 0x161412, 0xffffff, 0xcececd, 0xd8a658, 0x101012},
    {0x5c4a2c, 0x1d180e, 0x110d08, 0xdedbd5, 0xc1baaf, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xffb02c};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 5 / 6, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"MANTRA", Side::Face, 3, {
        {list(1, "TIME"), knob(2, "FEEDBACK"), knob(5, "DRY/WET")},
        {list(3, "MODE"), knob(9, "CUTOFF"), knob(11, "DRIVE")},
        {foot(4, "TAP", false), foot(8, "HOLD", true), foot(15, "ENGAGE", true)}},
     {55, 55, 45}, -1, banner, 44},
    {"FILTER + IN", Side::Dark, 3, {
        {knob(10, "RESONANCE"), knob(6, "IN LEVEL"), none()},
        {list(12, "VCF MODE"), list(13, "ROUTE"), list(7, "SYNC")},
        {choice(31, "INPUT", "Soft", "Clean"), toggle(14, "SEND"), none()}},
     {68, 60, 54}, -1, nullptr, 0, brand},
    {"MOTION", Side::Dark, 3, {
        {list(16, "TIME RATE"), list(17, "TIME WAVE"), knob(18, "TIME DEPTH")},
        {list(20, "VCF RATE"), list(21, "VCF WAVE"), knob(22, "VCF DEPTH")},
        {knob(19, "TIME CROSS"), knob(23, "VCF CROSS"), none()}},
     {66, 66, 66}},
    {"TONE", Side::Dark, 3, {
        {knob(24, "BITS"), knob(25, "SAMPLE RATE"), knob(26, "NOISE")},
        {knob(27, "RATE MOD"), knob(28, "WIDTH"), knob(29, "DUCK")},
        {knob(30, "LOW CUT"), knob(0, "VOLUME"), none()}},
     {66, 66, 66}},
    {"BENT", Side::Board, 3, {
        {knob(32, "Sag"), knob(33, "Skip"), knob(34, "Crackle")},
        {knob(35, "Clock"), knob(36, "Howl"), knob(37, "Ghost")},
        {choice(38, "Wire", "Norm", "Cross", "Oct"), toggle(39, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 5, 45, 15, {{-1, 1}, {15, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

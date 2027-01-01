// SPDX-License-Identifier: MIT
// Rotorz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0xa8b09c, 0x848e78, 0x101012, 0x1d1e1e, 0x2c2418, 0xffffff},
    {0x34302a, 0x1a1814, 0xffffff, 0xcfcfce, 0xd8a850, 0x101012},
    {0x5c5040, 0x1d1a14, 0x110e0c, 0xdedcd9, 0xc1bcb6, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xff4030};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 5 / 6, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"CABINET", Side::Face, 2, {
        {choice(1, "ROTOR SPEED", "Slow", "Brake", "Fast"), knob(2, "DRIVE"), knob(3, "HORN / DRUM")},
        {knob(4, "MIX"), knob(9, "ROOM"), knob(0, "LEVEL")}},
     {55, 55}, -1, banner, 90},
    {"MICS", Side::Dark, 2, {
        {knob(5, "MIC DISTANCE"), knob(6, "MIC SPREAD"), list(7, "MIC TYPE")},
        {list(8, "MIC PLACE"), knob(10, "ROOM SIZE"), knob(11, "DRUM WIDTH")}},
     {68, 68}},
    {"AMP", Side::Dark, 2, {
        {list(12, "AMP"), knob(13, "BIAS"), knob(14, "SAG")},
        {choice(15, "INPUT", "L + R", "Left", "Right"), list(16, "CABINET"), none()}},
     {68, 60}, -1, nullptr, 0, brand},
    {"TONE", Side::Dark, 3, {
        {knob(17, "HORN TONE"), knob(18, "DRUM TONE"), knob(19, "DOPPLER")},
        {knob(20, "SLOW SPEED"), knob(21, "FAST SPEED"), knob(22, "DRUM RATIO")},
        {knob(23, "BELT WANDER"), knob(31, "MOTOR NOISE"), none()}},
     {66, 66, 66}},
    {"MOTORS", Side::Dark, 2, {
        {knob(24, "HORN RISE"), knob(25, "HORN FALL"), knob(26, "DRUM RISE")},
        {knob(27, "DRUM FALL"), toggle(28, "HORN MOTOR"), toggle(29, "DRUM MOTOR")}},
     {68, 68}},
    {"SPEED", Side::Dark, 2, {
        {list(30, "DRUM FAST"), list(32, "AUTO SPEED"), knob(33, "SENSITIVITY")},
        {choice(34, "FAST SYNC", "Free", "MPC"), list(35, "DIVISION"), none()}},
     {68, 60}},
    {"BENT", Side::Board, 3, {
        {knob(36, "Torn Cone"), knob(37, "Loose Wire"), knob(38, "Bent Shaft")},
        {knob(39, "Variac"), knob(40, "Dry Bearing"), knob(41, "Cap Swap")},
        {choice(42, "Wiring", "Stock", "Swap", "Phase"), toggle(43, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 7, 44, -1, {{-1, 1}, {-1, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

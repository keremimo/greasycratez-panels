// SPDX-License-Identifier: MIT
// Wallz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x8c646c, 0x664850, 0xffffff, 0xf8f7f7, 0xffd8dc, 0x101012},
    {0x4a3a40, 0x2c2227, 0xffffff, 0xd4d1d2, 0xf4b8b8, 0x101012},
    {0x6c4a54, 0x23181b, 0x130d0f, 0xe2dbdd, 0xc7babe, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xffd030};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 5 / 6, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(1, "TUNE"), knob(2, "MIX"), knob(3, "DRIVE")},
        {knob(4, "DAMPING"), knob(5, "DECAY"), foot(13, "ENGAGE", true)}},
     {63, 63}, -1, banner, 74},
    {"PLAY", Side::Dark, 3, {
        {knob(6, "LFO RATE"), knob(7, "LFO AMOUNT"), knob(0, "LEVEL")},
        {list(8, "MODE"), choice(9, "WAVE", "Periodic", "Random"), choice(11, "OCTAVE", "0", "+1", "-1")},
        {choice(10, "AUX MODE", "Morph", "Strum"), toggle(12, "AUX"), toggle(16, "STRUM")}},
     {68, 60, 54}},
    {"TUNING", Side::Dark, 2, {
        {list(17, "KEY"), toggle(18, "QUANTIZE"), list(20, "TUNING")},
        {knob(19, "FINE"), knob(21, "STRUM TIME"), list(22, "GRID")}},
     {60, 68}},
    {"TONE + LFO", Side::Dark, 3, {
        {knob(14, "BUZZ"), knob(15, "SPREAD"), knob(23, "BODY")},
        {knob(24, "LOW CUT"), knob(25, "SHAPE"), knob(26, "SKEW")},
        {knob(33, "RISE"), knob(34, "FALL"), toggle(27, "SYNC")}},
     {66, 66, 66}},
    {"LFO TO", Side::Dark, 2, {
        {knob(28, "TUNE"), knob(29, "MIX"), knob(30, "DRIVE")},
        {knob(31, "DAMPING"), knob(32, "DECAY"), none()}},
     {68, 68}, -1, nullptr, 0, brand},
    {"MORPH", Side::Dark, 2, {
        {knob(35, "MORPH TUNE"), knob(36, "MORPH MIX"), knob(37, "MORPH DRIVE")},
        {knob(38, "MORPH DAMP"), knob(39, "MORPH DECAY"), toggle(40, "TRAILS")}},
     {68, 68}},
    {"BENT", Side::Board, 3, {
        {knob(41, "Slip Peg"), knob(42, "Crack"), knob(43, "Rust")},
        {knob(44, "Starve"), knob(45, "Cross"), knob(46, "Stuck")},
        {knob(47, "Hammer"), toggle(48, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 7, 49, 13, {{-1, 1}, {13, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

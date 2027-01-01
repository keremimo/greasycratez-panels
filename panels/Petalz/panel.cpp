// SPDX-License-Identifier: MIT
// Petalz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0xe4b450, 0xbc8c2c, 0x101012, 0x2f2719, 0x1c3440, 0xffffff},
    {0x24404c, 0x112229, 0xffffff, 0xcdd2d4, 0xffb050, 0x101012},
    {0x6c5830, 0x231c0f, 0x131009, 0xe2ded6, 0xc7c0b0, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xff5030};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 5 / 6, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PETALS", Side::Face, 2, {
        {list(4, "LENGTH"), knob(5, "HOLD"), knob(6, "SMOOTH")},
        {knob(7, "DEPTH"), knob(1, "MIX"), foot(43, "FREEZE", true)}},
     {68, 68}, -1, banner, 55},
    {"MOVE", Side::Dark, 3, {
        {knob(8, "AMP"), knob(9, "FILTER"), knob(10, "PAN")},
        {knob(11, "BINAURAL"), knob(3, "HITS"), knob(2, "SOFT CLIP")},
        {knob(0, "VOLUME"), foot(68, "DICE", false), foot(69, "BACK", false)}},
     {66, 66, 66}},
    {"WAVE 1-3", Side::Dark, 4, {
        {knob(12, "W1 RATIO"), knob(13, "W1 LEVEL"), knob(14, "W1 PHASE")},
        {knob(16, "W2 RATIO"), knob(17, "W2 LEVEL"), knob(18, "W2 PHASE")},
        {knob(20, "W3 RATIO"), knob(21, "W3 LEVEL"), knob(22, "W3 PHASE")},
        {toggle(15, "W1 ON"), toggle(19, "W2 ON"), toggle(23, "W3 ON")}},
     {54, 54, 54, 36}},
    {"WAVE 4-6", Side::Dark, 4, {
        {knob(24, "W4 RATIO"), knob(25, "W4 LEVEL"), knob(26, "W4 PHASE")},
        {knob(28, "W5 RATIO"), knob(29, "W5 LEVEL"), knob(30, "W5 PHASE")},
        {knob(32, "W6 RATIO"), knob(33, "W6 LEVEL"), knob(34, "W6 PHASE")},
        {toggle(27, "W4 ON"), toggle(31, "W5 ON"), toggle(35, "W6 ON")}},
     {54, 54, 54, 36}},
    {"SHAPE", Side::Dark, 3, {
        {knob(39, "ROTATE"), knob(40, "STEP LENGTH"), knob(41, "EVEN")},
        {knob(42, "MORPH"), knob(46, "CURVE"), knob(47, "STEREO")},
        {toggle(44, "FILL"), toggle(45, "INVERT"), none()}},
     {68, 68, 50}, -1, nullptr, 0, brand},
    {"CLOCK + FILTER", Side::Dark, 3, {
        {choice(36, "CLOCK", "Song", "Free"), list(37, "SPEED"), knob(38, "FREE RATE")},
        {list(48, "FILTER TYPE"), knob(49, "CUTOFF"), knob(50, "RESONANCE")},
        {knob(51, "KEEP LOW"), none(), none()}},
     {66, 66, 66}},
    {"HITS", Side::Dark, 3, {
        {knob(52, "HIT TUNE"), knob(53, "HIT DECAY"), knob(54, "HIT NOISE")},
        {knob(55, "HIT DROP"), knob(57, "HIT ACCENT"), knob(59, "HIT SPREAD")},
        {list(56, "HIT WHEN"), knob(58, "HIT MELODY"), none()}},
     {66, 66, 66}},
    {"BENT", Side::Board, 3, {
        {knob(60, "Slip"), knob(61, "Bleed"), knob(62, "Fold")},
        {knob(63, "Rust"), knob(64, "Leak"), knob(65, "Starve")},
        {choice(66, "Gears", "Stock", "Twin", "Reverse"), toggle(67, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 8, 169, 43, {{-1, 4}, {43, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

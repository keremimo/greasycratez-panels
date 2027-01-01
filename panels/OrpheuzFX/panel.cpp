// SPDX-License-Identifier: MIT
// OrpheuzFX on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0xf0ece0, 0xd2cdbe, 0x101012, 0x3e3d3c, 0x1a1816, 0xffffff},
    {0xdcd7ca, 0xb8b2a4, 0x101012, 0x393836, 0x1a1816, 0xffffff},
    {0x6c6654, 0x23211b, 0x13120f, 0xe2e0dd, 0xc7c5be, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xff4030};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 2 / 3, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"INPUT", Side::Face, 3, {
        {knob(62, "INPUT"), knob(66, "FOLLOW"), knob(72, "MIX")},
        {knob(67, "VOICES"), knob(68, "INPUT BEND"), knob(70, "DUCK")},
        {knob(71, "MACHINE"), knob(0, "VOLUME"), choice(69, "LISTEN", "Level", "Pitch")}},
     {54, 54, 54}, -1, banner, 38},
    {"HEARS", Side::Dark, 3, {
        {knob(63, "LOW CUT"), knob(64, "HIGH CUT"), knob(65, "TO SPACE")},
        {knob(73, "SENSE"), knob(74, "RISE"), knob(75, "FALL")},
        {knob(76, "FOCUS"), none(), none()}},
     {66, 66, 66}, -1, nullptr, 0, brand},
    {"TUNE", Side::Dark, 3, {
        {knob(1, "TUNE 1"), knob(2, "TUNE 2"), knob(3, "TUNE 3")},
        {knob(4, "TUNE 4"), knob(5, "TUNE 5"), knob(6, "TUNE 6")},
        {knob(7, "TUNE 7"), knob(8, "TUNE 8"), none()}},
     {66, 66, 66}},
    {"SHARP + MOD", Side::Dark, 3, {
        {knob(9, "SHARP 12"), knob(10, "SHARP 34"), knob(11, "SHARP 56")},
        {knob(12, "SHARP 78"), knob(13, "MOD 12"), knob(14, "MOD 34")},
        {knob(15, "MOD 56"), knob(16, "MOD 78"), none()}},
     {66, 66, 66}},
    {"GROUPS", Side::Dark, 4, {
        {list(17, "SOURCE 12"), list(18, "SOURCE 34"), none()},
        {list(19, "SOURCE 56"), list(20, "SOURCE 78"), none()},
        {toggle(21, "FAST 12"), toggle(22, "FAST 34"), toggle(29, "TOTAL FB")},
        {toggle(23, "FAST 56"), toggle(24, "FAST 78"), toggle(30, "VIBRATO")}},
     {55, 55, 45, 45}},
    {"HOLD", Side::Dark, 3, {
        {knob(25, "HOLD 1234"), knob(26, "PITCH 1234"), none()},
        {knob(27, "HOLD 5678"), knob(28, "PITCH 5678"), none()},
        {list(31, "STRUCTURE"), toggle(32, "LATCH"), none()}},
     {68, 68, 60}},
    {"SPACE", Side::Dark, 3, {
        {knob(37, "TIME 1"), knob(38, "TIME 2"), knob(39, "FEEDBACK")},
        {knob(40, "DELAY MIX"), knob(41, "DELAY MOD 1"), knob(42, "DELAY MOD 2")},
        {knob(45, "DRIVE"), knob(46, "DIST MIX"), none()}},
     {66, 66, 66}},
    {"SPACE LFO", Side::Dark, 3, {
        {knob(33, "FREQ A"), knob(34, "FREQ B"), none()},
        {choice(35, "AND / OR", "Or", "And"), choice(44, "LFO WAVE", "Triangle", "Square"), choice(43, "SELF / LFO", "LFO", "Self")},
        {toggle(36, "LINK"), none(), none()}},
     {68, 54, 50}},
    {"TUNING", Side::Dark, 3, {
        {knob(51, "SPREAD"), knob(52, "GLIDE"), knob(53, "FINE TUNE")},
        {list(47, "TUNING SET"), list(48, "ROOT"), list(49, "SNAP")},
        {list(50, "SCALE"), none(), none()}},
     {68, 60, 60}},
    {"EXTRA", Side::Dark, 3, {
        {knob(54, "DRIFT"), knob(55, "BLEED"), knob(56, "SLOW HAND")},
        {knob(57, "WARMTH"), knob(58, "WIDTH"), knob(59, "BREATH")},
        {knob(60, "BREATH SPEED"), list(61, "HOLD WAKES"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 10, 108, -1, {{-1, 62}, {-1, -1}}, nullptr, {"", ""}, 4};
KIT_PANEL(panel)

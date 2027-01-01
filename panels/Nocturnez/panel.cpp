// SPDX-License-Identifier: MIT
// Nocturnez on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x2c58ac, 0x16346c, 0xffffff, 0xced6e6, 0xf4f8ff, 0x101012},
    {0x203464, 0x0f1a38, 0xffffff, 0xcccfd8, 0x70f088, 0x101012},
    {0x344c7c, 0x111828, 0x090e16, 0xd6dbe5, 0xb2bbcd, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0x50ff60};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 5 / 6, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"NIGHT", Side::Face, 2, {
        {knob(5, "LENGTH"), knob(7, "SIZE/PITCH"), knob(9, "REVERB")},
        {knob(16, "SHIMMER"), knob(13, "HIGH CUT"), foot(19, "ON", true)}},
     {68, 68}, -1, banner, 56},
    {"MOD", Side::Dark, 3, {
        {knob(1, "SPEED"), knob(3, "DEPTH"), knob(26, "GLIDE")},
        {list(2, "TARGET"), list(4, "SHAPE"), list(6, "TEXTURE")},
        {list(8, "QUANTIZE"), list(27, "SCALE"), none()}},
     {68, 60, 60}, -1, nullptr, 0, brand},
    {"TONE", Side::Dark, 3, {
        {knob(11, "LOW CUT"), knob(23, "RESONANCE"), knob(22, "PRE-DELAY")},
        {knob(10, "DRY"), knob(63, "DUCK"), knob(62, "WIDTH")},
        {knob(0, "LEVEL"), choice(12, "FILTER", "Regen", "Low Pass"), none()}},
     {66, 66, 66}},
    {"VOICE", Side::Dark, 3, {
        {knob(24, "GLIM GAIN"), knob(25, "DRIVE GAIN"), none()},
        {list(14, "INTERVAL"), choice(15, "SHIM TYPE", "Input", "Regen"), choice(17, "GLIMMER", "Off", "High", "Low")},
        {choice(18, "DRIVE", "Off", "Pre", "Post"), none(), none()}},
     {68, 60, 54}},
    {"KEEP", Side::Dark, 2, {
        {foot(21, "INFINITE", true), foot(20, "FAVORITE", true), foot(65, "SAVE FAV", false)},
        {toggle(28, "INF INPUT"), toggle(64, "TRAILS"), none()}},
     {58, 50}},
    {"RUN", Side::Dark, 2, {
        {knob(31, "STEP TIME"), list(30, "RATE"), toggle(29, "RUN")},
        {foot(32, "TAP", false), foot(33, "STEP", false), none()}},
     {68, 58}},
    {"STEPS", Side::Dark, 3, {
        {knob(34, "STEP 1"), knob(35, "STEP 2"), knob(36, "STEP 3")},
        {knob(37, "STEP 4"), knob(38, "STEP 5"), knob(39, "STEP 6")},
        {knob(40, "STEP 7"), knob(41, "STEP 8"), none()}},
     {66, 66, 66}},
    {"STEPS ON", Side::Dark, 3, {
        {toggle(42, "ON 1"), toggle(43, "ON 2"), toggle(44, "ON 3")},
        {toggle(45, "ON 4"), toggle(46, "ON 5"), toggle(47, "ON 6")},
        {toggle(48, "ON 7"), toggle(49, "ON 8"), none()}},
     {50, 50, 50}},
    {"MORPH", Side::Dark, 2, {
        {knob(51, "MORPH"), knob(52, "MORPH TIME"), toggle(50, "MORPH KEY")},
        {knob(59, "M SPEED"), knob(60, "M DEPTH"), knob(61, "M DRY")}},
     {68, 68}},
    {"MORPH TO", Side::Dark, 2, {
        {knob(53, "M LENGTH"), knob(54, "M SIZE"), knob(55, "M SHIMMER")},
        {knob(56, "M REVERB"), knob(57, "M HIGH CUT"), knob(58, "M LOW CUT")}},
     {68, 68}},
    {"BENT", Side::Board, 3, {
        {knob(66, "Wow"), knob(67, "Slip"), knob(68, "Crush")},
        {knob(69, "Leak"), knob(70, "Ice"), knob(71, "Owl")},
        {choice(72, "Clock", "STOCK", "THIRD", "SIXTH"), toggle(73, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 11, 77, 19, {{-1, 5}, {19, -1}}, nullptr, {"", ""}, 4};
KIT_PANEL(panel)

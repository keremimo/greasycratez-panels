// SPDX-License-Identifier: MIT
// Kilnz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x3c4048, 0x22252b, 0xffffff, 0xd1d2d4, 0xff7030, 0x101012},
    {0x30343c, 0x1a1c21, 0xffffff, 0xcfd0d1, 0xff7030, 0x101012},
    {0x6c4434, 0x231611, 0x130c09, 0xe2dad6, 0xc7b8b2, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x7888a0, 0x46546c, 0x1c2432, 0xffffff, 0x000000},
    0xff7030};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 5 / 6, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"HEAT", Side::Face, 2, {
        {knob(1, "DRIVE"), knob(3, "LEVEL"), knob(4, "MIX")},
        {knob(5, "FREQUENCY"), knob(6, "RESONANCE"), foot(11, "ACTIVE", true)}},
     {68, 68}, -1, banner, 62},
    {"FILTER + EQ", Side::Dark, 3, {
        {knob(9, "EQ LOW"), knob(10, "EQ HIGH"), knob(15, "DIRT")},
        {knob(12, "ENV > FREQ"), knob(13, "LFO1 > FREQ"), knob(14, "FREQ PAN")},
        {list(2, "CIRCUIT"), list(7, "FILTER TYPE"), toggle(8, "FILTER ON")}},
     {68, 68, 60}},
    {"FLOW + GATE", Side::Dark, 3, {
        {list(20, "FLOW"), toggle(21, "FX BLOCKS"), choice(22, "QUALITY", "2x", "4x")},
        {knob(16, "GATE THRESH"), knob(17, "GATE HOLD"), knob(18, "GATE RELEASE")},
        {knob(19, "GATE RANGE"), knob(0, "VOLUME"), none()}},
     {60, 68, 68}, -1, nullptr, 0, brand},
    {"BITS", Side::Dark, 2, {
        {knob(24, "BITS SRR"), list(25, "BITS DEPTH"), knob(26, "BITS FILTER")},
        {knob(27, "BITS MIX"), toggle(23, "BITS ON"), none()}},
     {68, 68}},
    {"WARBLE", Side::Dark, 3, {
        {knob(29, "WARBLE DEPTH"), knob(30, "WARBLE SPEED"), knob(31, "WARBLE BASE")},
        {knob(32, "WARBLE WIDTH"), knob(33, "NOISE LEVEL"), knob(34, "NOISE HPF")},
        {knob(35, "WARBLE STEREO"), knob(36, "WARBLE MIX"), toggle(28, "WARBLE ON")}},
     {66, 66, 66}},
    {"COMP", Side::Dark, 3, {
        {knob(38, "COMP THRESH"), knob(39, "COMP ATTACK"), knob(40, "COMP RELEASE")},
        {knob(41, "COMP MAKEUP"), list(42, "COMP RATIO"), knob(43, "COMP SC FILTER")},
        {knob(44, "COMP MIX"), toggle(37, "COMP ON"), none()}},
     {66, 66, 66}},
    {"BASS + CHORUS", Side::Dark, 3, {
        {knob(46, "BASS XOVER"), knob(47, "BASS LOWS"), knob(48, "BASS HIGHS")},
        {knob(50, "CHORUS DEPTH"), knob(51, "CHORUS SPEED"), knob(52, "CHORUS WIDTH")},
        {knob(53, "CHORUS MIX"), choice(45, "BASS FOCUS", "Off", "Stereo", "Mono"), toggle(49, "CHORUS ON")}},
     {66, 66, 66}},
    {"DELAY", Side::Dark, 3, {
        {list(55, "DELAY TIME"), knob(57, "DELAY WIDTH"), knob(58, "DELAY FEED")},
        {knob(59, "DELAY HPF"), knob(60, "DELAY LPF"), knob(61, "DELAY MIX")},
        {toggle(54, "DELAY ON"), toggle(56, "PING PONG"), none()}},
     {68, 68, 50}},
    {"REVERB", Side::Dark, 3, {
        {knob(63, "REV PREDELAY"), knob(64, "REV DECAY"), knob(65, "REV DAMP FREQ")},
        {knob(66, "REV DAMP GAIN"), knob(67, "REV HPF"), knob(68, "REV LPF")},
        {knob(69, "REV MIX"), toggle(62, "REVERB ON"), none()}},
     {66, 66, 66}},
    {"ENV", Side::Dark, 2, {
        {knob(71, "ENV ATTACK"), knob(72, "ENV RELEASE"), knob(73, "ENV TRIG LVL")},
        {knob(74, "ENV BASE"), knob(75, "ENV WIDTH"), choice(70, "ENV MODE", "AR", "AD", "Follow")}},
     {68, 68}},
    {"LFO 1", Side::Dark, 2, {
        {knob(80, "LFO1 SPEED"), list(81, "LFO1 MULT"), list(82, "LFO1 WAVE")},
        {knob(83, "LFO1 START"), knob(84, "LFO1 FADE"), list(85, "LFO1 MODE")}},
     {68, 68}},
    {"LFO 2", Side::Dark, 2, {
        {knob(90, "LFO2 SPEED"), list(91, "LFO2 MULT"), list(92, "LFO2 WAVE")},
        {knob(93, "LFO2 START"), knob(94, "LFO2 FADE"), list(95, "LFO2 MODE")}},
     {68, 68}},
    {"MOD TO", Side::Dark, 4, {
        {list(76, "ENV DEST 1"), list(86, "LFO1 DEST 1"), list(96, "LFO2 DEST 1")},
        {knob(77, "ENV DEPTH 1"), knob(87, "LFO1 DEPTH 1"), knob(97, "LFO2 DEPTH 1")},
        {list(78, "ENV DEST 2"), list(88, "LFO1 DEST 2"), list(98, "LFO2 DEST 2")},
        {knob(79, "ENV DEPTH 2"), knob(89, "LFO1 DEPTH 2"), knob(99, "LFO2 DEPTH 2")}},
     {46, 54, 46, 54}},
    {"BENT", Side::Board, 3, {
        {knob(100, "Starve"), knob(101, "Leak"), knob(102, "Hum")},
        {knob(103, "Cold Joint"), knob(104, "Lost Clock"), knob(105, "Overheat")},
        {choice(106, "Diodes", "Stock", "Germanium", "LEDs"), toggle(107, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 14, 108, 11, {{-1, 1}, {11, -1}}, nullptr, {"", ""}, 4};
KIT_PANEL(panel)

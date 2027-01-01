// SPDX-License-Identifier: MIT
// Tailz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0xb8dccc, 0x8cb8a4, 0x101012, 0x303937, 0x143028, 0xffffff},
    {0x34504a, 0x182a26, 0xffffff, 0xcfd4d3, 0xff9068, 0x101012},
    {0x4c6c60, 0x18231f, 0x0e1311, 0xdbe2df, 0xbbc7c3, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xff4030};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 2 / 3, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

constexpr Files files {105, 79, 7, 104, 88, 86, 87};

const Page pages[] {
    {"SPACE", Side::Face, 2, {
        {knob(3, "MORPH"), knob(5, "DECAY"), knob(12, "MIX")},
        {knob(1, "SPACE A"), knob(2, "SPACE B"), foot(72, "POWER", true)}},
     {64, 64}, -1, banner, 71},
    {"FILES", Side::Files, 1, {
        {toggle(89, "LOAD A"), toggle(90, "LOAD B"), toggle(74, "CAPTURE")}},
     {62}, -1, nullptr, 138, nullptr, false, -1, 0, &files},
    {"BANKS", Side::Dark, 2, {
        {knob(166, "BANK A"), knob(167, "BANK B"), none()},
        {toggle(91, "FORGET"), none(), none()}},
     {68, 60}},
    {"TAIL", Side::Dark, 3, {
        {knob(4, "SIZE"), knob(6, "PRE-DELAY"), knob(7, "FX START")},
        {knob(8, "FEED"), knob(9, "CLOUD"), knob(10, "DUCK")},
        {knob(11, "WIDTH"), knob(0, "OUTPUT"), foot(73, "FREEZE", true)}},
     {66, 66, 66}},
    {"ROOM", Side::Dark, 3, {
        {knob(13, "ATTACK"), knob(14, "LENGTH"), knob(15, "EARLY")},
        {knob(17, "LOW DECAY"), knob(18, "HIGH DECAY"), knob(21, "BLUR")},
        {toggle(16, "REVERSE"), none(), none()}},
     {68, 68, 50}, -1, nullptr, 0, brand},
    {"EQ", Side::Dark, 2, {
        {knob(19, "LOW CUT"), knob(20, "HIGH CUT"), knob(22, "TONE")},
        {knob(23, "STEREO IN"), knob(24, "LOW MONO"), none()}},
     {68, 68}},
    {"PRINT + GRAIN", Side::Dark, 3, {
        {list(25, "PRINT"), list(26, "PRINT RATE"), knob(27, "PRINT DEPTH")},
        {knob(28, "PRINT SEED"), knob(29, "GRAIN"), knob(30, "GRAIN SIZE")},
        {knob(31, "GRAIN SCATTER"), list(32, "GRAIN PITCH"), none()}},
     {66, 66, 66}},
    {"STUTTER + SKIP", Side::Dark, 3, {
        {knob(33, "STUTTER"), list(34, "STUTTER RATE"), list(35, "STUTTER REPEATS")},
        {knob(36, "STUTTER GATE"), knob(37, "SKIP"), list(38, "SKIP EVERY")},
        {knob(39, "SKIP JUMP"), knob(40, "SKIP EDGE"), none()}},
     {66, 66, 66}},
    {"WEAR + DRIVE", Side::Dark, 3, {
        {knob(41, "WEAR"), knob(42, "WOW"), knob(43, "NOISE")},
        {knob(44, "DROPOUTS"), knob(45, "DRIVE"), knob(47, "DRIVE TONE")},
        {knob(48, "DRIVE GRIP"), list(46, "DRIVE TYPE"), none()}},
     {66, 66, 66}},
    {"FLANGER + CHORUS", Side::Dark, 3, {
        {knob(49, "FLANGER"), knob(50, "FLANGER RATE"), knob(51, "FLANGER DEPTH")},
        {knob(52, "FLANGER FEEDBACK"), knob(53, "CHORUS"), knob(54, "CHORUS RATE")},
        {knob(55, "CHORUS DEPTH"), knob(56, "CHORUS SPREAD"), none()}},
     {66, 66, 66}},
    {"TREM + CLOUD", Side::Dark, 3, {
        {knob(57, "TREMOLO"), knob(58, "TREMOLO RATE"), list(59, "TREMOLO SHAPE")},
        {knob(60, "TREMOLO PAN"), knob(62, "CLOUD DECAY"), knob(63, "CLOUD SIZE")},
        {knob(64, "CLOUD MOTION"), list(61, "CLOUD TYPE"), list(65, "CLOUD ROUTE")}},
     {66, 66, 66}},
    {"FX", Side::Dark, 2, {
        {knob(66, "FX GROW"), knob(69, "FEED TONE"), knob(71, "DUCK RELEASE")},
        {list(67, "FX ORDER"), choice(68, "SYNC", "Free", "Tempo"), list(70, "FEED PITCH")}},
     {68, 60}},
    {"BENT", Side::Board, 3, {
        {knob(92, "Shuffle"), knob(93, "Flip"), knob(94, "Bin Rot")},
        {knob(95, "Stick"), knob(96, "Howl"), knob(97, "Starve")},
        {choice(98, "Bins", "Stock", "Odd", "Even"), toggle(99, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 13, 168, 72, {{-1, 3}, {72, -1}}, nullptr, {"", ""}, 4};
KIT_PANEL(panel)

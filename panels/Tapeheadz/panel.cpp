// SPDX-License-Identifier: MIT
// Tapeheadz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x465a3c, 0x26341f, 0xffffff, 0xd3d7d1, 0xf0ece0, 0x101012},
    {0x3a3c3a, 0x1c1e1c, 0xffffff, 0xd0d1d0, 0xffc040, 0x101012},
    {0x4c5c3c, 0x181d13, 0x0e110b, 0xdbded8, 0xbbc1b5, 0xc8a046, 0xe22c28},
    {Cap::Grooved, 0xf0f0f0, 0xb4b4b8, 0x606066, 0x202024, 0x000000},
    0xff3020};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 5 / 6, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"ECHO", Side::Face, 2, {
        {knob(1, "REPEAT RATE"), knob(2, "INTENSITY"), knob(3, "ECHO VOLUME")},
        {list(4, "MODE"), knob(7, "REVERB"), foot(14, "ON", true)}},
     {55, 55}, -1, banner, 90},
    {"TONE", Side::Dark, 3, {
        {knob(5, "BASS"), knob(6, "TREBLE"), knob(8, "INPUT DRIVE")},
        {knob(9, "TAPE AGE"), knob(10, "WOW"), knob(11, "DUCKING")},
        {choice(12, "DRY", "Normal", "Echo"), choice(13, "OUTPUT", "H", "M", "L"), knob(0, "LEVEL")}},
     {66, 66, 66}},
    {"KEYS", Side::Dark, 3, {
        {toggle(15, "TWIST"), toggle(16, "TAPE STOP"), toggle(17, "ECHO CANCEL")},
        {toggle(18, "SND ON SND"), toggle(19, "SYNC"), choice(24, "KEYS", "Hold", "Latch")},
        {list(20, "DIVISION"), list(21, "SYNC HEAD"), choice(22, "RANGE", "Normal", "Long", "Loop")}},
     {50, 54, 60}},
    {"HEADS", Side::Dark, 3, {
        {knob(25, "HEAD 1"), knob(26, "HEAD 2"), knob(27, "HEAD 3")},
        {knob(28, "HEAD 1 PAN"), knob(29, "HEAD 2 PAN"), knob(30, "HEAD 3 PAN")},
        {knob(31, "SPREAD"), choice(32, "TRACKS", "Mono", "Stereo"), choice(23, "SPACING", "Real", "Even")}},
     {66, 66, 66}},
    {"DECK", Side::Dark, 2, {
        {knob(33, "FLUTTER"), knob(34, "SPLICE"), knob(35, "HISS")},
        {knob(36, "MOTOR"), knob(37, "TWIST AMOUNT"), list(38, "LOOP")}},
     {68, 68}},
    {"ERASE + SPRING", Side::Dark, 2, {
        {knob(39, "ERASE"), knob(40, "CHORUS"), none()},
        {knob(41, "SPRING TAIL"), knob(42, "SPRING FEED"), none()}},
     {68, 68}, -1, nullptr, 0, brand},
    {"BENT", Side::Board, 3, {
        {knob(43, "Thumb"), knob(44, "Crease"), knob(45, "Low Bias")},
        {knob(46, "Chatter"), knob(47, "Motor FM"), knob(48, "Boot")},
        {choice(49, "Head Wires", "STOCK", "FLIP", "BACK"), toggle(50, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 7, 53, 14, {{-1, 1}, {14, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

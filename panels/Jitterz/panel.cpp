// SPDX-License-Identifier: MIT
// Jitterz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x2c3478, 0x181e50, 0xffffff, 0xced0dd, 0xf4ecd4, 0x101012},
    {0x28306c, 0x141a40, 0xffffff, 0xcecfda, 0xff7058, 0x101012},
    {0x38407c, 0x121428, 0x0a0c16, 0xd7d9e5, 0xb3b6cd, 0xc8a046, 0xe22c28},
    {Cap::Smooth, 0xfff8e4, 0xeadfc0, 0xa89c7c, 0x3a2a20, 0x5a2420},
    0xff3020};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 2 / 3, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {list(10, "LENGTH"), list(4, "RATE / SENS"), knob(2, "FEEDBACK")},
        {knob(3, "MOD DEPTH"), choice(5, "EFFECT", "Layer", "Loop", "Mute"), foot(13, "ENGAGE", true)}},
     {65, 65}, -1, banner, 70},
    {"LOOP", Side::Dark, 3, {
        {knob(1, "DRY OUT"), list(6, "LOOP SIZE"), choice(7, "AUTO", "Gate", "Off", "Duck")},
        {choice(8, "MOD MODE", "Up", "Smooth", "Down"), choice(9, "SOURCE", "LFO", "Both", "Env"), toggle(11, "LATCH")},
        {foot(12, "HOLD", false), none(), none()}},
     {68, 54, 58}, -1, nullptr, 0, brand},
    {"SYNC", Side::Dark, 2, {
        {knob(17, "SLIDE"), knob(19, "FADE"), list(16, "RATCHET")},
        {choice(14, "SYNC", "Free", "MPC"), list(15, "QUANTIZE"), toggle(18, "REVERSE")}},
     {68, 60}},
    {"TONE", Side::Dark, 2, {
        {knob(20, "TONE"), knob(21, "CHIP"), knob(22, "WIDTH")},
        {knob(23, "MIX"), knob(0, "LEVEL"), none()}},
     {68, 68}},
    {"BENT", Side::Board, 3, {
        {knob(24, "Skip"), knob(25, "Stick"), knob(26, "Rot")},
        {knob(27, "Starve"), knob(28, "Sag"), knob(29, "Cross")},
        {knob(30, "Whine"), toggle(31, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 5, 32, 13, {{-1, 10}, {13, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

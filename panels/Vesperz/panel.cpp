// SPDX-License-Identifier: MIT
// Vesperz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x2c2a28, 0x121110, 0xffffff, 0xcececd, 0xd8a658, 0x101012},
    {0x2a2a30, 0x141418, 0xffffff, 0xcececf, 0xd8a658, 0x101012},
    {0x4c4654, 0x18161b, 0x0e0d0f, 0xdbdadd, 0xbbb9be, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xffb02c};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 5 / 6, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"VESPER", Side::Face, 3, {
        {knob(3, "SIZE"), knob(6, "FEEDBACK"), knob(11, "DRY/WET")},
        {knob(4, "SHAPE"), knob(5, "SPIN"), knob(10, "EARLY / LATE")},
        {foot(15, "FREEZE", true), none(), foot(14, "ENGAGE", true)}},
     {54, 54, 44}, -1, banner, 46},
    {"TONE", Side::Dark, 3, {
        {knob(2, "PRE-DELAY"), knob(8, "LOW-DAMP"), knob(9, "HI-DAMP")},
        {knob(12, "BASS"), knob(13, "TREBLE"), knob(7, "STEREO")},
        {knob(1, "GAIN"), knob(0, "VOLUME"), none()}},
     {66, 66, 66}, -1, nullptr, 0, brand},
    {"NIGHT", Side::Dark, 4, {
        {knob(19, "GATE"), knob(20, "TUNE"), knob(21, "DUCK")},
        {knob(23, "LOW KEEP"), list(17, "MORPH"), list(22, "SYNC")},
        {choice(16, "MODE", "Tape", "Dirty"), choice(18, "MIX TYPE", "Analog", "Digital"), list(24, "DATA")},
        {toggle(25, "MAGIC"), toggle(26, "BACK"), none()}},
     {56, 56, 48, 38}},
    {"BENT", Side::Board, 3, {
        {knob(27, "Melt"), knob(28, "Flutter"), knob(29, "Snag")},
        {knob(30, "Shed"), knob(31, "Burn"), knob(32, "Ghost")},
        {choice(33, "Wire", "Norm", "Cross", "Hot"), toggle(34, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 4, 39, 14, {{-1, 3}, {14, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

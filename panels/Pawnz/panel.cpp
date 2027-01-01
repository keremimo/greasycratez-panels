// SPDX-License-Identifier: MIT
// Pawnz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0x24503c, 0x12301f, 0xffffff, 0xcdd5d1, 0xffc864, 0x101012},
    {0x4c2c18, 0x28160a, 0xffffff, 0xd4cecb, 0xffc864, 0x101012},
    {0x6c4c20, 0x23180a, 0x130e06, 0xe2dbd2, 0xc7bbaa, 0xc8a046, 0xe22c28},
    {Cap::Dotted, 0xf0d890, 0xb8903c, 0x5c4214, 0x201404, 0xd8b45c},
    0xffb03c};
void banner(Canvas& g, const Shown& s, const Area& at) {
    const int here = s.option(1, art.frames), y = at.y + (at.h - art.h) / 2, x = at.x + (at.w - art.w) / 2;
    g.fill(at.x, at.y, at.w, at.h, 0x28160a);
    if (here > 0) blit(g, art, here - 1, x - art.w - 4, y, 0.42f);
    if (here + 1 < art.frames) blit(g, art, here + 1, x + art.w + 4, y, 0.42f);
    blit(g, art, here, x, y);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 5 / 6, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

constexpr Files files {78, 52, 7, 77, 61, 59, 60};

const Page pages[] {
    {"SHELF", Side::Face, 2, {
        {list(1, "GADGET"), knob(2, "VOLUME"), knob(3, "WEAR")},
        {knob(4, "MIX"), foot(51, "NEXT", false), foot(50, "POWER", true)}},
     {55, 55}, -1, banner, 90},
    {"FILES", Side::Files, 1, {
        {toggle(62, "LOAD GADGET"), toggle(63, "LOAD COVER"), toggle(64, "LOAD ROOM")}},
     {62}, -1, nullptr, 138, nullptr, false, -1, 0, &files},
    {"BANKS", Side::Dark, 2, {
        {knob(90, "GADGET"), knob(91, "COVER"), knob(92, "ROOM")},
        {toggle(65, "CLEAR FILES"), none(), none()}},
     {68, 60}},
    {"LINE", Side::Dark, 3, {
        {list(5, "SIGNAL"), knob(6, "DAMAGE"), list(7, "NOISE")},
        {knob(8, "NOISE LEVEL"), knob(25, "NOISE TONE"), list(26, "NOISE WHEN")},
        {knob(16, "DROPOUTS"), knob(17, "TUNING"), none()}},
     {66, 66, 66}, -1, nullptr, 0, brand},
    {"TONE + WEAR", Side::Dark, 3, {
        {knob(18, "LOW CUT"), knob(19, "HIGH CUT"), knob(20, "RATE")},
        {knob(21, "BITS"), knob(22, "FLAT BATTERY"), knob(23, "RATTLE")},
        {knob(24, "TORN CONE"), none(), none()}},
     {66, 66, 66}},
    {"COVER + MIC", Side::Dark, 3, {
        {list(9, "COVER"), knob(10, "COVER AMOUNT"), knob(27, "COVER SIZE")},
        {knob(28, "COVER TONE"), list(11, "MIC"), knob(12, "MIC DISTANCE")},
        {knob(29, "MIC ANGLE"), knob(30, "MIC DRIVE"), knob(15, "KEEP LOWS")}},
     {66, 66, 66}},
    {"ROOM", Side::Dark, 3, {
        {list(13, "ROOM"), knob(14, "ROOM AMOUNT"), knob(31, "ROOM SIZE")},
        {knob(32, "ROOM LENGTH"), knob(33, "ROOM DELAY"), knob(34, "ROOM TONE")},
        {knob(35, "ROOM WIDTH"), knob(0, "OUTPUT"), none()}},
     {66, 66, 66}},
    {"SURF", Side::Dark, 3, {
        {toggle(37, "SURF"), list(38, "EVERY"), list(39, "ORDER")},
        {knob(36, "MOVE"), knob(40, "STATIC BURST"), knob(44, "SKIP CHANCE")},
        {list(41, "GADGET B"), list(42, "GADGET C"), list(43, "GADGET D")}},
     {60, 68, 60}},
    {"OUT", Side::Dark, 2, {
        {knob(45, "SQUASH"), knob(46, "LOW"), knob(47, "HIGH")},
        {knob(48, "WIDTH"), choice(49, "SPEAKERS", "One", "Two"), none()}},
     {68, 68}},
    {"BENT", Side::Board, 3, {
        {knob(66, "Motorboat"), knob(67, "Water"), knob(68, "Stuck")},
        {knob(69, "Crossed"), knob(70, "Howl"), knob(71, "Ringer")},
        {choice(72, "Ring Tone", "Bell", "Chirp", "Buzz"), toggle(73, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 10, 93, 50, {{-1, 1}, {50, -1}}, nullptr, {"", ""}, 1};
KIT_PANEL(panel)

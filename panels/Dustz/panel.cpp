// SPDX-License-Identifier: MIT
// Dustz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0xdcdee2, 0xb8bcc4, 0x101012, 0x393a3c, 0xd83034, 0xffffff},
    {0x30343c, 0x181a20, 0xffffff, 0xcfcfd1, 0x8cc8f0, 0x101012},
    {0x6c4048, 0x231417, 0x130c0d, 0xe2d9da, 0xc7b6b9, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xff3020};
void banner(Canvas& g, const Shown& s, const Area& at) {
    (void)s; hang(g, art, 0, at, theme.face.soft);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 2 / 3, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {knob(0, "OUTPUT"), knob(1, "MIX"), list(4, "SELECT")},
        {list(3, "ORDER"), choice(82, "NOISE WHEN", "Always", "Playing"), foot(2, "ON", true)}},
     {68, 60}, -1, banner, 45},
    {"PADS 1", Side::Dark, 3, {
        {toggle(5, "303 ON"), toggle(6, "404 ON"), toggle(7, "CASSETTE ON")},
        {toggle(8, "WARM ON"), toggle(9, "LO-FI ON"), toggle(10, "COMP ON")},
        {toggle(11, "ECHO ON"), toggle(12, "REVERB ON"), toggle(13, "FILTER ON")}},
     {50, 50, 50}},
    {"PADS 2", Side::Dark, 3, {
        {toggle(14, "ISOLATOR ON"), toggle(15, "CHORUS ON"), toggle(16, "PHASER ON")},
        {toggle(17, "SLICER ON"), toggle(18, "DOWNER ON"), toggle(19, "HOLD ON")},
        {toggle(20, "PITCH ON"), none(), none()}},
     {50, 50, 50}, -1, nullptr, 0, brand},
    {"VINYL", Side::Dark, 3, {
        {knob(21, "303 COMP"), knob(22, "303 NOISE"), knob(23, "303 WOW FLUT")},
        {knob(24, "303 LEVEL"), knob(25, "404 FREQUENCY"), knob(26, "404 NOISE")},
        {knob(27, "404 WOW FLUT"), none(), none()}},
     {66, 66, 66}},
    {"CASSETTE", Side::Dark, 2, {
        {knob(28, "CASS TONE"), knob(29, "CASS HISS"), knob(30, "CASS AGE")},
        {knob(31, "CASS DRIVE"), knob(32, "CASS WOW FLUT"), knob(33, "CASS CATCH")}},
     {68, 68}},
    {"WARM + LO-FI", Side::Dark, 3, {
        {knob(34, "WARM DRIVE"), knob(35, "WARM EQ LOW"), knob(36, "WARM EQ HIGH")},
        {knob(37, "WARM LEVEL"), knob(38, "LO-FI RATE"), knob(39, "LO-FI BIT")},
        {knob(40, "LO-FI FILTER"), knob(41, "LO-FI BALANCE"), none()}},
     {66, 66, 66}},
    {"COMP", Side::Dark, 2, {
        {knob(42, "COMP SUSTAIN"), knob(43, "COMP ATTACK"), knob(44, "COMP RATIO")},
        {knob(45, "COMP LEVEL"), none(), none()}},
     {68, 68}},
    {"ECHO + VERB", Side::Dark, 3, {
        {knob(46, "ECHO TIME"), knob(47, "ECHO INTENSITY"), knob(48, "ECHO LEVEL")},
        {list(49, "ECHO HEADS"), choice(85, "ECHO SYNC", "Free", "Notes"), none()},
        {knob(50, "REVERB TIME"), knob(51, "REVERB TONE"), knob(52, "REVERB BALANCE")}},
     {68, 60, 68}},
    {"FILTER + ISO", Side::Dark, 3, {
        {knob(53, "CUTOFF"), knob(54, "RESONANCE"), knob(55, "DRIVE")},
        {list(56, "FILTER TYPE"), none(), none()},
        {knob(57, "ISO LOW"), knob(58, "ISO MID"), knob(59, "ISO HIGH")}},
     {68, 60, 68}},
    {"CHORUS + PHASE", Side::Dark, 2, {
        {choice(60, "CHORUS MODE", "I", "II", "I + II"), knob(61, "CHORUS NOISE"), knob(62, "CHORUS BALANCE")},
        {knob(63, "PHASER DEPTH"), knob(64, "PHASER RATE"), knob(65, "PHASER RESO")}},
     {68, 68}},
    {"SLICE + DOWN", Side::Dark, 3, {
        {list(66, "SLICER PATTERN"), list(67, "SLICER RATE"), knob(68, "SLICER DEPTH")},
        {knob(69, "SLICER FLANGE"), knob(70, "DOWNER DEPTH"), list(71, "DOWNER RATE")},
        {knob(72, "DOWNER FILTER"), knob(73, "DOWNER RESO"), none()}},
     {66, 66, 66}},
    {"LOOP + PITCH", Side::Dark, 3, {
        {knob(74, "LOOP LENGTH"), knob(75, "LOOP SPEED"), choice(76, "LOOP SIZE", "Short", "Beats")},
        {knob(77, "PITCH"), knob(78, "PITCH FEEDBACK"), knob(79, "PITCH BALANCE")},
        {knob(80, "PITCH VOICE 2"), none(), none()}},
     {66, 66, 66}},
    {"SETUP", Side::Dark, 1, {
        {choice(81, "RECORD SPEED", "33", "45", "78"), choice(83, "SYNC", "MPC", "Internal"), knob(84, "TEMPO")}},
     {68}},
    {"BENT", Side::Board, 3, {
        {knob(89, "Skip"), knob(90, "Warp"), knob(91, "Motor")},
        {knob(92, "Spill"), knob(93, "Burn"), knob(94, "Clock")},
        {choice(95, "Bank", "Stock", "Ghost", "Flip"), toggle(96, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 14, 97, 2, {{-1, 0}, {2, -1}}, nullptr, {"", ""}, 4};
KIT_PANEL(panel)

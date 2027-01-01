// SPDX-License-Identifier: MIT
// Rewindz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0xa4a8ae, 0x7c8086, 0x101012, 0x161719, 0x1c2024, 0xffffff},
    {0x303438, 0x16181b, 0xffffff, 0xcfcfd0, 0x4ce0b0, 0x101012},
    {0x4c5464, 0x181b20, 0x0e0f12, 0xdbdde0, 0xbbbec4, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0x4ce0b0};
void banner(Canvas& g, const Shown& s, const Area& at) {
    const Area in = glass(g, at, theme.face.soft);
    blit(g, art, int(s.value[112] * float(art.frames - 1) + 0.5f), in.x + 3, at.y + (at.h - art.h) / 2);
    const int cx = in.x + art.w + (in.w - art.w) / 2 + 1, mid = in.y + in.h / 2;
    g.fit(cx, mid - 24, s.text[108], theme.dark.pick, value, in.w - art.w - 8);
    g.fit(cx, mid + 2, s.text[109], white, value, in.w - art.w - 8);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 2 / 3, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"DECK", Side::Face, 2, {
        {list(1, "MACHINE"), knob(2, "WEAR"), knob(3, "DRIVE")},
        {knob(4, "MIX"), knob(8, "VARISPEED"), foot(93, "POWER", true)}},
     {55, 55}, -1, banner, 90},
    {"KEYS", Side::Dark, 2, {
        {choice(94, "STOP", "Up", "Down"), choice(95, "PAUSE", "Up", "Down"), choice(96, "REWIND", "Up", "Down")},
        {choice(97, "FAST FORWARD", "Up", "Down"), choice(98, "SLOW", "Up", "Down"), choice(99, "REVERSE", "Up", "Down")}},
     {54, 54}},
    {"FAULTS", Side::Dark, 3, {
        {knob(5, "WOW"), knob(6, "FLUTTER"), knob(7, "MELT")},
        {knob(9, "DROPOUTS"), knob(10, "CHEW"), knob(11, "TRACKING")},
        {knob(12, "HISS"), none(), none()}},
     {66, 66, 66}, -1, nullptr, 0, brand},
    {"TAPE", Side::Dark, 3, {
        {knob(13, "BIAS"), list(14, "TAPE STOCK"), knob(15, "AUTO LEVEL")},
        {knob(16, "TONE"), knob(17, "HEAD BUMP"), knob(18, "AZIMUTH")},
        {knob(19, "NOISE REDUC"), list(20, "COPIES"), none()}},
     {66, 66, 66}},
    {"NOISE", Side::Dark, 3, {
        {knob(24, "HUM"), knob(25, "CRACKLE"), knob(26, "MECHANICS")},
        {list(35, "NOISE WHEN"), knob(36, "NOISE TONE"), choice(37, "MAINS", "60 Hz", "50 Hz")},
        {knob(38, "HEAD BUZZ"), none(), none()}},
     {66, 66, 66}},
    {"OUT", Side::Dark, 2, {
        {knob(21, "CONVERTER"), list(22, "SPEAKER"), list(23, "STEREO")},
        {knob(91, "LOW CUT"), knob(92, "WIDTH"), knob(0, "OUTPUT")}},
     {68, 68}},
    {"MOTOR", Side::Dark, 3, {
        {knob(27, "WOW RATE"), knob(28, "FLUTTER RATE"), knob(29, "SIDE DRIFT")},
        {knob(30, "SCRAPE"), knob(31, "SAG"), knob(32, "SAG TIME")},
        {knob(33, "MAGNET"), list(34, "MAGNET RATE"), none()}},
     {66, 66, 66}},
    {"PICTURE", Side::Dark, 3, {
        {knob(39, "SNOW"), knob(40, "TEAR"), knob(41, "DROP LENGTH")},
        {knob(42, "DROP DEPTH"), knob(43, "GHOST"), knob(44, "SIDE B")},
        {knob(45, "LAYERS"), list(46, "LAYER LENGTH"), none()}},
     {66, 66, 66}},
    {"MOVES", Side::Dark, 4, {
        {knob(47, "STOP TIME"), knob(48, "START TIME"), knob(49, "WIND SPEED")},
        {list(50, "RETURN"), list(51, "PAUSE SIZE"), list(52, "SLOW SPEED")},
        {list(53, "CYCLE"), list(54, "START ON"), knob(55, "CHANCE")},
        {list(56, "EVERY"), list(57, "FOR"), list(58, "WHICH")}},
     {54, 46, 54, 46}},
    {"PROGRAM", Side::Dark, 2, {
        {toggle(59, "TIMER"), list(60, "STEP"), knob(61, "STEPS")},
        {knob(62, "GATE"), none(), none()}},
     {68, 68}},
    {"STEPS 1-8", Side::Dark, 3, {
        {list(63, "STEP 1"), list(64, "STEP 2"), list(65, "STEP 3")},
        {list(66, "STEP 4"), list(67, "STEP 5"), list(68, "STEP 6")},
        {list(69, "STEP 7"), list(70, "STEP 8"), none()}},
     {60, 60, 60}},
    {"STEPS 9-16", Side::Dark, 3, {
        {list(71, "STEP 9"), list(72, "STEP 10"), list(73, "STEP 11")},
        {list(74, "STEP 12"), list(75, "STEP 13"), list(76, "STEP 14")},
        {list(77, "STEP 15"), list(78, "STEP 16"), none()}},
     {60, 60, 60}},
    {"DOUBLE + ECHO", Side::Dark, 3, {
        {knob(79, "DOUBLE"), knob(80, "LAG"), knob(81, "SWEEP")},
        {knob(82, "SWEEP RATE"), knob(83, "ECHO"), list(84, "ECHO TIME")},
        {knob(85, "ECHO REPEATS"), list(86, "ECHO HEADS"), none()}},
     {66, 66, 66}},
    {"ROOM", Side::Dark, 2, {
        {knob(87, "ROOM"), knob(88, "ROOM SIZE"), knob(89, "ROOM TONE")},
        {knob(90, "ROOM WOBBLE"), none(), none()}},
     {68, 68}},
    {"BENT", Side::Board, 3, {
        {knob(100, "Servo"), knob(101, "Dead Head"), knob(102, "Shuffle")},
        {knob(103, "Comb"), knob(104, "Overmod"), knob(105, "Sync Leak")},
        {choice(106, "Field", "Stock", "Long", "Short"), toggle(107, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 15, 115, 93, {{-1, 1}, {93, -1}}, nullptr, {"", ""}, 4};
KIT_PANEL(panel)

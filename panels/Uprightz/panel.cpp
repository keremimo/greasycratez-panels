// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Uprightz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(64, 62, 61), rgb(39, 37, 36), rgb(255, 255, 255), rgb(194, 194, 193), rgb(210, 131, 59), rgb(16, 16, 18)},
    {rgb(64, 62, 61), rgb(39, 37, 36), rgb(255, 255, 255), rgb(194, 194, 193), rgb(210, 131, 59), rgb(16, 16, 18)},
    {rgb(62, 28, 32), rgb(32, 14, 16), rgb(18, 8, 9), rgb(213, 205, 206), rgb(189, 178, 179), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(210, 131, 59)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(136, "ROOM"), knob(132, "BRIDGE PICKUP"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PLAY", Side::Dark, 3, {
        {toggle(5, "PAD 1"), list(71, "1"), list(72, "1 TYPE")},
        {toggle(6, "PAD 2"), list(73, "2"), list(74, "2 TYPE")},
        {toggle(7, "PAD 3"), list(75, "3"), list(76, "3 TYPE")}},
     {66, 66, 66}},
    {"PLAY 2", Side::Dark, 3, {
        {toggle(8, "PAD 4"), list(77, "4"), list(78, "4 TYPE")},
        {toggle(9, "PAD 5"), list(79, "5"), list(80, "5 TYPE")},
        {toggle(10, "PAD 6"), list(81, "6"), list(82, "6 TYPE")}},
     {66, 66, 66}},
    {"PLAY 3", Side::Dark, 3, {
        {toggle(11, "CHORD PAD 7"), list(83, "CHORD 7"), list(84, "CHORD 7 TYPE")},
        {toggle(12, "CHORD PAD 8"), list(85, "CHORD 8"), list(86, "CHORD 8 TYPE")},
        {choice(98, "NECK", "Frets", "Fretless"), list(149, "KEYBOARD"), list(150, "KEY CHORD")}},
     {66, 66, 66}},
    {"KNOBS", Side::Dark, 3, {
        {list(1, "PLAY"), list(2, "GROOVE"), list(3, "RIGHT HAND")},
        {list(4, "SONG"), list(128, "BODY"), list(140, "ERA")},
        {knob(107, "GROWL"), list(87, "WALK STYLE"), knob(88, "TAKE")}},
     {66, 66, 66}},
    {"KNOBS 2", Side::Dark, 2, {
        {knob(15, "SWING"), knob(19, "LAY BACK"), knob(101, "PLUCK PLACE")},
        {knob(102, "FINGERTIP"), none(), none()}},
     {80, 80}},
    {"WALK", Side::Dark, 3, {
        {list(89, "VARY"), knob(90, "SKIPS"), knob(91, "CHROMATIC")},
        {knob(92, "LEAPS"), knob(93, "WALK PLACE"), list(94, "WALK RANGE")},
        {knob(95, "RAKES"), knob(96, "DYNAMICS"), none()}},
     {66, 66, 66}},
    {"GROOVE", Side::Dark, 3, {
        {list(23, "1"), list(24, "2"), list(25, "3")},
        {list(26, "4"), list(27, "5"), list(28, "6")},
        {list(29, "7"), list(30, "8"), list(31, "9")}},
     {66, 66, 66}},
    {"GROOVE 2", Side::Dark, 3, {
        {list(32, "NOTE 10"), list(33, "NOTE 11"), list(34, "NOTE 12")},
        {list(35, "NOTE 13"), list(36, "NOTE 14"), list(37, "NOTE 15")},
        {list(38, "NOTE 16"), list(13, "GROOVE RATE"), list(14, "GROOVE STEPS")}},
     {66, 66, 66}},
    {"TOUCH", Side::Dark, 3, {
        {list(39, "1"), list(40, "2"), list(41, "3")},
        {list(42, "4"), list(43, "5"), list(44, "6")},
        {list(45, "7"), list(46, "8"), list(47, "9")}},
     {66, 66, 66}},
    {"TOUCH 2", Side::Dark, 2, {
        {list(48, "10"), list(49, "11"), list(50, "12")},
        {list(51, "13"), list(52, "14"), list(53, "15")}},
     {80, 80}},
    {"TOUCH 3", Side::Dark, 2, {
        {list(54, "TOUCH 16"), knob(16, "ACCENTS"), knob(17, "GHOST LEVEL")},
        {knob(18, "HUMAN"), none(), none()}},
     {80, 80}},
    {"SONG", Side::Dark, 3, {
        {list(55, "STEP 1"), list(56, "STEP 2"), list(57, "STEP 3")},
        {list(58, "STEP 4"), list(59, "STEP 5"), list(60, "STEP 6")},
        {list(61, "STEP 7"), list(62, "STEP 8"), list(63, "STEP 9")}},
     {66, 66, 66}},
    {"SONG 2", Side::Dark, 2, {
        {list(64, "STEP 10"), list(65, "STEP 11"), list(66, "STEP 12")},
        {list(67, "STEP 13"), list(68, "STEP 14"), list(69, "STEP 15")}},
     {80, 80}},
    {"SONG 3", Side::Dark, 2, {
        {list(70, "SONG STEP 16"), list(20, "CHANGES"), list(21, "CHORD LENGTH")},
        {list(22, "SONG STEPS"), none(), none()}},
     {80, 80}},
    {"STRINGS", Side::Dark, 2, {
        {list(97, "STRINGS"), knob(99, "SUSTAIN"), knob(100, "STRING AGE")},
        {knob(103, "FINGER NOISE"), knob(104, "VELOCITY"), knob(105, "PALM MUTE")}},
     {80, 80}},
    {"STRINGS 2", Side::Dark, 2, {
        {knob(106, "STRING HEIGHT"), knob(108, "SYMPATHY"), knob(109, "METAL")},
        {knob(110, "ENDLESS"), knob(111, "DIVE"), knob(112, "FINE TUNE")}},
     {80, 80}},
    {"HAND", Side::Dark, 3, {
        {choice(113, "KEYS", "Pads", "Scale", "Held"), list(114, "KEY"), list(115, "SCALE")},
        {toggle(116, "HOLD"), list(117, "FINGERING"), list(118, "POSITION")},
        {list(119, "TUNING"), list(120, "OCTAVE"), knob(121, "BOW WEIGHT")}},
     {66, 66, 66}},
    {"HAND 2", Side::Dark, 2, {
        {knob(122, "BOW PLACE"), knob(123, "SLIDE TIME"), knob(124, "RELEASE")},
        {list(125, "BEND RANGE"), knob(126, "VIBRATO"), knob(127, "VIBRATO RATE")}},
     {80, 80}},
    {"BODY", Side::Dark, 3, {
        {knob(129, "SIZE"), knob(130, "RING"), knob(131, "WOOD")},
        {knob(133, "MIC PLACE"), knob(134, "LOW"), knob(135, "HIGH")},
        {knob(137, "ROOM SIZE"), knob(138, "ROOM TONE"), knob(139, "WIDTH")}},
     {66, 66, 66}},
    {"ERA", Side::Dark, 3, {
        {knob(141, "ERA DEPTH"), knob(142, "NOISE"), knob(143, "WOW")},
        {knob(144, "COMPRESSOR"), knob(145, "COMP ATTACK"), knob(146, "WARMTH")},
        {knob(147, "WOOD CLACK"), knob(148, "HAMMER FORCE"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 21, 151, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

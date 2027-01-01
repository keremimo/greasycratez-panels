// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Bassz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(52, 51, 51), rgb(29, 28, 28), rgb(255, 255, 255), rgb(190, 190, 190), rgb(231, 201, 152), rgb(16, 16, 18)},
    {rgb(52, 51, 51), rgb(29, 28, 28), rgb(255, 255, 255), rgb(190, 190, 190), rgb(231, 201, 152), rgb(16, 16, 18)},
    {rgb(58, 25, 28), rgb(29, 13, 14), rgb(16, 7, 8), rgb(212, 204, 205), rgb(188, 177, 178), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(130, "TONE"), knob(144, "GAIN"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PLAY", Side::Dark, 4, {
        {toggle(5, "PAD 1"), list(71, "1"), list(72, "1 TYPE")},
        {toggle(6, "PAD 2"), list(73, "2"), list(74, "2 TYPE")},
        {toggle(7, "PAD 3"), list(75, "3"), list(76, "3 TYPE")},
        {toggle(8, "PAD 4"), list(77, "4"), list(78, "4 TYPE")}},
     {50, 50, 50, 50}},
    {"PLAY 2", Side::Dark, 3, {
        {toggle(9, "PAD 5"), list(79, "5"), list(80, "5 TYPE")},
        {toggle(10, "PAD 6"), list(81, "6"), list(82, "6 TYPE")},
        {toggle(11, "PAD 7"), list(83, "7"), list(84, "7 TYPE")}},
     {66, 66, 66}},
    {"PLAY 3", Side::Dark, 3, {
        {toggle(12, "CHORD PAD 8"), list(85, "CHORD 8"), list(86, "CHORD 8 TYPE")},
        {toggle(155, "GROOVE ON"), list(128, "PICKUP"), choice(98, "NECK", "Frets", "Fretless")},
        {list(156, "KEYBOARD"), list(157, "KEY CHORD"), none()}},
     {66, 66, 66}},
    {"KNOBS", Side::Dark, 2, {
        {list(1, "PLAY"), list(2, "GROOVE"), list(3, "RIGHT HAND")},
        {list(4, "SONG"), list(143, "AMP"), knob(129, "BALANCE")}},
     {80, 80}},
    {"KNOBS 2", Side::Dark, 2, {
        {knob(101, "PLUCK PLACE"), knob(102, "FINGERTIP"), knob(105, "PALM MUTE")},
        {knob(107, "GROWL"), list(151, "CABINET"), knob(142, "THUMP")}},
     {80, 80}},
    {"GROOVE", Side::Dark, 3, {
        {list(23, "1"), list(24, "2"), list(25, "3")},
        {list(26, "4"), list(27, "5"), list(28, "6")},
        {list(29, "7"), list(30, "8"), list(31, "9")}},
     {66, 66, 66}},
    {"GROOVE 2", Side::Dark, 2, {
        {list(32, "10"), list(33, "11"), list(34, "12")},
        {list(35, "13"), list(36, "14"), list(37, "15")}},
     {80, 80}},
    {"GROOVE 3", Side::Dark, 2, {
        {list(38, "NOTE 16"), list(13, "GROOVE RATE"), list(14, "GROOVE STEPS")},
        {knob(15, "SWING"), none(), none()}},
     {80, 80}},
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
        {knob(18, "HUMAN"), knob(19, "LAY BACK"), none()}},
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
    {"WALK", Side::Dark, 2, {
        {list(87, "WALK STYLE"), knob(88, "TAKE"), list(89, "VARY")},
        {knob(90, "SKIPS"), knob(91, "CHROMATIC"), knob(92, "LEAPS")}},
     {80, 80}},
    {"WALK 2", Side::Dark, 2, {
        {knob(93, "WALK PLACE"), list(94, "WALK RANGE"), knob(95, "RAKES")},
        {knob(96, "DYNAMICS"), none(), none()}},
     {80, 80}},
    {"STRINGS", Side::Dark, 2, {
        {list(97, "STRINGS"), knob(99, "SUSTAIN"), knob(100, "STRING AGE")},
        {knob(103, "FINGER NOISE"), knob(104, "VELOCITY"), knob(106, "STRING HEIGHT")}},
     {80, 80}},
    {"STRINGS 2", Side::Dark, 2, {
        {knob(108, "SYMPATHY"), knob(109, "METAL"), knob(110, "FEEDBACK")},
        {knob(111, "DIVE"), knob(112, "FINE TUNE"), none()}},
     {80, 80}},
    {"HAND", Side::Dark, 3, {
        {choice(113, "KEYS", "Pads", "Scale", "Held"), list(114, "KEY"), list(115, "SCALE")},
        {toggle(116, "HOLD"), list(117, "FINGERING"), list(118, "POSITION")},
        {list(119, "TUNING"), list(120, "OCTAVE"), knob(121, "SLIDE TIME")}},
     {66, 66, 66}},
    {"HAND 2", Side::Dark, 2, {
        {knob(122, "HAMMER FORCE"), knob(123, "RELEASE"), list(124, "POP STRINGS")},
        {list(125, "BEND RANGE"), knob(126, "VIBRATO"), knob(127, "VIBRATO RATE")}},
     {80, 80}},
    {"PICKUPS", Side::Dark, 2, {
        {knob(131, "BASS LEVEL"), knob(132, "NECK PLACE"), knob(133, "BRIDGE PLACE")},
        {choice(134, "PHASE", "In", "Out"), knob(135, "CABLE"), none()}},
     {80, 80}},
    {"PREAMP", Side::Dark, 2, {
        {knob(136, "PRE LOW"), knob(137, "PRE HIGH"), knob(138, "COMPRESSOR")},
        {knob(139, "COMP ATTACK"), toggle(140, "AMP POWER"), knob(141, "CLEAN BLEND")}},
     {80, 80}},
    {"AMP", Side::Dark, 3, {
        {knob(145, "MASTER"), knob(146, "SAG"), knob(147, "BASS")},
        {knob(148, "MIDDLE"), knob(149, "TREBLE"), knob(150, "PRESENCE")},
        {knob(152, "MIC PLACE"), knob(153, "AIR"), knob(154, "WILD")}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 24, 158, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

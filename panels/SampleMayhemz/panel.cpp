// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Sample Mayhemz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(56, 58, 56), rgb(32, 34, 32), rgb(255, 255, 255), rgb(192, 192, 192), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(56, 58, 56), rgb(32, 34, 32), rgb(255, 255, 255), rgb(192, 192, 192), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(59, 27, 30), rgb(30, 14, 15), rgb(16, 8, 8), rgb(212, 205, 206), rgb(188, 177, 178), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}
constexpr Files files {146, 139, 7, 153, 137, 134, 135, 136, 3};

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(31, "AGE"), knob(20, "TAIL"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"FILES", Side::Files, 1, {
        {knob(158, "BANK"), none(), list(138, "LOAD TO")}},
     {62}, -1, nullptr, 138, nullptr, false, -1, 0, &files},
    {"PAD", Side::Dark, 3, {
        {toggle(24, "HOLD"), choice(25, "MOTION", "Off", "Record", "Play"), list(4, "PAD PLAYS")},
        {toggle(30, "WRITE"), list(133, "MEMORY"), knob(2, "BLEND X")},
        {knob(3, "BLEND Y"), knob(5, "MANGLE X"), knob(6, "MANGLE Y")}},
     {66, 66, 66}},
    {"PAD 2", Side::Dark, 2, {
        {list(1, "BLEND MODE"), list(7, "EFFECT A"), list(12, "EFFECT B")},
        {knob(34, "CHAOS"), none(), none()}},
     {80, 80}},
    {"SAMPLES", Side::Dark, 2, {
        {list(45, "SOURCE 1"), list(46, "MODE 1"), list(47, "SYNC 1")},
        {list(48, "BEATS 1"), knob(49, "START 1"), knob(50, "END 1")}},
     {80, 80}},
    {"SAMPLES 2", Side::Dark, 2, {
        {knob(51, "TUNE 1"), knob(52, "LEVEL 1"), knob(53, "PAN 1")},
        {toggle(54, "REVERSE 1"), list(55, "CHOKE 1"), none()}},
     {80, 80}},
    {"SLOT 2", Side::Dark, 2, {
        {list(56, "SOURCE 2"), list(57, "MODE 2"), list(58, "SYNC 2")},
        {list(59, "BEATS 2"), knob(60, "START 2"), knob(61, "END 2")}},
     {80, 80}},
    {"SLOT 2B", Side::Dark, 2, {
        {knob(62, "TUNE 2"), knob(63, "LEVEL 2"), knob(64, "PAN 2")},
        {toggle(65, "REVERSE 2"), list(66, "CHOKE 2"), none()}},
     {80, 80}},
    {"SLOT 3", Side::Dark, 2, {
        {list(67, "SOURCE 3"), list(68, "MODE 3"), list(69, "SYNC 3")},
        {list(70, "BEATS 3"), knob(71, "START 3"), knob(72, "END 3")}},
     {80, 80}},
    {"SLOT 3B", Side::Dark, 2, {
        {knob(73, "TUNE 3"), knob(74, "LEVEL 3"), knob(75, "PAN 3")},
        {toggle(76, "REVERSE 3"), list(77, "CHOKE 3"), none()}},
     {80, 80}},
    {"SLOT 4", Side::Dark, 2, {
        {list(78, "SOURCE 4"), list(79, "MODE 4"), list(80, "SYNC 4")},
        {list(81, "BEATS 4"), knob(82, "START 4"), knob(83, "END 4")}},
     {80, 80}},
    {"SLOT 4B", Side::Dark, 2, {
        {knob(84, "TUNE 4"), knob(85, "LEVEL 4"), knob(86, "PAN 4")},
        {toggle(87, "REVERSE 4"), list(88, "CHOKE 4"), none()}},
     {80, 80}},
    {"SLOT 5", Side::Dark, 2, {
        {list(89, "SOURCE 5"), list(90, "MODE 5"), list(91, "SYNC 5")},
        {list(92, "BEATS 5"), knob(93, "START 5"), knob(94, "END 5")}},
     {80, 80}},
    {"SLOT 5B", Side::Dark, 2, {
        {knob(95, "TUNE 5"), knob(96, "LEVEL 5"), knob(97, "PAN 5")},
        {toggle(98, "REVERSE 5"), list(99, "CHOKE 5"), none()}},
     {80, 80}},
    {"SLOT 6", Side::Dark, 2, {
        {list(100, "SOURCE 6"), list(101, "MODE 6"), list(102, "SYNC 6")},
        {list(103, "BEATS 6"), knob(104, "START 6"), knob(105, "END 6")}},
     {80, 80}},
    {"SLOT 6B", Side::Dark, 2, {
        {knob(106, "TUNE 6"), knob(107, "LEVEL 6"), knob(108, "PAN 6")},
        {toggle(109, "REVERSE 6"), list(110, "CHOKE 6"), none()}},
     {80, 80}},
    {"SLOT 7", Side::Dark, 2, {
        {list(111, "SOURCE 7"), list(112, "MODE 7"), list(113, "SYNC 7")},
        {list(114, "BEATS 7"), knob(115, "START 7"), knob(116, "END 7")}},
     {80, 80}},
    {"SLOT 7B", Side::Dark, 2, {
        {knob(117, "TUNE 7"), knob(118, "LEVEL 7"), knob(119, "PAN 7")},
        {toggle(120, "REVERSE 7"), list(121, "CHOKE 7"), none()}},
     {80, 80}},
    {"SLOT 8", Side::Dark, 2, {
        {list(122, "SOURCE 8"), list(123, "MODE 8"), list(124, "SYNC 8")},
        {list(125, "BEATS 8"), knob(126, "START 8"), knob(127, "END 8")}},
     {80, 80}},
    {"SLOT 8B", Side::Dark, 2, {
        {knob(128, "TUNE 8"), knob(129, "LEVEL 8"), knob(130, "PAN 8")},
        {toggle(131, "REVERSE 8"), list(132, "CHOKE 8"), none()}},
     {80, 80}},
    {"CORNERS", Side::Dark, 3, {
        {list(35, "CORNER A"), list(36, "CORNER B"), list(37, "CORNER C")},
        {list(38, "CORNER D"), list(154, "LAYER A"), list(155, "LAYER B")},
        {list(156, "LAYER C"), list(157, "LAYER D"), toggle(39, "PADS MOVE")}},
     {66, 66, 66}},
    {"CORNERS 2", Side::Dark, 2, {
        {toggle(40, "TOUCH STARTS"), choice(41, "CUES", "Eighths", "Hits"), choice(42, "PLAY", "Pads", "Keys")},
        {list(43, "KEEP"), knob(19, "GLIDE"), knob(44, "OUT TRIM")}},
     {80, 80}},
    {"MANGLE", Side::Dark, 2, {
        {knob(8, "DEPTH A"), list(9, "AXES A"), list(10, "FLIP A")},
        {knob(13, "DEPTH B"), list(14, "AXES B"), list(15, "FLIP B")}},
     {80, 80}},
    {"MANGLE 2", Side::Dark, 2, {
        {list(11, "WHEN A"), list(16, "WHEN B"), knob(17, "RISE")},
        {knob(18, "RELEASE"), none(), none()}},
     {80, 80}},
    {"MOTION", Side::Dark, 3, {
        {list(26, "MOTION LENGTH"), list(27, "MOTION SPEED"), list(28, "DIRECTION")},
        {list(29, "MOTION STEPS"), list(21, "TAIL TIME"), knob(22, "TAIL TONE")},
        {knob(23, "TAIL WIDE"), none(), none()}},
     {66, 66, 66}},
    {"MIX", Side::Dark, 1, {
        {knob(32, "AGE WOW"), knob(33, "AGE NOISE"), none()}},
     {90}},
    {"FILES 2", Side::Dark, 1, {
        {list(159, "BANK SLOT"), none(), none()}},
     {90}}};
constexpr Spec panel {&theme, pages, 27, 160, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

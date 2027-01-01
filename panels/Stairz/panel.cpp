// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Stairz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(137, 35, 35), rgb(100, 14, 14), rgb(255, 255, 255), rgb(214, 186, 186), rgb(111, 135, 207), rgb(16, 16, 18)},
    {rgb(119, 30, 30), rgb(85, 10, 10), rgb(255, 255, 255), rgb(209, 184, 184), rgb(111, 135, 207), rgb(16, 16, 18)},
    {rgb(82, 16, 21), rgb(42, 8, 11), rgb(23, 4, 6), rgb(217, 202, 204), rgb(196, 174, 175), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {list(2, "STEPS"), list(7, "SCALE"), toggle(13, "PAUSE")},
        {list(1, "RATE"), knob(5, "LINE 1"), foot(12, "ENGAGE", true)}},
     {61, 61}, -1, picture, 78},
    {"PEDAL 2", Side::Dark, 2, {
        {knob(6, "LINE 2"), knob(11, "MIX"), list(3, "DIRECTION")},
        {list(4, "CLOCK"), knob(8, "GLIDE"), knob(9, "FEEDBACK")}},
     {80, 80}},
    {"PEDAL 3", Side::Dark, 2, {
        {knob(10, "TONE"), knob(0, "LEVEL"), toggle(16, "ROLL")},
        {toggle(15, "RESTART"), toggle(14, "STEP"), none()}},
     {80, 60}},
    {"LINES", Side::Dark, 3, {
        {knob(33, "1 STEP 1"), knob(34, "1 STEP 2"), knob(35, "1 STEP 3")},
        {knob(36, "1 STEP 4"), knob(37, "1 STEP 5"), knob(38, "1 STEP 6")},
        {knob(39, "1 STEP 7"), knob(40, "1 STEP 8"), knob(41, "1 STEP 9")}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 33, 9},
    {"LINES 2", Side::Dark, 3, {
        {knob(42, "1 STEP 10"), knob(43, "1 STEP 11"), knob(44, "1 STEP 12")},
        {knob(45, "1 STEP 13"), knob(46, "1 STEP 14"), knob(47, "1 STEP 15")},
        {knob(48, "1 STEP 16"), none(), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 42, 7},
    {"LINES 3", Side::Dark, 3, {
        {knob(49, "2 STEP 1"), knob(50, "2 STEP 2"), knob(51, "2 STEP 3")},
        {knob(52, "2 STEP 4"), knob(53, "2 STEP 5"), knob(54, "2 STEP 6")},
        {knob(55, "2 STEP 7"), knob(56, "2 STEP 8"), knob(57, "2 STEP 9")}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 49, 9},
    {"LINES 4", Side::Dark, 3, {
        {knob(58, "2 STEP 10"), knob(59, "2 STEP 11"), knob(60, "2 STEP 12")},
        {knob(61, "2 STEP 13"), knob(62, "2 STEP 14"), knob(63, "2 STEP 15")},
        {knob(64, "2 STEP 16"), none(), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 58, 7},
    {"LINES 5", Side::Dark, 3, {
        {list(65, "STEP 1"), list(66, "STEP 2"), list(67, "STEP 3")},
        {list(68, "STEP 4"), list(69, "STEP 5"), list(70, "STEP 6")},
        {list(71, "STEP 7"), list(72, "STEP 8"), list(73, "STEP 9")}},
     {66, 66, 66}},
    {"LINES 6", Side::Dark, 3, {
        {list(74, "STEP 10"), list(75, "STEP 11"), list(76, "STEP 12")},
        {list(77, "STEP 13"), list(78, "STEP 14"), list(79, "STEP 15")},
        {list(80, "STEP 16"), none(), none()}},
     {66, 66, 66}},
    {"LINES 7", Side::Dark, 3, {
        {knob(81, "STEP 1"), knob(82, "STEP 2"), knob(83, "STEP 3")},
        {knob(84, "STEP 4"), knob(85, "STEP 5"), knob(86, "STEP 6")},
        {knob(87, "STEP 7"), knob(88, "STEP 8"), knob(89, "STEP 9")}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 81, 9},
    {"LINES 8", Side::Dark, 3, {
        {knob(90, "STEP 10"), knob(91, "STEP 11"), knob(92, "STEP 12")},
        {knob(93, "STEP 13"), knob(94, "STEP 14"), knob(95, "STEP 15")},
        {knob(96, "STEP 16"), none(), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 90, 7},
    {"LINES 9", Side::Dark, 3, {
        {knob(97, "STEP 1"), knob(98, "STEP 2"), knob(99, "STEP 3")},
        {knob(100, "STEP 4"), knob(101, "STEP 5"), knob(102, "STEP 6")},
        {knob(103, "STEP 7"), knob(104, "STEP 8"), knob(105, "STEP 9")}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 97, 9},
    {"LINES 10", Side::Dark, 3, {
        {knob(106, "STEP 10"), knob(107, "STEP 11"), knob(108, "STEP 12")},
        {knob(109, "STEP 13"), knob(110, "STEP 14"), knob(111, "STEP 15")},
        {knob(112, "STEP 16"), none(), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 106, 7},
    {"LINES 11", Side::Dark, 3, {
        {knob(113, "STEP 1"), knob(114, "STEP 2"), knob(115, "STEP 3")},
        {knob(116, "STEP 4"), knob(117, "STEP 5"), knob(118, "STEP 6")},
        {knob(119, "STEP 7"), knob(120, "STEP 8"), knob(121, "STEP 9")}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 113, 9},
    {"LINES 12", Side::Dark, 3, {
        {knob(122, "STEP 10"), knob(123, "STEP 11"), knob(124, "STEP 12")},
        {knob(125, "STEP 13"), knob(126, "STEP 14"), knob(127, "STEP 15")},
        {knob(128, "STEP 16"), none(), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 122, 7},
    {"LINES 13", Side::Dark, 3, {
        {knob(129, "1 STEP 1"), knob(130, "1 STEP 2"), knob(131, "1 STEP 3")},
        {knob(132, "1 STEP 4"), knob(133, "1 STEP 5"), knob(134, "1 STEP 6")},
        {knob(135, "1 STEP 7"), knob(136, "1 STEP 8"), knob(137, "1 STEP 9")}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 129, 9},
    {"LINES 14", Side::Dark, 3, {
        {knob(138, "1 STEP 10"), knob(139, "1 STEP 11"), knob(140, "1 STEP 12")},
        {knob(141, "1 STEP 13"), knob(142, "1 STEP 14"), knob(143, "1 STEP 15")},
        {knob(144, "1 STEP 16"), none(), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 138, 7},
    {"LINES 15", Side::Dark, 3, {
        {knob(145, "2 STEP 1"), knob(146, "2 STEP 2"), knob(147, "2 STEP 3")},
        {knob(148, "2 STEP 4"), knob(149, "2 STEP 5"), knob(150, "2 STEP 6")},
        {knob(151, "2 STEP 7"), knob(152, "2 STEP 8"), knob(153, "2 STEP 9")}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 145, 9},
    {"LINES 16", Side::Dark, 3, {
        {knob(154, "2 STEP 10"), knob(155, "2 STEP 11"), knob(156, "2 STEP 12")},
        {knob(157, "2 STEP 13"), knob(158, "2 STEP 14"), knob(159, "2 STEP 15")},
        {knob(160, "2 STEP 16"), none(), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 154, 7},
    {"RANDOM", Side::Dark, 3, {
        {knob(27, "CHANCE LINE 1"), knob(28, "CHANCE LINE 2"), knob(29, "CHANCE LENGTH")},
        {knob(30, "CHANCE MIX"), knob(31, "CHANCE FBK"), knob(32, "CHANCE GLIDE")},
        {list(18, "ALT EVERY"), knob(19, "SENSE"), knob(20, "WIDTH")}},
     {66, 66, 66}},
    {"RANDOM 2", Side::Dark, 3, {
        {choice(21, "RND LINE 1", "Off", "Pass", "Roll"), choice(22, "RND LINE 2", "Off", "Pass", "Roll"), choice(23, "RND LENGTH", "Off", "Pass", "Roll")},
        {choice(24, "RND MIX", "Off", "Pass", "Roll"), choice(25, "RND FBK", "Off", "Pass", "Roll"), choice(26, "RND GLIDE", "Off", "Pass", "Roll")},
        {choice(17, "GLIDE TYPE", "Smooth", "Steps"), none(), none()}},
     {66, 66, 66}},
    {"BENT", Side::Board, 3, {
        {knob(161, "SHUFFLE"), knob(162, "STUCK"), knob(163, "DRAG")},
        {knob(164, "SOUR"), knob(165, "TORN"), knob(166, "FLIP")},
        {knob(167, "HICCUP"), toggle(168, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 22, 169, 12, {{-1, -1}, {12, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

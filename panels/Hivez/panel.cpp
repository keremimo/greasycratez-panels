// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Hivez, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(47, 51, 59), rgb(24, 28, 34), rgb(255, 255, 255), rgb(189, 190, 192), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(47, 51, 59), rgb(24, 28, 34), rgb(255, 255, 255), rgb(189, 190, 192), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(56, 25, 32), rgb(28, 13, 16), rgb(15, 7, 9), rgb(211, 204, 206), rgb(187, 177, 179), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"MAIN", Side::Face, 2, {
        {knob(1, "PITCH"), list(17, "ROOT"), knob(10, "GLIDE")},
        {knob(4, "POLARITY"), knob(35, "INTERVAL 1"), foot(8, "ENGAGE", true)}},
     {61, 61}, -1, picture, 78},
    {"MAIN 2", Side::Dark, 3, {
        {knob(43, "LEVEL 1"), knob(51, "DECAY 1"), knob(36, "INTERVAL 2")},
        {knob(37, "INTERVAL 3"), knob(38, "INTERVAL 4"), knob(39, "INTERVAL 5")},
        {knob(40, "INTERVAL 6"), knob(41, "INTERVAL 7"), knob(42, "INTERVAL 8")}},
     {66, 66, 66}},
    {"MAIN 3", Side::Dark, 3, {
        {knob(44, "LEVEL 2"), knob(45, "LEVEL 3"), knob(46, "LEVEL 4")},
        {knob(47, "LEVEL 5"), knob(48, "LEVEL 6"), knob(49, "LEVEL 7")},
        {knob(50, "LEVEL 8"), knob(52, "DECAY 2"), knob(53, "DECAY 3")}},
     {66, 66, 66}},
    {"MAIN 4", Side::Dark, 3, {
        {knob(54, "DECAY 4"), knob(55, "DECAY 5"), knob(56, "DECAY 6")},
        {knob(57, "DECAY 7"), knob(58, "DECAY 8"), knob(12, "GRIT")},
        {knob(13, "SPRAY"), knob(14, "TIME"), knob(5, "FLATTEN")}},
     {66, 66, 66}},
    {"MAIN 5", Side::Dark, 3, {
        {knob(0, "LEVEL"), knob(3, "MIX"), knob(2, "DECAY")},
        {list(11, "CHORD"), knob(6, "MORPH X"), knob(7, "MORPH Y")},
        {knob(15, "DRIFT"), knob(16, "RATE"), list(21, "PATH")}},
     {66, 66, 66}},
    {"MAIN 6", Side::Dark, 3, {
        {toggle(67, "DICE A"), toggle(68, "DICE B"), toggle(69, "DICE C")},
        {toggle(70, "DICE D"), toggle(63, "STORE A"), toggle(64, "STORE B")},
        {toggle(65, "STORE C"), toggle(66, "STORE D"), none()}},
     {46, 46, 46}},
    {"STEPS", Side::Dark, 3, {
        {knob(24, "1"), knob(25, "2"), knob(26, "3")},
        {knob(27, "4"), knob(28, "5"), knob(29, "6")},
        {knob(30, "7"), knob(31, "8"), none()}},
     {52, 52, 52}, -1, nullptr, 44, nullptr, false, 24, 8},
    {"MORPH", Side::Dark, 2, {
        {choice(19, "SYNC", "Free", "Sync"), toggle(20, "REVERSE"), toggle(59, "LOCK INTERVAL")},
        {toggle(60, "LOCK LEVEL"), toggle(61, "LOCK DECAY"), toggle(62, "LOCK COLOUR")}},
     {80, 60}},
    {"MORE", Side::Dark, 3, {
        {list(22, "STEPS"), list(23, "STEP RATE"), list(18, "OCTAVE")},
        {knob(32, "WIDTH"), knob(33, "LOW CUT"), toggle(9, "HOLD")},
        {toggle(34, "TAILS"), none(), none()}},
     {66, 66, 46}},
    {"BENT", Side::Board, 3, {
        {knob(71, "SWAP"), knob(72, "DRAG"), knob(73, "STUCK COMB")},
        {knob(74, "CROSSED"), knob(75, "GRIT JAM"), knob(76, "STARVE")},
        {knob(77, "BLEED"), toggle(78, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 10, 79, 8, {{-1, -1}, {8, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

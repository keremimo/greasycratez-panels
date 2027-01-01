// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Reveriez, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(220, 212, 191), rgb(169, 163, 145), rgb(16, 16, 18), rgb(55, 54, 51), rgb(169, 41, 45), rgb(255, 255, 255)},
    {rgb(204, 197, 179), rgb(156, 151, 135), rgb(16, 16, 18), rgb(39, 38, 37), rgb(148, 38, 41), rgb(255, 255, 255)},
    {rgb(112, 77, 75), rgb(57, 39, 38), rgb(31, 21, 21), rgb(224, 216, 215), rgb(206, 194, 194), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(194, 45, 49)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }
constexpr Steps steps0 {71, 16};
constexpr Steps steps1 {55, 16};
constexpr Steps steps2 {39, 16};
constexpr Steps steps3 {119, 16};
constexpr Steps steps4 {103, 16};
constexpr Steps steps5 {87, 16};
constexpr Steps steps6 {167, 16};
constexpr Steps steps7 {151, 16};
constexpr Steps steps8 {135, 16};
constexpr Steps steps9 {215, 16};
constexpr Steps steps10 {199, 16};
constexpr Steps steps11 {183, 16};

const Page pages[] {
    {"PEDAL", Side::Face, 2, {
        {toggle(11, "HOLD"), list(7, "BANK"), knob(1, "SHAPE")},
        {knob(2, "DRY MIX"), knob(3, "DRIVE"), foot(10, "ENGAGE", true)}},
     {61, 61}, -1, picture, 78},
    {"PEDAL 2", Side::Dark, 3, {
        {knob(4, "TONE"), list(5, "SUBDIVISION"), list(6, "PRESET")},
        {knob(8, "TEMPO"), list(12, "HOLD STYLE"), toggle(13, "REC KNOBS")},
        {toggle(31, "TAP"), none(), none()}},
     {66, 66, 46}},
    {"GRID", Side::Dark, 2, {
        {list(20, "SHOW BAR"), list(19, "BARS"), knob(14, "DOWN LEVEL")},
        {knob(15, "MID LEVEL"), knob(16, "UP LEVEL"), toggle(21, "PATTERN REC")}},
     {80, 80}},
    {"GRID 2", Side::Dark, 2, {
        {toggle(33, "TAP DOWN"), toggle(36, "CLEAR DOWN"), toggle(34, "TAP MID")},
        {toggle(37, "CLEAR MID"), toggle(35, "TAP UP"), toggle(38, "CLEAR UP")}},
     {60, 60}},
    {"GRID 3", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps0},
    {"GRID 4", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps1},
    {"GRID 5", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps2},
    {"GRID 6", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps3},
    {"GRID 7", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps4},
    {"GRID 8", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps5},
    {"GRID 9", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps6},
    {"GRID 10", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps7},
    {"GRID 11", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps8},
    {"GRID 12", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps9},
    {"GRID 13", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps10},
    {"GRID 14", Side::Steps, 1, {
        {none(), none(), none()}},
     {0}, -1, nullptr, 200, nullptr, false, -1, 0, nullptr, &steps11},
    {"SETUP", Side::Dark, 3, {
        {knob(0, "OUTPUT"), knob(17, "EXPRESSION"), list(18, "EXP TARGET")},
        {list(22, "SAVE SLOT"), knob(231, "EFFECT LEVEL"), toggle(9, "MPC SYNC")},
        {toggle(32, "SAVE"), none(), none()}},
     {66, 66, 46}},
    {"BENT", Side::Board, 3, {
        {knob(23, "SHUFFLE"), knob(24, "SPLICE"), knob(25, "DRAG")},
        {knob(26, "STUCK"), knob(27, "STARVE"), knob(28, "CRUSH")},
        {knob(29, "SWAP"), toggle(30, "BEND"), none()}},
     {66, 66, 66}}};
constexpr Spec panel {&theme, pages, 18, 232, 10, {{-1, -1}, {10, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

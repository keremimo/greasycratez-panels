// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Drumz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(54, 51, 51), rgb(30, 28, 28), rgb(255, 255, 255), rgb(191, 190, 190), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(54, 51, 51), rgb(30, 28, 28), rgb(255, 255, 255), rgb(191, 190, 190), rgb(255, 255, 255), rgb(16, 16, 18)},
    {rgb(58, 25, 28), rgb(30, 13, 14), rgb(16, 7, 8), rgb(212, 204, 205), rgb(188, 177, 178), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(4, "ROOM"), knob(2, "TUNE"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"PLAY", Side::Dark, 3, {
        {list(1, "KIT"), list(73, "KICK FROM"), list(74, "SNARE FROM")},
        {list(76, "TOMS FROM"), list(77, "HAT FROM"), list(78, "CRASHES FROM")},
        {list(79, "RIDE FROM"), list(80, "CHINA FROM"), knob(3, "DAMP")}},
     {66, 66, 66}},
    {"DRUMS", Side::Dark, 3, {
        {knob(5, "KICK LEVEL"), knob(6, "KICK TUNE"), knob(7, "KICK DAMP")},
        {knob(8, "KICK PAN"), knob(9, "SNARE LEVEL"), knob(10, "SNARE TUNE")},
        {knob(11, "SNARE DAMP"), knob(12, "SNARE PAN"), knob(13, "HAT LEVEL")}},
     {66, 66, 66}},
    {"DRUMS 2", Side::Dark, 3, {
        {knob(14, "HAT TUNE"), knob(15, "HAT DAMP"), knob(16, "HAT PAN")},
        {knob(17, "HIGH TOM LEVEL"), knob(18, "HIGH TOM TUNE"), knob(19, "HIGH TOM DAMP")},
        {knob(20, "HIGH TOM PAN"), none(), none()}},
     {66, 66, 66}},
    {"TOMS", Side::Dark, 3, {
        {knob(21, "MID TOM LEVEL"), knob(22, "MID TOM TUNE"), knob(23, "MID TOM DAMP")},
        {knob(24, "MID TOM PAN"), knob(25, "FLOOR TOM LEVEL"), knob(26, "FLOOR TOM TUNE")},
        {knob(27, "FLOOR TOM DAMP"), knob(28, "FLOOR TOM PAN"), knob(29, "CRASH LEVEL")}},
     {66, 66, 66}},
    {"TOMS 2", Side::Dark, 3, {
        {knob(30, "CRASH TUNE"), knob(31, "CRASH DAMP"), knob(32, "CRASH PAN")},
        {knob(33, "RIDE LEVEL"), knob(34, "RIDE TUNE"), knob(35, "RIDE DAMP")},
        {knob(36, "RIDE PAN"), none(), none()}},
     {66, 66, 66}},
    {"MICS", Side::Dark, 2, {
        {knob(37, "CLOSE MICS"), knob(38, "OVERHEADS"), knob(39, "ROOM LENGTH")},
        {knob(40, "KICK CLICK"), knob(41, "KICK WEIGHT"), knob(42, "SNARE CRACK")}},
     {80, 80}},
    {"MICS 2", Side::Dark, 2, {
        {knob(43, "SNARE BODY"), knob(44, "REVERB"), knob(45, "REVERB SIZE")},
        {knob(46, "REVERB DAMP"), knob(47, "PRE-DELAY"), none()}},
     {80, 80}},
    {"TONE", Side::Dark, 3, {
        {knob(48, "PUNCH"), knob(49, "SUSTAIN"), knob(50, "SQUASH")},
        {knob(51, "DRIVE"), knob(52, "BASS"), knob(53, "MID")},
        {knob(54, "TREBLE"), knob(55, "LOW CUT"), knob(56, "TAPE")}},
     {66, 66, 66}},
    {"TONE 2", Side::Dark, 2, {
        {knob(57, "WOW"), knob(58, "HISS"), knob(59, "HIGH CUT")},
        {knob(60, "WIDTH"), none(), none()}},
     {80, 80}},
    {"FEEL", Side::Dark, 2, {
        {knob(61, "TOUCH LEVEL"), knob(62, "EDGE SOFTER"), toggle(63, "CRASH + KICK")},
        {choice(64, "HEARD FROM", "Drummer", "Audience"), knob(65, "DYNAMICS"), knob(66, "PAD CURVE")}},
     {80, 80}},
    {"FEEL 2", Side::Dark, 2, {
        {knob(67, "HUMAN"), knob(68, "HARDNESS"), knob(69, "HAT PEDAL")},
        {toggle(70, "HAT CHOKE"), toggle(71, "PRESS TO MUTE"), list(72, "PAD ORDER")}},
     {80, 80}},
    {"BUILD", Side::Dark, 3, {
        {list(75, "RIM FROM"), knob(81, "KICK LATE"), knob(82, "SNARE LATE")},
        {knob(83, "HAT LATE"), knob(84, "TOMS LATE"), knob(85, "CRASH LATE")},
        {knob(86, "RIDE LATE"), knob(87, "DRUNK"), knob(88, "SWAY")}},
     {66, 66, 66}},
    {"PADS", Side::Dark, 1, {
        {list(89, "LEARN"), none(), none()}},
     {90}}};
constexpr Spec panel {&theme, pages, 14, 90, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

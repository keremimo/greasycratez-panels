// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Drawbarz, GreasyCratez's instrument. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(54, 54, 53), rgb(30, 30, 30), rgb(255, 255, 255), rgb(191, 191, 191), rgb(153, 123, 103), rgb(16, 16, 18)},
    {rgb(54, 54, 53), rgb(30, 30, 30), rgb(255, 255, 255), rgb(191, 191, 191), rgb(153, 123, 103), rgb(16, 16, 18)},
    {rgb(58, 26, 29), rgb(30, 13, 15), rgb(16, 7, 8), rgb(212, 205, 205), rgb(188, 177, 178), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Grooved, rgb(240, 240, 240), rgb(180, 180, 184), rgb(96, 96, 102), rgb(32, 32, 36), rgb(0, 0, 0)},
    rgb(255, 70, 50)};
void sounds(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, {at.x, at.y, at.w, at.h - 50});
    draw_sound(g, s, theme.face, {at.x, at.y + at.h - 50, at.w, 50});
}

const Page pages[] {
    {"SOUNDS", Side::Face, 1, {
        {knob(54, "REVERB"), knob(11, "DRIVE"), knob(0, "VOLUME")}},
     {72}, -1, sounds, 128, nullptr, true},
    {"UPPER", Side::Dark, 3, {
        {toggle(65, "HORN ON"), toggle(66, "DRUM ON"), list(1, "UPPER 16'")},
        {list(2, "UPPER 5 1/3'"), list(3, "UPPER 8'"), list(4, "UPPER 4'")},
        {list(5, "UPPER 2 2/3'"), list(6, "UPPER 2'"), list(7, "UPPER 1 3/5'")}},
     {66, 66, 66}},
    {"UPPER 2", Side::Dark, 2, {
        {list(8, "UPPER 1 1/3'"), list(9, "UPPER 1'"), choice(10, "ROTOR SPEED", "Slow", "Brake", "Fast")},
        {knob(12, "SWELL"), toggle(13, "PERCUSSION"), choice(14, "PERC VOLUME", "Normal", "Soft")}},
     {80, 80}},
    {"UPPER 3", Side::Dark, 2, {
        {choice(15, "PERC DECAY", "Slow", "Fast"), choice(16, "PERC HARMONIC", "Second", "Third"), list(37, "VIBRATO")},
        {toggle(38, "VIBRATO UPPER"), none(), none()}},
     {80, 60}},
    {"LOWER", Side::Dark, 3, {
        {knob(30, "SPLIT POINT"), list(17, "LOWER 16'"), list(18, "LOWER 5 1/3'")},
        {list(19, "LOWER 8'"), list(20, "LOWER 4'"), list(21, "LOWER 2 2/3'")},
        {list(22, "LOWER 2'"), list(23, "LOWER 1 3/5'"), list(24, "LOWER 1 1/3'")}},
     {66, 66, 66}},
    {"LOWER 2", Side::Dark, 3, {
        {list(25, "LOWER 1'"), list(26, "PEDAL 16'"), list(27, "PEDAL 8'")},
        {knob(28, "PEDAL SUSTAIN"), list(29, "MANUALS"), list(31, "UPPER OCTAVE")},
        {list(32, "LOWER OCTAVE"), none(), none()}},
     {66, 66, 66}},
    {"TONE", Side::Dark, 3, {
        {knob(33, "KEY CLICK"), knob(34, "LEAKAGE"), knob(35, "WHEEL TONE")},
        {knob(36, "PERC LEVEL"), toggle(39, "VIBRATO LOWER"), knob(40, "SCANNER DEPTH")},
        {knob(41, "BASS"), knob(42, "TREBLE"), none()}},
     {66, 66, 66}},
    {"ROTARY", Side::Dark, 2, {
        {knob(43, "SLOW RATE"), knob(44, "FAST RATE"), knob(45, "INERTIA")},
        {toggle(46, "ROTARY"), knob(47, "HORN / DRUM"), knob(48, "HORN TONE")}},
     {80, 80}},
    {"ROTARY 2", Side::Dark, 2, {
        {choice(49, "DRUM", "Spins", "Stays Slow"), knob(50, "MIC WIDTH"), knob(51, "MIC DISTANCE")},
        {knob(52, "DOPPLER"), knob(53, "CAB DRIVE"), none()}},
     {80, 80}},
    {"ROOM", Side::Dark, 2, {
        {knob(55, "REVERB SIZE"), knob(56, "REVERB DAMP"), knob(57, "FINE TUNE")},
        {knob(58, "TRANSPOSE"), list(59, "BEND RANGE"), knob(60, "WIDTH")}},
     {80, 80}},
    {"ROOM 2", Side::Dark, 2, {
        {choice(61, "MOD WHEEL", "Speed", "Swell", "Off"), list(62, "SUSTAIN PEDAL"), knob(63, "VELOCITY")},
        {knob(64, "HUM"), none(), none()}},
     {80, 80}}};
constexpr Spec panel {&theme, pages, 11, 67, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

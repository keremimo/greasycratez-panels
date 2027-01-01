// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Mathz, GreasyCratez's effect. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {rgb(174, 181, 162), rgb(140, 147, 130), rgb(16, 16, 18), rgb(36, 37, 36), rgb(109, 64, 34), rgb(255, 255, 255)},
    {rgb(53, 49, 47), rgb(30, 27, 24), rgb(255, 255, 255), rgb(191, 190, 189), rgb(163, 92, 44), rgb(255, 255, 255)},
    {rgb(58, 24, 27), rgb(30, 12, 14), rgb(16, 7, 8), rgb(212, 204, 205), rgb(188, 176, 177), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(90, 90, 94), rgb(51, 51, 54), rgb(16, 16, 18), rgb(255, 255, 255), rgb(0, 0, 0)},
    rgb(163, 92, 44)};
void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }

const Page pages[] {
    {"TEMPO", Side::Face, 2, {
        {toggle(35, "TAP"), toggle(37, "HALF TEMPO"), toggle(38, "DOUBLE TEMPO")},
        {toggle(36, "ROUND TEMPO"), toggle(39, "RESET TAPS"), toggle(3, "FOLLOW MPC")}},
     {61, 61}, -1, picture, 78},
    {"TEMPO 2", Side::Dark, 3, {
        {toggle(5, "CLICK"), knob(1, "TEMPO"), knob(2, "TEMPO FINE")},
        {list(4, "BEATS PER BAR"), list(6, "CLICK EVERY"), choice(7, "CLICK SOUND", "Tick", "Beep", "Wood")},
        {knob(0, "SOUND LEVEL"), none(), none()}},
     {66, 66, 66}},
    {"DELAY", Side::Dark, 1, {
        {list(8, "SHOW AS"), none(), none()}},
     {90}},
    {"NOTE", Side::Dark, 2, {
        {list(9, "NOTE"), list(10, "HOW MANY"), knob(11, "SWING")},
        {choice(12, "SWING GRID", "1/8", "1/16", "1/32"), knob(13, "BARS"), none()}},
     {80, 80}},
    {"LENGTH", Side::Dark, 2, {
        {toggle(41, "LENGTH FROM TEMPO"), toggle(42, "USE LOOP TEMPO"), knob(15, "LENGTH SEC")},
        {knob(16, "LENGTH MS"), knob(17, "LOOP BEATS"), list(14, "SAMPLE RATE")}},
     {80, 80}},
    {"STRETCH", Side::Dark, 2, {
        {toggle(40, "SWAP TEMPOS"), knob(18, "NEW TEMPO"), knob(19, "NEW FINE")},
        {knob(20, "SEMITONES"), knob(21, "CENTS"), none()}},
     {80, 80}},
    {"NOTES", Side::Dark, 3, {
        {toggle(43, "C"), toggle(44, "C#"), toggle(45, "D")},
        {toggle(46, "D#"), toggle(47, "E"), toggle(48, "F")},
        {toggle(49, "F#"), toggle(50, "G"), toggle(51, "G#")}},
     {46, 46, 46}},
    {"NOTES 2", Side::Dark, 2, {
        {toggle(52, "PLAY A"), toggle(53, "PLAY A#"), toggle(54, "PLAY B")},
        {knob(22, "TUNING HZ"), knob(23, "TUNING FINE"), list(24, "TUNING NOTE")}},
     {60, 80}},
    {"NOTES 3", Side::Dark, 2, {
        {list(25, "TEMPERAMENT"), list(27, "OCTAVE"), list(26, "SCALE ROOT")},
        {choice(28, "MIDDLE C", "C3", "C4"), none(), none()}},
     {80, 80}},
    {"HERTZ", Side::Dark, 2, {
        {toggle(55, "SET A"), toggle(56, "SET C"), toggle(31, "LISTEN")},
        {knob(29, "FREQUENCY"), knob(30, "FREQ FINE"), none()}},
     {60, 80}},
    {"FRAMES", Side::Dark, 3, {
        {toggle(94, "HOURS"), toggle(95, "MINUTES"), toggle(96, "SECONDS")},
        {toggle(97, "FRAMES"), toggle(90, "FRAMES 7"), toggle(91, "FRAMES 8")},
        {toggle(92, "FRAMES 9"), toggle(99, "FRAMES CLEAR"), toggle(87, "FRAMES 4")}},
     {46, 46, 46}},
    {"FRAMES 2", Side::Dark, 3, {
        {toggle(88, "5"), toggle(89, "6"), toggle(98, "BACK")},
        {toggle(84, "1"), toggle(85, "2"), toggle(86, "3")},
        {toggle(101, "MINUS"), toggle(83, "0"), toggle(93, "00")}},
     {46, 46, 46}},
    {"FRAMES 3", Side::Dark, 2, {
        {toggle(102, "FRAMES EQUALS"), toggle(100, "FRAMES PLUS"), list(32, "FRAME RATE")},
        {list(33, "RATE CHANGE"), choice(34, "TYPING", "Timecode", "Frames"), none()}},
     {80, 80}},
    {"CALC", Side::Dark, 3, {
        {toggle(70, "CLEAR"), toggle(69, "BACK"), toggle(68, "SIGN")},
        {toggle(74, "DIVIDE"), toggle(64, "7"), toggle(65, "8")},
        {toggle(66, "9"), toggle(73, "TIMES"), toggle(61, "4")}},
     {46, 46, 46}},
    {"CALC 2", Side::Dark, 3, {
        {toggle(62, "5"), toggle(63, "6"), toggle(72, "MINUS")},
        {toggle(58, "1"), toggle(59, "2"), toggle(60, "3")},
        {toggle(71, "PLUS"), toggle(57, "0"), toggle(67, "POINT")}},
     {46, 46, 46}},
    {"CALC 3", Side::Dark, 3, {
        {toggle(75, "CALC EQUALS"), toggle(76, "TO TEMPO"), toggle(77, "TO NEW TEMPO")},
        {toggle(78, "TO LENGTH MS"), toggle(79, "TO SAMPLES"), toggle(80, "TO FREQUENCY")},
        {toggle(81, "GET TEMPO"), toggle(82, "GET BEAT MS"), none()}},
     {46, 46, 46}}};
constexpr Spec panel {&theme, pages, 16, 103, -1, {{-1, -1}, {-1, -1}}, nullptr, {"", ""}, by_section};
} // namespace
KIT_PANEL(panel)

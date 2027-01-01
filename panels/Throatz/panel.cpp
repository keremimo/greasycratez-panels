// SPDX-License-Identifier: MIT
// Throatz on the MPC Sample. By GreasyCratez: from Sample Panels 0.1.0 (github.com/GreasyCratez/SamplePanels).
#include "../../kit/art.h"
#include "../../kit/mark.h"
#include "art.h"
using namespace kit;
namespace {
const Theme theme {
    {0xd8a8a4, 0xb88480, 0x101012, 0x2d2526, 0x5c1420, 0xffffff},
    {0x4c2028, 0x260e14, 0xffffff, 0xd3ccce, 0xf0607c, 0x101012},
    {0x7c3848, 0x281217, 0x160a0d, 0xe5d7da, 0xcdb3b9, 0xc8a046, 0xe22c28},
    {Cap::Ridged, 0x5a5a5e, 0x333336, 0x101012, 0xffffff, 0x000000},
    0xff4050};
void banner(Canvas& g, const Shown& s, const Area& at) {
    hang(g, art, int(s.value[111] * float(art.frames - 1) + 0.5f), at, theme.face.soft);
    g.text(at.x + 8, at.y + at.h - 32, "HEARS", 0xe8b0b8, small); g.text(at.x + 8, at.y + at.h - 18, s.text[112], white, value);
    g.text(at.x + at.w - 40, at.y + at.h - 32, "SINGS", 0xe8b0b8, small); g.text(at.x + at.w - 40, at.y + at.h - 18, s.text[113], white, value);
}
void brand(Canvas& g, const Shown&, const int* y, int rows) { greasy(g, g.w() * 5 / 6, (y[rows - 1] + y[rows]) / 2, theme.dark.soft, 0.75f); }

const Page pages[] {
    {"THROAT", Side::Face, 2, {
        {knob(2, "PITCH"), knob(3, "FORMANT"), list(4, "MODE")},
        {knob(5, "GROWL"), knob(1, "MIX"), knob(0, "VOLUME")}},
     {55, 55}, -1, banner, 90},
    {"LAYERS", Side::Dark, 2, {
        {knob(6, "HARMONY"), knob(7, "DOUBLER"), knob(8, "VOCODER")},
        {knob(9, "TALK BOX"), knob(95, "ECHO"), knob(99, "REVERB")}},
     {68, 68}},
    {"TUNE", Side::Dark, 3, {
        {list(10, "KEY"), list(11, "SCALE"), knob(12, "TUNE SPEED")},
        {knob(13, "ROBOT NOTE"), knob(14, "FINE"), knob(15, "THROAT LINK")},
        {knob(16, "VIBRATO"), knob(17, "VIBRATO RATE"), none()}},
     {66, 66, 66}, -1, nullptr, 0, brand},
    {"THROAT 2", Side::Dark, 3, {
        {knob(18, "RASP"), knob(19, "BREATH"), knob(20, "NOSE")},
        {knob(21, "SHAKE"), toggle(22, "FREEZE"), list(23, "STUTTER")},
        {list(24, "BACKWARDS"), knob(25, "DRAG"), none()}},
     {66, 66, 66}},
    {"SINGERS", Side::Dark, 2, {
        {list(26, "S1 INTERVAL"), list(30, "S2 INTERVAL"), list(34, "S3 INTERVAL")},
        {knob(27, "S1 LEVEL"), knob(31, "S2 LEVEL"), knob(35, "S3 LEVEL")}},
     {60, 68}},
    {"SINGERS 2", Side::Dark, 2, {
        {knob(28, "S1 FORMANT"), knob(32, "S2 FORMANT"), knob(36, "S3 FORMANT")},
        {knob(29, "S1 PAN"), knob(33, "S2 PAN"), knob(37, "S3 PAN")}},
     {68, 68}},
    {"SING", Side::Dark, 2, {
        {knob(38, "SING HUMAN"), knob(39, "SING GLIDE"), knob(40, "SING S")},
        {knob(41, "SING SIZE"), none(), none()}},
     {68, 68}},
    {"DOUBLER", Side::Dark, 3, {
        {list(42, "DBL VOICES"), knob(43, "DBL DETUNE"), knob(44, "DBL TIME")},
        {knob(45, "DBL WIDTH"), knob(46, "DBL DRIFT"), knob(47, "DBL THROATS")},
        {list(48, "DBL OCTAVES"), knob(49, "DBL S"), none()}},
     {66, 66, 66}},
    {"ENSEMBLE", Side::Dark, 3, {
        {list(50, "ENS MODE"), knob(51, "ENS DEPTH"), knob(52, "ENS SPEED")},
        {knob(53, "ENS TONE"), knob(54, "CHOP DEPTH"), list(55, "CHOP RATE")},
        {knob(56, "CHOP LENGTH"), knob(57, "CHOP SOFT"), none()}},
     {66, 66, 66}},
    {"CARRIER", Side::Dark, 3, {
        {choice(58, "CARR SOURCE", "Follow", "Fixed"), knob(59, "CARR NOTE"), list(60, "CARR CHORD")},
        {list(61, "CARR OCTAVE"), list(62, "CARR WAVE"), knob(63, "CARR DETUNE")},
        {knob(64, "CARR SUB"), knob(65, "CARR NOISE"), none()}},
     {66, 66, 66}},
    {"VOCODER", Side::Dark, 3, {
        {list(66, "VOC BANDS"), knob(67, "VOC SHIFT"), knob(68, "VOC RING")},
        {knob(69, "VOC S"), knob(70, "VOC RISE"), knob(71, "VOC FALL")},
        {knob(72, "VOC TILT"), knob(73, "VOC WIDE"), none()}},
     {66, 66, 66}},
    {"ROBOTS", Side::Dark, 2, {
        {knob(74, "VOICE"), knob(75, "COMPUTER"), knob(76, "WHISPER")},
        {knob(77, "TALK BITE"), knob(78, "TALK DRIVE"), knob(79, "TALK MOUTH")}},
     {68, 68}},
    {"COMP + WHISPER", Side::Dark, 3, {
        {knob(80, "COMP RATE"), knob(81, "COMP BITS"), knob(82, "COMP FLAT")},
        {knob(83, "COMP BUZZ"), none(), none()},
        {knob(84, "WHIS MOUTH"), knob(85, "WHIS TONE"), knob(86, "WHIS AIR")}},
     {66, 66, 66}},
    {"INPUT", Side::Dark, 3, {
        {knob(87, "IN LOW CUT"), knob(88, "IN GATE"), knob(89, "IN SQUEEZE")},
        {knob(90, "IN DE-ESS"), knob(91, "DRIVE"), knob(92, "LOW")},
        {knob(93, "HIGH"), knob(94, "WIDTH"), none()}},
     {66, 66, 66}},
    {"ECHO + ROOM", Side::Dark, 2, {
        {list(96, "ECHO TIME"), knob(97, "ECHO REPEAT"), knob(98, "ECHO TONE")},
        {knob(100, "REVERB SIZE"), knob(101, "REVERB DAMP"), knob(102, "REVERB MOD")}},
     {68, 68}},
    {"BENT", Side::Board, 3, {
        {knob(103, "Crack"), knob(104, "Jumble"), knob(105, "Leak")},
        {knob(106, "Starve"), knob(107, "Xtal"), knob(108, "Bit Rot")},
        {choice(109, "ROM", "Stock", "Twins", "Inside Out"), toggle(110, "Bend"), none()}},
     {66, 66, 66}}};
} // namespace
constexpr Spec panel {&theme, pages, 16, 114, 22, {{-1, 2}, {22, -1}}, nullptr, {"", ""}, 4};
KIT_PANEL(panel)

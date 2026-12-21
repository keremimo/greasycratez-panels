// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Crumbz, GreasyCratez's effect: an eight-bit converter with a key per bit, a filter, and a box of effects behind
// them. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Output, Drive, Naked, Dressed, Clock, Freq, Q, Filter, Engage, Bit1, Bit2, Bit3, Bit4, Bit5, Bit6, Bit7,
             Bit8, BitSet, Brain, WaveOn, Shape, Blend, EnvAmount, DelayOn, Time, Feedback, Division, PitchOn,
             Interval, Spread, StepOn, Mode, Steps, Speed, HoldStep, Glide, Swing, Step1Freq, Step2Freq, Step3Freq,
             Step4Freq, Step5Freq, Step6Freq, Step7Freq, Step8Freq, Step1Q, Step2Q, Step3Q, Step4Q, Step5Q, Step6Q,
             Step7Q, Step8Q, Step1Type, Step2Type, Step3Type, Step4Type, Step5Type, Step6Type, Step7Type, Step8Type,
             VibratoOn, VibRate, VibDepth, TouchOn, Attack, Release, TouchAmount, TubeOn, TubeDrive, Heat, Width,
             Memory, Sync, Tempo, Tap, StepLamp, ClipLamp, BeatLamp, Loop, Crystal, Cross, Sag, Stick, Bus, Core,
             Bend, Params };

constexpr uint32_t cream = rgb(246, 230, 190), amber = rgb(250, 178, 44), flipped = rgb(236, 62, 44);
const Theme theme {
    {rgb(78, 75, 72), rgb(46, 44, 42), cream, rgb(188, 180, 166), amber, rgb(26, 20, 10)},
    {rgb(44, 43, 44), rgb(24, 24, 26), cream, rgb(176, 170, 160), amber, rgb(26, 20, 10)},
    {rgb(118, 70, 32), rgb(72, 40, 18), rgb(28, 15, 8), rgb(236, 218, 194), rgb(212, 190, 164), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Smooth, rgb(255, 246, 220), rgb(238, 220, 180), rgb(176, 154, 114), rgb(26, 24, 22), rgb(22, 20, 20)},
    rgb(80, 236, 116),
    &wordmark, cream, cream};

// The eight keys, bit 1 (the smallest) to bit 8: grey muted, cream on, red flipped.
void keys(Canvas& g, const Shown& s, const Area& at) {
    const int left = at.x + 8, pitch = (at.w - 16) / 8, y = at.y + 4, h = at.h - 10;
    for (int i = 0; i < 8; ++i) {
        const int state = s.option(Bit1 + i, 3), x = left + i * pitch, cx = x + pitch / 2;
        const uint32_t key = state == 0 ? rgb(92, 90, 88) : state == 1 ? cream : flipped, on = state == 1 ? rgb(30, 26, 20) : white;
        g.rrect(float(x + 2), float(y + 2), float(pitch - 4), float(h), 5, black, 0.4f);
        g.rrect(float(x + 2), float(y), float(pitch - 4), float(h), 5, key);
        for (int c = 0; c < 3; ++c) if (s.row * 3 + c == i) g.rrect(float(x), float(y - 2), float(pitch), float(h + 4), 6, white, 0.7f, 1.4f);
        const char number[2] {char('1' + i), 0};
        g.centre(cx, y + h / 2 - value.height + 2, number, on, value);
        g.centre(cx, y + h / 2 + 2, state == 0 ? "MUTE" : state == 1 ? "ON" : "FLIP", on, small);
    }
}

const Page pages[] {
    {"BOX", Side::Face, 4, {
        {knob(Drive, "DRIVE"), knob(Clock, "CLOCK"), knob(Naked, "NAKED")},
        {knob(Freq, "FREQ"), knob(Q, "Q"), knob(Dressed, "DRESSED")},
        {choice(Filter, "FILTER", "LOW", "BAND", "HIGH"), list(BitSet, "BIT SET"), toggle(Brain, "BRAIN")},
        {foot(Tap, "TAP", false), wordmark_of("CRUMBZ"), foot(Engage, "BYPASS", true)}},
     {60, 60, 46, 42}},
    {"BITS", Side::Dark, 3, {
        {choice(Bit1, "BIT 1", "MUTE", "ON", "FLIP"), choice(Bit2, "BIT 2", "MUTE", "ON", "FLIP"), choice(Bit3, "BIT 3", "MUTE", "ON", "FLIP")},
        {choice(Bit4, "BIT 4", "MUTE", "ON", "FLIP"), choice(Bit5, "BIT 5", "MUTE", "ON", "FLIP"), choice(Bit6, "BIT 6", "MUTE", "ON", "FLIP")},
        {choice(Bit7, "BIT 7", "MUTE", "ON", "FLIP"), choice(Bit8, "BIT 8", "MUTE", "ON", "FLIP"), none()}},
     {44, 44, 44}, -1, keys, 80},
    {"WAVE", Side::Dark, 3, {
        {toggle(WaveOn, "WAVE ON"), list(Shape, "SHAPE"), none()},
        {knob(Blend, "BLEND"), knob(EnvAmount, "ENVELOPE"), none()},
        {toggle(PitchOn, "PITCH ON"), list(Interval, "INTERVAL"), knob(Spread, "SPREAD")}},
     {54, 62, 62}, WaveOn},
    {"DELAY", Side::Dark, 2, {
        {toggle(DelayOn, "DELAY ON"), list(Division, "DIVISION"), choice(Memory, "MEMORY", "BIG", "3 kB")},
        {knob(Time, "TIME"), knob(Feedback, "FEEDBACK"), none()}},
     {60, 64}, DelayOn},
    {"STEP", Side::Dark, 3, {
        {toggle(StepOn, "STEP ON"), list(Mode, "MODE"), list(Steps, "STEPS")},
        {list(Speed, "SPEED"), knob(HoldStep, "HOLD STEP"), knob(Glide, "GLIDE")},
        {knob(Swing, "SWING"), none(), none()}},
     {48, 58, 58}, StepOn, nullptr, 56, nullptr, false, Step1Freq, 8},
    {"STEPS 1-4", Side::Dark, 4, {
        {knob(Step1Freq, "1 FREQ"), knob(Step1Q, "1 Q"), choice(Step1Type, "1 TYPE", "LOW", "BAND", "HIGH")},
        {knob(Step2Freq, "2 FREQ"), knob(Step2Q, "2 Q"), choice(Step2Type, "2 TYPE", "LOW", "BAND", "HIGH")},
        {knob(Step3Freq, "3 FREQ"), knob(Step3Q, "3 Q"), choice(Step3Type, "3 TYPE", "LOW", "BAND", "HIGH")},
        {knob(Step4Freq, "4 FREQ"), knob(Step4Q, "4 Q"), choice(Step4Type, "4 TYPE", "LOW", "BAND", "HIGH")}},
     {55, 55, 55, 55}, StepOn},
    {"STEPS 5-8", Side::Dark, 4, {
        {knob(Step5Freq, "5 FREQ"), knob(Step5Q, "5 Q"), choice(Step5Type, "5 TYPE", "LOW", "BAND", "HIGH")},
        {knob(Step6Freq, "6 FREQ"), knob(Step6Q, "6 Q"), choice(Step6Type, "6 TYPE", "LOW", "BAND", "HIGH")},
        {knob(Step7Freq, "7 FREQ"), knob(Step7Q, "7 Q"), choice(Step7Type, "7 TYPE", "LOW", "BAND", "HIGH")},
        {knob(Step8Freq, "8 FREQ"), knob(Step8Q, "8 Q"), choice(Step8Type, "8 TYPE", "LOW", "BAND", "HIGH")}},
     {55, 55, 55, 55}, StepOn},
    {"MOVE", Side::Dark, 3, {
        {toggle(VibratoOn, "VIBRATO ON"), knob(VibRate, "VIB RATE"), knob(VibDepth, "VIB DEPTH")},
        {toggle(TouchOn, "TOUCH ON"), knob(Attack, "ATTACK"), knob(Release, "RELEASE")},
        {knob(TouchAmount, "TOUCH AMT"), none(), none()}},
     {60, 60, 60}, TouchOn},
    {"MORE", Side::Dark, 3, {
        {toggle(TubeOn, "TUBE ON"), knob(TubeDrive, "TUBE DRIVE"), knob(Heat, "HEAT")},
        {knob(Output, "OUTPUT"), knob(Width, "WIDTH"), none()},
        {choice(Sync, "SYNC", "MPC", "TAP"), knob(Tempo, "TEMPO"), none()}},
     {60, 60, 60}, TubeOn},
    {"BENT", Side::Board, 3, {
        {knob(Loop, "Loop"), knob(Crystal, "Crystal"), knob(Cross, "Cross")},
        {knob(Sag, "Sag"), knob(Stick, "Stick"), knob(Bus, "Bus")},
        {choice(Core, "Core", "Stock", "Nibble", "Twin"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec crumbz {&theme, pages, 10, Params, Engage, {{-1, Clock}, {Engage, -1}}};
KIT_PANEL(crumbz)

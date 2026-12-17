// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Tralalaz, GreasyCratez's effect: an arpeggiator of pitch shifts. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Volume, Dry, Wet, Option, Mode, Scale, SeqFX, BPM, Divide, Steps, Rotate, Step1, Step2, Step3, Step4,
             Step5, Step6, Step7, Step8, Clock, Random, Envelope, Active, SeqFXSw, Tap, Key1, Key2, Key3, Key4, Key5,
             Key6, Key7, Key8, U1Note1, U1Note2, U1Note3, U1Note4, U1Note5, U1Note6, U1Note7, U1Note8, U2Note1,
             U2Note2, U2Note3, U2Note4, U2Note5, U2Note6, U2Note7, U2Note8, U3Note1, U3Note2, U3Note3, U3Note4,
             U3Note5, U3Note6, U3Note7, U3Note8, Glide, Grain, Slew, Jitter, Smear, Drift, Crush, TouchCal, Bend,
             Params };

const Theme theme {
    {rgb(76, 100, 120), rgb(54, 73, 90), rgb(244, 248, 252), rgb(208, 216, 223), rgb(196, 192, 255), rgb(20, 18, 22)},
    {rgb(44, 60, 76), rgb(26, 38, 50), rgb(246, 244, 240), rgb(178, 182, 183), rgb(196, 192, 255), rgb(20, 18, 22)},
    {rgb(40, 58, 74), rgb(12, 20, 30), rgb(8, 13, 20), rgb(208, 220, 230), rgb(170, 188, 204), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Smooth, rgb(52, 54, 60), rgb(26, 28, 32), rgb(6, 6, 10), rgb(255, 255, 255), rgb(200, 212, 224)},
    rgb(192, 184, 255),
    &wordmark, rgb(44, 128, 136), rgb(44, 128, 136), Art::Dome, rgb(240, 244, 250), rgb(196, 212, 228)};

const Page pages[] {
    {"PEDAL", Side::Face, 4, {
        {knob(Volume, "VOLUME"), knob(Dry, "DRY"), knob(Wet, "WET")},
        {list(Mode, "MODE"), list(Scale, "SCALE"), knob(BPM, "BPM")},
        {list(Divide, "DIVIDE"), list(SeqFX, "SEQ FX"), knob(Option, "OPTION")},
        {foot(Tap, "TAP", false), wordmark_of("TRALALAZ"), foot(Active, "ACTIVE", true)}},
     {54, 54, 54, 38}},
    {"STEPS", Side::Dark, 3, {
        {list(Step1, "STEP 1"), list(Step2, "STEP 2"), list(Step3, "STEP 3")},
        {list(Step4, "STEP 4"), list(Step5, "STEP 5"), list(Step6, "STEP 6")},
        {list(Step7, "STEP 7"), list(Step8, "STEP 8"), none()}},
     {44, 44, 44}, -1, nullptr, 32, nullptr, false, Step1, 8},
    {"SEQ", Side::Dark, 3, {
        {knob(Steps, "STEPS"), knob(Rotate, "ROTATE"), knob(Glide, "GLIDE")},
        {choice(Clock, "CLOCK", "INTERNAL", "MPC"), list(Envelope, "ENVELOPE"), toggle(Random, "RANDOM")},
        {toggle(SeqFXSw, "SEQ FX ON"), none(), none()}},
     {60, 44, 38}},
    {"KEYS", Side::Dark, 3, {
        {toggle(Key1, "KEY 1"), toggle(Key2, "KEY 2"), toggle(Key3, "KEY 3")},
        {toggle(Key4, "KEY 4"), toggle(Key5, "KEY 5"), toggle(Key6, "KEY 6")},
        {toggle(Key7, "KEY 7"), toggle(Key8, "KEY 8"), none()}},
     {38, 38, 38}},
    {"USER 1", Side::Dark, 3, {
        {knob(U1Note1, "U1 NOTE 1"), knob(U1Note2, "U1 NOTE 2"), knob(U1Note3, "U1 NOTE 3")},
        {knob(U1Note4, "U1 NOTE 4"), knob(U1Note5, "U1 NOTE 5"), knob(U1Note6, "U1 NOTE 6")},
        {knob(U1Note7, "U1 NOTE 7"), knob(U1Note8, "U1 NOTE 8"), none()}},
     {60, 60, 60}},
    {"USER 2", Side::Dark, 3, {
        {knob(U2Note1, "U2 NOTE 1"), knob(U2Note2, "U2 NOTE 2"), knob(U2Note3, "U2 NOTE 3")},
        {knob(U2Note4, "U2 NOTE 4"), knob(U2Note5, "U2 NOTE 5"), knob(U2Note6, "U2 NOTE 6")},
        {knob(U2Note7, "U2 NOTE 7"), knob(U2Note8, "U2 NOTE 8"), none()}},
     {60, 60, 60}},
    {"USER 3", Side::Dark, 3, {
        {knob(U3Note1, "U3 NOTE 1"), knob(U3Note2, "U3 NOTE 2"), knob(U3Note3, "U3 NOTE 3")},
        {knob(U3Note4, "U3 NOTE 4"), knob(U3Note5, "U3 NOTE 5"), knob(U3Note6, "U3 NOTE 6")},
        {knob(U3Note7, "U3 NOTE 7"), knob(U3Note8, "U3 NOTE 8"), none()}},
     {60, 60, 60}},
    {"BENT", Side::Board, 3, {
        {knob(Grain, "Grain"), knob(Slew, "Slew"), knob(Jitter, "Jitter")},
        {knob(Smear, "Smear"), knob(Drift, "Drift"), knob(Crush, "Crush")},
        {choice(TouchCal, "Touch Cal", "Stock", "Ghost", "Stuck"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec tralalaz {&theme, pages, 8, Params, Tap, {{-1, Mode}, {Active, -1}}};
KIT_PANEL(tralalaz)

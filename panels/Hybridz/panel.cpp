// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Hybridz, GreasyCratez's effect: a tracking synthesizer for any input. Colours and order from its own skin.
#include "../../kit/panel.h"
using namespace kit;
namespace {
enum : int { Level, Sens, Comp, Dry, Wet, AWave, APitch, AVol, ASync, AMorph, APlay, BWave, BPitch, BTune, BVol,
             FltType, Freq, Reso, FltADSR, Clip, Drive, KeyTrk, FltMix, LFO1Wave, LFO1Rate, LFO2Wave, LFO2Rate, AmpAtk,
             AmpDcy, AmpSus, AmpRls, FltAtk, FltDcy, FltSus, FltRls, ModAtk, ModDcy, ModSus, ModRls, DistType,
             DistGain, DistTone, DistMix, ModType, ModRate, ModDepth, ModMix, DlyType, DlyTime, DlyFB, DlyMix, RevType,
             RevTime, RevDamp, RevMix, APitchADSR, APitchLFO1, APitchLFO2, APitchENV, AVolADSR, AVolLFO1, AVolLFO2,
             AVolENV, ASyncADSR, ASyncLFO1, ASyncLFO2, ASyncENV, AMorphADSR, AMorphLFO1, AMorphLFO2, AMorphENV,
             BPitchADSR, BPitchLFO1, BPitchLFO2, BPitchENV, BVolADSR, BVolLFO1, BVolLFO2, BVolENV, FilterADSR,
             FilterLFO1, FilterLFO2, FilterENV, Octave, Chrom, HNX, Glide, Footswitch, CleanRoute, TrackMode, EnvSens,
             EnvAtk, EnvRls, DlySync, DlyModDep, DlyModRate, LFO1Sync, LFO1Idx, LFO2Sync, LFO2Idx, Tuning, Jitter,
             ScaleKey, MicroTuning, BypOut, EncRed, EncYellow, EncGreen, EncBlue, RedDest, RedMin, RedMax, YelDest,
             YelMin, YelMax, GrnDest, GrnMin, GrnMax, BluDest, BluMin, BluMax, Bank, SlotAL, SlotAC, SlotAR, SlotBL,
             SlotBC, SlotBR, SlotCL, SlotCC, SlotCR, Slip, Clock, Stuck, Spill, Scan, Cross, TrackCap, Bend, Params };

const Theme theme {
    {rgb(220, 228, 238), rgb(192, 202, 216), rgb(28, 36, 52), rgb(85, 93, 108), rgb(40, 88, 176), rgb(255, 255, 255)},
    {rgb(28, 34, 48), rgb(14, 18, 26), rgb(246, 244, 240), rgb(174, 174, 175), rgb(104, 184, 248), rgb(20, 18, 22)},
    {rgb(86, 94, 110), rgb(48, 54, 66), rgb(24, 28, 36), rgb(160, 170, 186), rgb(190, 198, 212), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Smooth, rgb(58, 60, 68), rgb(28, 30, 36), rgb(8, 8, 12), rgb(255, 255, 255), rgb(128, 168, 224)},
    rgb(96, 176, 255)};

const Page pages[] {
    {"LEVEL", Side::Face, 3, {
        {knob(Sens, "SENS"), knob(Comp, "COMP"), knob(Level, "LEVEL")},
        {knob(Dry, "DRY"), knob(Wet, "WET"), knob(Glide, "GLIDE")},
        {knob(Octave, "OCTAVE"), list(Chrom, "CHROM"), knob(HNX, "HNX")}},
     {60, 60, 60}},
    {"PEDAL", Side::Face, 3, {
        {knob(EncRed, "ENC RED"), knob(EncYellow, "ENC YELLOW"), knob(EncGreen, "ENC GREEN")},
        {knob(EncBlue, "ENC BLUE"), list(Footswitch, "FOOTSWITCH"), choice(Bank, "BANK", "A", "B", "C")},
        {list(CleanRoute, "CLEAN ROUTE"), choice(TrackMode, "TRACK MODE", "FULL RANGE", "GTR FAST", "MONO BASS"), none()}},
     {60, 60, 44}},
    {"OSC A", Side::Dark, 2, {
        {list(AWave, "A WAVE"), knob(APitch, "A PITCH"), knob(AVol, "A VOL")},
        {knob(ASync, "A SYNC"), knob(AMorph, "A MORPH"), list(APlay, "A PLAY")}},
     {60, 60}},
    {"OSC B", Side::Dark, 2, {
        {list(BWave, "B WAVE"), knob(BPitch, "B PITCH"), knob(BTune, "B TUNE")},
        {knob(BVol, "B VOL"), choice(Clip, "CLIP", "SOFT", "HARD"), knob(Drive, "DRIVE")}},
     {60, 60}},
    {"FILTER", Side::Dark, 2, {
        {list(FltType, "FLT TYPE"), knob(Freq, "FREQ"), knob(Reso, "RESO")},
        {knob(FltADSR, "FLT ADSR"), knob(KeyTrk, "KEY TRK"), knob(FltMix, "FLT MIX")}},
     {60, 60}},
    {"ENV", Side::Dark, 3, {
        {knob(AmpAtk, "AMP ATK"), knob(AmpDcy, "AMP DCY"), knob(AmpSus, "AMP SUS")},
        {knob(AmpRls, "AMP RLS"), knob(FltAtk, "FLT ATK"), knob(FltDcy, "FLT DCY")},
        {knob(FltSus, "FLT SUS"), knob(FltRls, "FLT RLS"), none()}},
     {60, 60, 60}},
    {"ENV 2", Side::Dark, 3, {
        {knob(ModAtk, "MOD ATK"), knob(ModDcy, "MOD DCY"), knob(ModSus, "MOD SUS")},
        {knob(ModRls, "MOD RLS"), knob(EnvSens, "ENV SENS"), knob(EnvAtk, "ENV ATK")},
        {knob(EnvRls, "ENV RLS"), none(), none()}},
     {60, 60, 60}},
    {"LFO", Side::Dark, 3, {
        {knob(LFO1Rate, "LFO1 RATE"), list(LFO1Wave, "LFO1 WAVE"), toggle(LFO1Sync, "LFO1 SYNC")},
        {knob(LFO2Rate, "LFO2 RATE"), list(LFO2Wave, "LFO2 WAVE"), toggle(LFO2Sync, "LFO2 SYNC")},
        {knob(LFO1Idx, "LFO1 IDX"), knob(LFO2Idx, "LFO2 IDX"), none()}},
     {60, 60, 60}},
    {"ADSR TO", Side::Dark, 3, {
        {knob(APitchADSR, "A PITCH"), knob(AVolADSR, "A VOL"), knob(ASyncADSR, "A SYNC")},
        {knob(AMorphADSR, "A MORPH"), knob(BPitchADSR, "B PITCH"), knob(BVolADSR, "B VOL")},
        {knob(FilterADSR, "FILTER"), none(), none()}},
     {60, 60, 60}},
    {"LFO 1 TO", Side::Dark, 3, {
        {knob(APitchLFO1, "A PITCH"), knob(AVolLFO1, "A VOL"), knob(ASyncLFO1, "A SYNC")},
        {knob(AMorphLFO1, "A MORPH"), knob(BPitchLFO1, "B PITCH"), knob(BVolLFO1, "B VOL")},
        {knob(FilterLFO1, "FILTER"), none(), none()}},
     {60, 60, 60}},
    {"LFO 2 TO", Side::Dark, 3, {
        {knob(APitchLFO2, "A PITCH"), knob(AVolLFO2, "A VOL"), knob(ASyncLFO2, "A SYNC")},
        {knob(AMorphLFO2, "A MORPH"), knob(BPitchLFO2, "B PITCH"), knob(BVolLFO2, "B VOL")},
        {knob(FilterLFO2, "FILTER"), none(), none()}},
     {60, 60, 60}},
    {"ENV TO", Side::Dark, 3, {
        {knob(APitchENV, "A PITCH"), knob(AVolENV, "A VOL"), knob(ASyncENV, "A SYNC")},
        {knob(AMorphENV, "A MORPH"), knob(BPitchENV, "B PITCH"), knob(BVolENV, "B VOL")},
        {knob(FilterENV, "FILTER"), none(), none()}},
     {60, 60, 60}},
    {"DIST MOD", Side::Dark, 3, {
        {knob(DistGain, "DIST GAIN"), knob(DistTone, "DIST TONE"), knob(DistMix, "DIST MIX")},
        {knob(ModRate, "MOD RATE"), knob(ModDepth, "MOD DEPTH"), knob(ModMix, "MOD MIX")},
        {choice(DistType, "DIST TYPE", "SOFT", "HARD", "CRUSH"), choice(ModType, "MOD TYPE", "FLANGER", "CHORUS", "VIBRATO"), none()}},
     {60, 60, 38}},
    {"DELAY", Side::Dark, 3, {
        {knob(DlyTime, "DLY TIME"), knob(DlyFB, "DLY FB"), knob(DlyMix, "DLY MIX")},
        {knob(DlyModDep, "DLY MOD DEP"), knob(DlyModRate, "DLY MOD RATE"), none()},
        {choice(DlyType, "DLY TYPE", "DIGITAL", "ANALOG", "REV"), toggle(DlySync, "DLY SYNC"), none()}},
     {60, 60, 38}},
    {"REVERB", Side::Dark, 2, {
        {knob(RevTime, "REV TIME"), knob(RevDamp, "REV DAMP"), knob(RevMix, "REV MIX")},
        {list(RevType, "REV TYPE"), none(), none()}},
     {60, 44}},
    {"RED YEL", Side::Dark, 2, {
        {list(RedDest, "RED DEST"), knob(RedMin, "RED MIN"), knob(RedMax, "RED MAX")},
        {list(YelDest, "YEL DEST"), knob(YelMin, "YEL MIN"), knob(YelMax, "YEL MAX")}},
     {60, 60}},
    {"GRN BLU", Side::Dark, 2, {
        {list(GrnDest, "GRN DEST"), knob(GrnMin, "GRN MIN"), knob(GrnMax, "GRN MAX")},
        {list(BluDest, "BLU DEST"), knob(BluMin, "BLU MIN"), knob(BluMax, "BLU MAX")}},
     {60, 60}},
    {"OPTIONS", Side::Dark, 2, {
        {knob(Tuning, "TUNING"), knob(Jitter, "JITTER"), list(ScaleKey, "SCALE KEY")},
        {list(MicroTuning, "MICRO TUNING"), choice(BypOut, "BYP OUT", "THRU", "MUTE"), none()}},
     {60, 44}},
    {"BANKS", Side::Dark, 3, {
        {list(SlotAL, "SLOT A-L"), list(SlotAC, "SLOT A-C"), list(SlotAR, "SLOT A-R")},
        {list(SlotBL, "SLOT B-L"), list(SlotBC, "SLOT B-C"), list(SlotBR, "SLOT B-R")},
        {list(SlotCL, "SLOT C-L"), list(SlotCC, "SLOT C-C"), list(SlotCR, "SLOT C-R")}},
     {44, 44, 44}},
    {"BENT", Side::Board, 3, {
        {knob(Slip, "Slip"), knob(Clock, "Clock"), knob(Stuck, "Stuck")},
        {knob(Spill, "Spill"), knob(Scan, "Scan"), knob(Cross, "Cross")},
        {choice(TrackCap, "Track Cap", "Stock", "Slow", "Jumpy"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec hybridz {&theme, pages, 20, Params, -1, {{-1, Freq}, {-1, -1}}, nullptr, {"", ""}, 4};
KIT_PANEL(hybridz)

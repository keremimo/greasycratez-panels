// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Curvez, GreasyCratez's effect: eight effects in a row, each moved by a curve. An effect has two pages: its curve,
// from the plug-in's own shapes (curves.h), and the rest. Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
#include "curves.h"
using namespace kit;
namespace {
enum : int { Output, Speed, Depth, Mix, LowSplit, HighSplit, Level, Engage, TimeOn, TimeMix, TimeCurve, TimeLength,
             TimeShift, TimeSmooth, TimeDepth, TimeBand, TimeRun, TimeEnv, TimeAttack, TimeRelease, TimeRange,
             TimeWow, TimeTone, TimeSpread, TimeFeedback, DriveOn, DriveMix, DriveCurve, DriveLength, DriveShift,
             DriveSmooth, DriveDepth, DriveBand, DriveRun, DriveEnv, DriveAttack, DriveRelease, DriveStyle,
             DriveDrive, DriveGrip, DrivePush, DriveTone, NoiseOn, NoiseMix, NoiseCurve, NoiseLength, NoiseShift,
             NoiseSmooth, NoiseDepth, NoiseBand, NoiseRun, NoiseEnv, NoiseAttack, NoiseRelease, NoiseType, NoiseLevel,
             NoiseLowCut, NoiseHighCut, NoiseStereo, FilterOn, FilterMix, FilterCurve, FilterLength, FilterShift,
             FilterSmooth, FilterDepth, FilterBand, FilterRun, FilterEnv, FilterAttack, FilterRelease, FilterType,
             FilterCutoff, FilterReso, FilterSpread, FilterResMod, CrushOn, CrushMix, CrushCurve, CrushLength,
             CrushShift, CrushSmooth, CrushDepth, CrushBand, CrushRun, CrushEnv, CrushAttack, CrushRelease, CrushBits,
             CrushRate, CrushCrunch, CrushAim, CrushSoft, VolumeOn, VolumeMix, VolumeCurve, VolumeLength, VolumeShift,
             VolumeSmooth, VolumeDepth, VolumeBand, VolumeRun, VolumeEnv, VolumeAttack, VolumeRelease, VolumeTrim,
             VolumeSqueeze, VolumePunch, VolumeBody, VolumeStereo, PanOn, PanMix, PanCurve, PanLength, PanShift,
             PanSmooth, PanDepth, PanBand, PanRun, PanEnv, PanAttack, PanRelease, PanCenter, PanHaas, PanHaasTime,
             PanLaw, PanTrim, WidthOn, WidthMix, WidthCurve, WidthLength, WidthShift, WidthSmooth, WidthDepth,
             WidthBand, WidthRun, WidthEnv, WidthAttack, WidthRelease, WidthWidth, WidthMonoBelow, WidthSpace,
             WidthTrim, WidthAir, Place1, Place2, Place3, Place4, Place5, Place6, Place7, Place8, Swap12, Swap23,
             Swap34, Swap45, Swap56, Swap67, Swap78, Pen, TimePenX, TimePenY, DrivePenX, DrivePenY, NoisePenX,
             NoisePenY, FilterPenX, FilterPenY, CrushPenX, CrushPenY, VolumePenX, VolumePenY, PanPenX, PanPenY,
             WidthPenX, WidthPenY, Loop, Drift, Skip, Step, Cross, Leak, Patch, Bend, Params };

constexpr uint32_t gold = rgb(222, 188, 114);
constexpr uint32_t colours[8] {rgb(104, 208, 192), rgb(246, 144, 88), rgb(206, 200, 186), rgb(112, 162, 244), rgb(230, 108, 146), rgb(244, 200, 92), rgb(176, 144, 244), rgb(144, 212, 112)};
constexpr const char* names[8] {"TIME", "DRIVE", "NOISE", "FILTER", "CRUSH", "VOLUME", "PAN", "WIDTH"};
constexpr int each = DriveOn - TimeOn; // the eight effects have the same parameters in the same order
const Theme theme {
    {rgb(48, 48, 53), rgb(26, 26, 30), rgb(238, 232, 218), rgb(178, 173, 162), gold, rgb(30, 22, 8)},
    {rgb(48, 48, 53), rgb(26, 26, 30), rgb(238, 232, 218), rgb(178, 173, 162), gold, rgb(30, 22, 8)},
    {rgb(112, 32, 56), rgb(62, 14, 28), rgb(28, 6, 13), rgb(246, 214, 222), rgb(220, 180, 192), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Ridged, rgb(240, 214, 152), rgb(192, 160, 96), rgb(92, 72, 38), rgb(26, 20, 12), rgb(26, 20, 12)},
    gold,
    &wordmark, rgb(238, 232, 218), rgb(238, 232, 218)};

// The eight effects in the order the sound goes through them (cvz_engine.h orderOf(): each one comes out once), lit
// while on, with a bar for the mix. The parameter "Swap 1-2" trades the first two tiles.
void rack(Canvas& g, const Shown& s, const Area& at) {
    bool used[8] {};
    int order[8];
    for (int i = 0; i < 8; ++i) {
        const int m = s.option(Place1 + i, 8);
        order[i] = used[m] ? -1 : m;
        used[m] = true;
    }
    for (int i = 0, spare = 0; i < 8; ++i) if (order[i] < 0) { while (used[spare]) ++spare; order[i] = spare; used[spare] = true; }
    const int pitch = (at.w - 14) / 4, high = (at.h - 6) / 2;
    for (int i = 0; i < 8; ++i) {
        const int m = order[i], from = m * each, x = at.x + 7 + i % 4 * pitch, y = at.y + 3 + i / 4 * high, w = pitch - 8, h = high - 7;
        const bool lit = s.on(TimeOn + from);
        if (i % 4 < 3) g.fill(x + w, y + h / 2, 8, 2, gold, 0.8f);
        g.rrect(float(x), float(y), float(w), float(h), 5, lit ? mix(rgb(24, 24, 28), colours[m], 0.28f) : rgb(24, 24, 28));
        g.rrect(float(x), float(y), float(w), float(h), 5, colours[m], lit ? 1.0f : 0.35f, 1.3f);
        g.centre(x + w / 2, y + (h - 7 - small.height) / 2 + 1, names[m], lit ? colours[m] : theme.dark.soft, small);
        g.fill(x + 6, y + h - 8, w - 12, 3, black, 0.6f);
        g.fill(x + 6, y + h - 8, int(s.value[TimeMix + from] * float(w - 12)), 3, colours[m], lit ? 1.0f : 0.4f);
    }
}
// One turn of the page's curve, moved by SHIFT and rounded by SMOOTH as the plug-in does it. TIME is never rounded.
void curve(Canvas& g, const Shown& s, const Area& at) {
    const int m = (s.page - 2) / 2, from = m * each, x = at.x + 8, y = at.y + 2, w = at.w - 16, h = at.h - 6;
    g.rrect(float(x), float(y), float(w), float(h), 5, rgb(13, 14, 17));
    for (int i = 1; i < 8; ++i) g.fill(x + i * w / 8, y + 3, 1, h - 6, colours[m], i % 2 ? 0.08f : 0.2f);
    g.fill(x + 3, y + h / 2, w - 6, 1, colours[m], 0.14f);
    g.rrect(float(x), float(y), float(w), float(h), 5, colours[m], 0.7f, 1.2f);
    const int which = s.option(TimeCurve + from, m == 0 ? curves::times : curves::shapes);
    if (!which) { // its points are past the 512 parameters a panel can have
        g.centre(x + w / 2, y + h / 2 - value.height, "DRAWN BY HAND", colours[m], value);
        g.centre(x + w / 2, y + h / 2 + 2, "shown on the effect's own screen", theme.dark.soft, small);
        return;
    }
    static float points[curves::count]; // one thread calls (sample_companion.h)
    curves::make(m == 0, which, m == 0 ? 0 : s.value[TimeSmooth + from], s.option(TimeRun + from, 3) == 1, points);
    const float shift = 1 - s.value[TimeShift + from];
    float before = 0;
    for (int i = 0; i < w - 6; ++i) {
        float t = float(i) / float(w - 6) + shift;
        t -= std::floor(t);
        const float now = float(y + h - 7) - points[std::min(int(t * curves::count), curves::count - 1)] * float(h - 14);
        g.fill(x + 3 + i, int(now), 1, y + h - 4 - int(now), colours[m], 0.28f);
        if (i) g.line(float(x + 2 + i), before, float(x + 3 + i), now, 2, colours[m]);
        before = now;
    }
}

const Page pages[] {
    {"RACK", Side::Dark, 2, {
        {list(Speed, "SPEED"), knob(Depth, "DEPTH"), knob(Mix, "MIX")},
        {knob(Output, "OUTPUT"), wordmark_of("CURVEZ"), foot(Engage, "ENGAGE", true)}},
     {60, 56}, -1, rack, 100},
    {"ORDER", Side::Dark, 3, {
        {toggle(Swap12, "SWAP 1-2"), toggle(Swap23, "SWAP 2-3"), toggle(Swap34, "SWAP 3-4")},
        {toggle(Swap45, "SWAP 4-5"), toggle(Swap56, "SWAP 5-6"), toggle(Swap67, "SWAP 6-7")},
        {toggle(Swap78, "SWAP 7-8"), toggle(Level, "LEVEL"), none()}},
     {38, 38, 38}, -1, rack, 100},
    {"TIME", Side::Dark, 2, {
        {list(TimeCurve, "CURVE"), list(TimeLength, "LENGTH"), toggle(TimeOn, "TIME ON")},
        {knob(TimeMix, "MIX"), knob(TimeDepth, "DEPTH"), knob(TimeShift, "SHIFT")}},
     {52, 60}, TimeOn, curve, 108},
    {"TIME +", Side::Dark, 4, {
        {list(TimeRange, "RANGE"), knob(TimeWow, "WOW"), knob(TimeTone, "TONE")},
        {knob(TimeSpread, "SPREAD"), knob(TimeFeedback, "FEEDBACK"), knob(TimeSmooth, "SMOOTH")},
        {list(TimeBand, "BAND"), choice(TimeRun, "RUN", "LOOP", "HIT", "HIT LP"), none()},
        {knob(TimeEnv, "ENVELOPE"), knob(TimeAttack, "ATTACK"), knob(TimeRelease, "RELEASE")}},
     {56, 56, 48, 56}, TimeOn},
    {"DRIVE", Side::Dark, 2, {
        {list(DriveCurve, "CURVE"), list(DriveLength, "LENGTH"), toggle(DriveOn, "DRIVE ON")},
        {knob(DriveMix, "MIX"), knob(DriveDepth, "DEPTH"), knob(DriveShift, "SHIFT")}},
     {52, 60}, DriveOn, curve, 108},
    {"DRIVE +", Side::Dark, 4, {
        {list(DriveStyle, "STYLE"), knob(DriveDrive, "DRIVE"), knob(DriveGrip, "GRIP")},
        {knob(DrivePush, "PUSH"), knob(DriveTone, "TONE"), knob(DriveSmooth, "SMOOTH")},
        {list(DriveBand, "BAND"), choice(DriveRun, "RUN", "LOOP", "HIT", "HIT LP"), none()},
        {knob(DriveEnv, "ENVELOPE"), knob(DriveAttack, "ATTACK"), knob(DriveRelease, "RELEASE")}},
     {56, 56, 48, 56}, DriveOn},
    {"NOISE", Side::Dark, 2, {
        {list(NoiseCurve, "CURVE"), list(NoiseLength, "LENGTH"), toggle(NoiseOn, "NOISE ON")},
        {knob(NoiseMix, "MIX"), knob(NoiseDepth, "DEPTH"), knob(NoiseShift, "SHIFT")}},
     {52, 60}, NoiseOn, curve, 108},
    {"NOISE +", Side::Dark, 4, {
        {list(NoiseType, "TYPE"), knob(NoiseLevel, "LEVEL"), knob(NoiseLowCut, "LOW CUT")},
        {knob(NoiseHighCut, "HIGH CUT"), knob(NoiseStereo, "STEREO"), knob(NoiseSmooth, "SMOOTH")},
        {list(NoiseBand, "BAND"), choice(NoiseRun, "RUN", "LOOP", "HIT", "HIT LP"), none()},
        {knob(NoiseEnv, "ENVELOPE"), knob(NoiseAttack, "ATTACK"), knob(NoiseRelease, "RELEASE")}},
     {56, 56, 48, 56}, NoiseOn},
    {"FILTER", Side::Dark, 2, {
        {list(FilterCurve, "CURVE"), list(FilterLength, "LENGTH"), toggle(FilterOn, "FILTER ON")},
        {knob(FilterMix, "MIX"), knob(FilterDepth, "DEPTH"), knob(FilterShift, "SHIFT")}},
     {52, 60}, FilterOn, curve, 108},
    {"FILTER +", Side::Dark, 4, {
        {list(FilterType, "TYPE"), knob(FilterCutoff, "CUTOFF"), knob(FilterReso, "RESO")},
        {knob(FilterSpread, "SPREAD"), knob(FilterResMod, "RES MOD"), knob(FilterSmooth, "SMOOTH")},
        {list(FilterBand, "BAND"), choice(FilterRun, "RUN", "LOOP", "HIT", "HIT LP"), none()},
        {knob(FilterEnv, "ENVELOPE"), knob(FilterAttack, "ATTACK"), knob(FilterRelease, "RELEASE")}},
     {56, 56, 48, 56}, FilterOn},
    {"CRUSH", Side::Dark, 2, {
        {list(CrushCurve, "CURVE"), list(CrushLength, "LENGTH"), toggle(CrushOn, "CRUSH ON")},
        {knob(CrushMix, "MIX"), knob(CrushDepth, "DEPTH"), knob(CrushShift, "SHIFT")}},
     {52, 60}, CrushOn, curve, 108},
    {"CRUSH +", Side::Dark, 4, {
        {knob(CrushBits, "BITS"), knob(CrushRate, "RATE"), knob(CrushCrunch, "CRUNCH")},
        {list(CrushAim, "AIM"), knob(CrushSoft, "SOFT"), knob(CrushSmooth, "SMOOTH")},
        {list(CrushBand, "BAND"), choice(CrushRun, "RUN", "LOOP", "HIT", "HIT LP"), none()},
        {knob(CrushEnv, "ENVELOPE"), knob(CrushAttack, "ATTACK"), knob(CrushRelease, "RELEASE")}},
     {56, 56, 48, 56}, CrushOn},
    {"VOLUME", Side::Dark, 2, {
        {list(VolumeCurve, "CURVE"), list(VolumeLength, "LENGTH"), toggle(VolumeOn, "VOLUME ON")},
        {knob(VolumeMix, "MIX"), knob(VolumeDepth, "DEPTH"), knob(VolumeShift, "SHIFT")}},
     {52, 60}, VolumeOn, curve, 108},
    {"VOLUME +", Side::Dark, 4, {
        {knob(VolumeTrim, "TRIM"), knob(VolumeSqueeze, "SQUEEZE"), knob(VolumePunch, "PUNCH")},
        {knob(VolumeBody, "BODY"), knob(VolumeStereo, "STEREO"), knob(VolumeSmooth, "SMOOTH")},
        {list(VolumeBand, "BAND"), choice(VolumeRun, "RUN", "LOOP", "HIT", "HIT LP"), none()},
        {knob(VolumeEnv, "ENVELOPE"), knob(VolumeAttack, "ATTACK"), knob(VolumeRelease, "RELEASE")}},
     {56, 56, 48, 56}, VolumeOn},
    {"PAN", Side::Dark, 2, {
        {list(PanCurve, "CURVE"), list(PanLength, "LENGTH"), toggle(PanOn, "PAN ON")},
        {knob(PanMix, "MIX"), knob(PanDepth, "DEPTH"), knob(PanShift, "SHIFT")}},
     {52, 60}, PanOn, curve, 108},
    {"PAN +", Side::Dark, 4, {
        {knob(PanCenter, "CENTER"), knob(PanHaas, "HAAS"), knob(PanHaasTime, "HAAS TIME")},
        {choice(PanLaw, "LAW", "BAL", "COMB"), knob(PanTrim, "TRIM"), knob(PanSmooth, "SMOOTH")},
        {list(PanBand, "BAND"), choice(PanRun, "RUN", "LOOP", "HIT", "HIT LP"), none()},
        {knob(PanEnv, "ENVELOPE"), knob(PanAttack, "ATTACK"), knob(PanRelease, "RELEASE")}},
     {56, 56, 48, 56}, PanOn},
    {"WIDTH", Side::Dark, 2, {
        {list(WidthCurve, "CURVE"), list(WidthLength, "LENGTH"), toggle(WidthOn, "WIDTH ON")},
        {knob(WidthMix, "MIX"), knob(WidthDepth, "DEPTH"), knob(WidthShift, "SHIFT")}},
     {52, 60}, WidthOn, curve, 108},
    {"WIDTH +", Side::Dark, 4, {
        {knob(WidthWidth, "WIDTH"), knob(WidthMonoBelow, "MONO BELOW"), knob(WidthSpace, "SPACE")},
        {knob(WidthTrim, "TRIM"), knob(WidthAir, "AIR"), knob(WidthSmooth, "SMOOTH")},
        {list(WidthBand, "BAND"), choice(WidthRun, "RUN", "LOOP", "HIT", "HIT LP"), none()},
        {knob(WidthEnv, "ENVELOPE"), knob(WidthAttack, "ATTACK"), knob(WidthRelease, "RELEASE")}},
     {56, 56, 48, 56}, WidthOn},
    {"BANDS", Side::Dark, 1, {
        {knob(LowSplit, "LOW SPLIT"), knob(HighSplit, "HIGH SPLIT"), none()}},
     {60}, -1, rack, 100},
    {"BENT", Side::Board, 3, {
        {knob(Loop, "Loop"), knob(Drift, "Drift"), knob(Skip, "Skip")},
        {knob(Step, "Step"), knob(Cross, "Cross"), knob(Leak, "Leak")},
        {choice(Patch, "Patch", "Stock", "Reverse", "Flip"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec curvez {&theme, pages, 20, Params, Engage, {{-1, Speed}, {Engage, -1}}, nullptr, {"", ""}, 2};
KIT_PANEL(curvez)

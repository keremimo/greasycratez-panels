// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// TouchEQ 8, GreasyCratez's eight-band equaliser: a page per band under the response of all eight, from the plug-in's own
// filter formulas (toucheq_engine.h designBand() and Section::magSq()) at 44.1 kHz.
#include "../../kit/panel.h"
using namespace kit;
namespace {
enum : int { Output, Scale, Mix, Band, AdaptQ, Analyzer,
             On1, Type1, Freq1, Gain1, Q1, On2, Type2, Freq2, Gain2, Q2,
             On3, Type3, Freq3, Gain3, Q3, On4, Type4, Freq4, Gain4, Q4,
             On5, Type5, Freq5, Gain5, Q5, On6, Type6, Freq6, Gain6, Q6,
             On7, Type7, Freq7, Gain7, Q7, On8, Type8, Freq8, Gain8, Q8,
             Params };

const Theme theme {
    {rgb(38, 42, 54), rgb(20, 22, 30), rgb(240, 242, 246), rgb(168, 176, 194), rgb(248, 208, 72), rgb(20, 18, 22)},
    {rgb(38, 42, 54), rgb(20, 22, 30), rgb(240, 242, 246), rgb(168, 176, 194), rgb(248, 208, 72), rgb(20, 18, 22)},
    {},
    {Cap::Smooth, rgb(64, 70, 86), rgb(40, 44, 56), rgb(16, 18, 24), rgb(255, 255, 255), rgb(248, 208, 72)},
    rgb(248, 208, 72)};
constexpr uint32_t colours[8] {rgb(240, 92, 92), rgb(244, 150, 64), rgb(248, 208, 72), rgb(104, 212, 112),
                               rgb(84, 196, 232), rgb(104, 144, 248), rgb(172, 120, 240), rgb(236, 112, 196)};
constexpr float rate = 44100, q_low = 0.1f, q_mid = 0.70710678f, q_high = 18;
enum { LoCut48, LoCut12, LoShelf, Bell, HiShelf, Notch, HiCut12, HiCut48 };

struct Filter { // one section: warped frequency, damping and the mix of its three outputs
    float g, k, m0, m1, m2;
    float power(float t) const {
        const float w = t / g, nr = (m0 + m2) - m0 * w * w, ni = (m0 * k + m1) * w, dr = 1 - w * w, di = k * w;
        return (nr * nr + ni * ni) / std::max(dr * dr + di * di, 1e-30f);
    }
};
float frequency(const Shown& s, int band) { return 20 * std::pow(1000.0f, s.value[Freq1 + band * 5]); }
int design(const Shown& s, int band, Filter* out) {
    const int type = s.option(Type1 + band * 5, 8);
    const float u = s.value[Q1 + band * 5], gain = (s.value[Gain1 + band * 5] * 30 - 15) * s.plain(Scale, 2);
    float q = u <= 0.5f ? q_low * std::pow(q_mid / q_low, 2 * u) : q_mid * std::pow(q_high / q_mid, 2 * u - 1);
    const float g = std::tan(pi * std::min(frequency(s, band), 0.45f * rate) / rate), a = std::pow(10.0f, gain / 40);
    switch (type) {
    case LoCut48: case HiCut48: {
        constexpr float flat[4] {0.50979558f, 0.60134489f, 0.89997622f, 2.56291545f}; // an eighth-order Butterworth
        for (int i = 0; i < 4; ++i) {
            const float k = 1 / std::max(i == 3 ? flat[i] * q / q_mid : flat[i], 0.05f);
            out[i] = type == LoCut48 ? Filter {g, k, 1, -k, -1} : Filter {g, k, 0, 0, 1};
        }
        return 4;
    }
    case LoCut12: out[0] = {g, 1 / q, 1, -1 / q, -1}; return 1;
    case HiCut12: out[0] = {g, 1 / q, 0, 0, 1}; return 1;
    case Notch: out[0] = {g, 1 / q, 1, -1 / q, 0}; return 1;
    case LoShelf: out[0] = {g / std::sqrt(a), 1 / q, 1, (a - 1) / q, a * a - 1}; return 1;
    case HiShelf: out[0] = {g * std::sqrt(a), 1 / q, a * a, (1 - a) * a / q, 1 - a * a}; return 1;
    default:
        if (s.on(AdaptQ)) q = std::min(q * std::pow(2.0f, std::fabs(gain) / 15), q_high);
        out[0] = {g, 1 / (q * a), 1, (a * a - 1) / (q * a), 0};
        return 1;
    }
}

// 20 Hz to 20 kHz across, 15 dB up and down.
void response(Canvas& g, const Shown& s, const Area& at) {
    const int x = at.x + 6, y = at.y + 2, w = at.w - 12, h = at.h - 4;
    g.rrect(float(x), float(y), float(w), float(h), 4, rgb(12, 13, 18));
    auto level = [&](float db) { return float(y) + float(h) * (0.5f - std::clamp(db, -15.0f, 15.0f) / 32); };
    for (int db : {-12, -6, 0, 6, 12}) g.fill(x + 1, int(level(float(db))), w - 2, 1, rgb(120, 128, 150), db ? 0.22f : 0.6f);
    for (int f : {100, 1000, 10000}) {
        const int fx = x + int(std::log10(float(f) / 20) / 3 * float(w));
        g.fill(fx, y + 1, 1, h - 2, rgb(120, 128, 150), 0.35f);
        g.text(fx + 3, y + h - small.height, f == 100 ? "100" : f == 1000 ? "1k" : "10k", theme.dark.soft, small);
    }
    Filter filters[32];
    int count = 0;
    for (int b = 0; b < 8; ++b) if (s.on(On1 + b * 5)) count += design(s, b, filters + count);
    auto curve = [&](float hz) {
        const float t = std::tan(pi * std::min(hz, 0.49f * rate) / rate);
        float power = 1;
        for (int i = 0; i < count; ++i) power *= filters[i].power(t);
        return 10 * std::log10(std::max(power, 1e-30f));
    };
    float before = 0;
    for (int i = 0; i < w; i += 2) {
        const float now = level(curve(20 * std::pow(1000.0f, float(i) / float(w))));
        const float zero = level(0), top = std::min(now, zero), bottom = std::max(now, zero);
        g.fill(x + i, int(top), 2, int(bottom - top), theme.led, 0.16f);
        if (i) g.line(float(x + i - 2), before, float(x + i), now, 2, theme.led);
        before = now;
    }
    for (int pass = 0; pass < 2; ++pass) // the band in hand last, on top
        for (int b = 0; b < 8; ++b) {
            if ((b == s.page) != (pass == 1)) continue;
            const bool lit = s.on(On1 + b * 5);
            const int type = s.option(Type1 + b * 5, 8);
            const bool has_gain = type >= LoShelf && type <= HiShelf;
            const float px = float(x) + s.value[Freq1 + b * 5] * float(w), r = pass ? 8.0f : 6.0f;
            const float py = std::clamp(level(has_gain ? s.value[Gain1 + b * 5] * 30 - 15 : 0), float(y) + r, float(y + h) - r);
            if (pass) g.ring(px, py, r + 2, 1.4f, white);
            if (lit) g.disc(px, py, r, colours[b]);
            else { g.disc(px, py, r, rgb(12, 13, 18)); g.ring(px, py, r, 1.4f, colours[b]); }
            const char number[2] {char('1' + b), 0};
            g.centre(int(std::lround(px)), int(std::lround(py)) - small.height / 2, number, lit ? rgb(12, 13, 18) : colours[b], small);
        }
}

const Page pages[] {
    {"BAND 1", Side::Dark, 2, {
        {knob(Freq1, "FREQUENCY"), knob(Gain1, "GAIN"), knob(Q1, "Q")},
        {list(Type1, "TYPE"), toggle(On1, "BAND ON"), none()}},
     {64, 44}, On1, response, 92},
    {"BAND 2", Side::Dark, 2, {
        {knob(Freq2, "FREQUENCY"), knob(Gain2, "GAIN"), knob(Q2, "Q")},
        {list(Type2, "TYPE"), toggle(On2, "BAND ON"), none()}},
     {64, 44}, On2, response, 92},
    {"BAND 3", Side::Dark, 2, {
        {knob(Freq3, "FREQUENCY"), knob(Gain3, "GAIN"), knob(Q3, "Q")},
        {list(Type3, "TYPE"), toggle(On3, "BAND ON"), none()}},
     {64, 44}, On3, response, 92},
    {"BAND 4", Side::Dark, 2, {
        {knob(Freq4, "FREQUENCY"), knob(Gain4, "GAIN"), knob(Q4, "Q")},
        {list(Type4, "TYPE"), toggle(On4, "BAND ON"), none()}},
     {64, 44}, On4, response, 92},
    {"BAND 5", Side::Dark, 2, {
        {knob(Freq5, "FREQUENCY"), knob(Gain5, "GAIN"), knob(Q5, "Q")},
        {list(Type5, "TYPE"), toggle(On5, "BAND ON"), none()}},
     {64, 44}, On5, response, 92},
    {"BAND 6", Side::Dark, 2, {
        {knob(Freq6, "FREQUENCY"), knob(Gain6, "GAIN"), knob(Q6, "Q")},
        {list(Type6, "TYPE"), toggle(On6, "BAND ON"), none()}},
     {64, 44}, On6, response, 92},
    {"BAND 7", Side::Dark, 2, {
        {knob(Freq7, "FREQUENCY"), knob(Gain7, "GAIN"), knob(Q7, "Q")},
        {list(Type7, "TYPE"), toggle(On7, "BAND ON"), none()}},
     {64, 44}, On7, response, 92},
    {"BAND 8", Side::Dark, 2, {
        {knob(Freq8, "FREQUENCY"), knob(Gain8, "GAIN"), knob(Q8, "Q")},
        {list(Type8, "TYPE"), toggle(On8, "BAND ON"), none()}},
     {64, 44}, On8, response, 92},
    {"OUTPUT", Side::Dark, 2, {
        {knob(Output, "OUTPUT"), knob(Scale, "SCALE"), knob(Mix, "MIX")},
        {toggle(AdaptQ, "ADAPTIVE Q"), none(), none()}},
     {64, 44}, AdaptQ, response, 92},
};
} // namespace
constexpr Spec toucheq {&theme, pages, 9, Params, On1, {{-1, Output}, {-1, -1}}};
KIT_PANEL(toucheq)

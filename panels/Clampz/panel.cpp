// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Clampz, GreasyCratez's effect: a compressor with six styles. The picture is what the settings do to a level: the
// plug-in's own static curve (clamp_engine.h shapeOf() and staticCut()), before the make-up. Colours and order from
// its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Output, Input, Squeeze, Style_, Attack, Release, Ratio, BassSafe, Low, Mid, High, Mix, AutoGain,
             Lookahead, Limit, HearCut, Params };

constexpr uint32_t ink = rgb(40, 42, 48), sheet = rgb(236, 194, 156);
constexpr uint32_t colours[6] {rgb(58, 128, 104), rgb(60, 104, 168), rgb(206, 92, 22), rgb(116, 88, 176), rgb(158, 112, 20), rgb(184, 48, 52)};
const Theme theme {
    {rgb(222, 220, 214), rgb(200, 198, 191), ink, rgb(82, 84, 92), rgb(236, 138, 54), rgb(28, 22, 18)},
    {rgb(222, 220, 214), rgb(200, 198, 191), ink, rgb(82, 84, 92), rgb(236, 138, 54), rgb(28, 22, 18)},
    {},
    {Cap::Ridged, rgb(76, 78, 86), rgb(48, 50, 56), rgb(20, 20, 24), rgb(255, 255, 255), rgb(150, 150, 148)},
    rgb(70, 200, 120),
    &wordmark, ink, ink};

struct Style { float ratio, knee; bool remote; };
constexpr Style styles[6] {{4, 12, false}, {2.5f, 8, false}, {5, 3, false}, {3.5f, 18, false}, {6, 20, true}, {20, 2, false}};

// Level in across, level out up, both -60 to 0 dB; the straight line is no compression.
void curve(Canvas& g, const Shown& s, const Area& at) {
    const int x = at.x + 8, y = at.y + 2, w = at.w - 16, h = at.h - 6, kind = s.option(Style_, 6);
    const Style& st = styles[kind];
    const float squeeze = s.plain(Squeeze, 100), k = s.value[Ratio] * 2 - 1, base = 1 - 1 / st.ratio;
    const float slope = k >= 0 ? base + (1 - base) * k : base * (1 + 0.75f * k), knee = st.knee * (k > 0 ? 1 - 0.6f * k : 1);
    const float threshold = -0.42f * squeeze + knee * 0.5f * (1 - 0.01f * squeeze);
    g.rrect(float(x), float(y), float(w), float(h), 6, sheet);
    g.rrect(float(x), float(y), float(w), float(h), 6, rgb(150, 122, 98), 1, 1);
    auto across = [&](float db) { return float(x + 4) + (db + 60) / 60 * float(w - 8); };
    auto up = [&](float db) { return float(y + h - 4) - (std::clamp(db, -60.0f, 0.0f) + 60) / 60 * float(h - 8); };
    for (int db : {-48, -36, -24, -12}) {
        g.fill(int(across(float(db))), y + 2, 1, h - 4, ink, 0.12f);
        g.fill(x + 2, int(up(float(db))), w - 4, 1, ink, 0.12f);
    }
    g.line(across(-60), up(-60), across(0), up(0), 1, ink, 0.35f);
    float before = 0;
    for (int i = 0; i <= w - 8; i += 2) {
        const float in = float(i) / float(w - 8) * 60 - 60, over = in - threshold, half = knee / 2;
        float cut = over <= -half ? 0 : over >= half ? over : (over + half) * (over + half) / (2 * std::max(knee, 0.01f));
        if (st.remote) cut *= 0.45f + 0.55f * std::min(1.0f, cut / 18);
        const float now = up(in - std::clamp(cut * slope, 0.0f, 60.0f));
        const int top = int(up(in));
        g.fill(x + 4 + i, top, 2, int(now) - top, colours[kind], 0.22f);
        if (i) g.line(float(x + 2 + i), before, float(x + 4 + i), now, 2.4f, colours[kind]);
        before = now;
    }
    if (threshold < 0) {
        g.fill(int(across(threshold)), y + 2, 1, h - 4, colours[kind], 0.8f);
        char text[24];
        std::snprintf(text, sizeof(text), "%.0f dB", double(threshold));
        g.text(x + 8, y + 4, text, colours[kind], label);
    }
}

const Page pages[] {
    {"CLAMP", Side::Face, 2, {
        {knob(Input, "INPUT"), knob(Squeeze, "SQUEEZE"), knob(Output, "OUTPUT")},
        {list(Style_, "STYLE"), wordmark_of("CLAMPZ"), toggle(AutoGain, "AUTO GAIN")}},
     {66, 50}, -1, curve, 84},
    {"GRIP", Side::Face, 2, {
        {knob(Attack, "ATTACK"), knob(Release, "RELEASE"), knob(Ratio, "RATIO")},
        {knob(BassSafe, "BASS SAFE"), toggle(Lookahead, "LOOKAHEAD"), toggle(HearCut, "HEAR CUT")}},
     {60, 60}, -1, curve, 84},
    {"TONE", Side::Face, 2, {
        {knob(Low, "LOW"), knob(Mid, "MID"), knob(High, "HIGH")},
        {knob(Mix, "MIX"), toggle(Limit, "LIMIT"), none()}},
     {60, 60}, -1, curve, 84},
};
} // namespace
constexpr Spec clampz {&theme, pages, 3, Params, AutoGain, {{-1, Style_}, {-1, Squeeze}}};
KIT_PANEL(clampz)

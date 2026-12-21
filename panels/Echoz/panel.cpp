// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Echoz, GreasyCratez's effect: a spread echo. DECK shows where each band's echoes land, from the plug-in's own
// times (echoz_engine.h). Colours and order from its own skin.
#include "../../kit/panel.h"
#include "wordmark.h"
using namespace kit;
namespace {
enum : int { Level, ELevel, Tone, Feedback, STime, Effect, Hold, Voice, Sense, Motion, Width, Direct, LoCut, Clock,
             Skip, Drip, Rust, Feed, Leak, Chip, Bend, Params };

constexpr uint32_t teal = rgb(0, 126, 146), glow = rgb(86, 206, 220);
const Theme theme {
    {rgb(244, 245, 242), rgb(222, 224, 220), rgb(20, 19, 18), rgb(84, 88, 88), teal, white},
    {rgb(30, 38, 44), rgb(13, 17, 20), rgb(238, 246, 248), rgb(160, 176, 180), glow, rgb(8, 20, 24)},
    {rgb(18, 104, 118), rgb(8, 58, 68), rgb(5, 22, 28), rgb(206, 240, 244), rgb(168, 212, 218), rgb(200, 160, 70), rgb(226, 44, 40)},
    {Cap::Smooth, rgb(250, 244, 226), rgb(230, 222, 200), rgb(160, 152, 130), rgb(20, 19, 18), rgb(120, 116, 108)},
    rgb(255, 30, 46),
    &wordmark, glow, glow, Art::Band, rgb(34, 34, 36), rgb(70, 70, 74)};

// Six bands, low at the bottom; each one's first echo (large), its second tap, and their repeats, over a second.
void field(Canvas& g, const Shown& s, const Area& at) {
    constexpr float base[6] {86, 73, 61, 52, 43, 37}, span[6] {830, 590, 450, 330, 235, 170}, ratio[6] {0.41f, 0.64f, 0.47f, 0.72f, 0.55f, 0.66f};
    const int x = at.x + 8, y = at.y + 2, w = at.w - 16, h = at.h - 6;
    g.rrect(float(x), float(y), float(w), float(h), 5, rgb(4, 8, 10));
    g.rrect(float(x), float(y), float(w), float(h), 5, rgb(52, 66, 72), 1, 1);
    const float t = s.value[STime], reach = 0.35f * t + 0.65f * t * t, left = float(x + 26), wide = float(w - 36), low = float(y + h - 17), pitch = (low - float(y + 4)) / 6;
    for (int ms = 0; ms <= 1000; ms += 250) {
        const int at_x = int(left + wide * float(ms) / 1000);
        g.fill(at_x, y + 4, 1, h - 20, rgb(44, 62, 70));
        char text[8];
        std::snprintf(text, sizeof(text), ms == 1000 ? "1 s" : "%d", ms);
        g.centre(std::min(at_x, x + w - 12), y + h - small.height - 1, text, theme.dark.soft, small);
    }
    g.text(x + 6, y + 3, "HI", theme.dark.soft, small);
    g.text(x + 6, int(low) - small.height, "LO", theme.dark.soft, small);
    for (int b = 0; b < 6; ++b) {
        const float ms = base[b] + reach * span[b], by = low - (float(b) + 0.5f) * pitch;
        const uint32_t c = mix(rgb(24, 150, 170), rgb(180, 246, 236), float(b) / 5);
        const float when[4] {ms, ms * ratio[b], 2 * ms, 2 * ms * ratio[b] + ms * (1 - ratio[b])}, size[4] {4, 2.8f, 3, 2.2f}, light[4] {1, 0.75f, 0.5f, 0.4f};
        for (int i = 0; i < 4; ++i) if (when[i] <= 1000) g.disc(left + wide * when[i] / 1000, by, size[i], c, light[i]);
    }
}

const Page pages[] {
    {"PEDAL", Side::Face, 3, {
        {knob(ELevel, "E.LEVEL"), knob(Tone, "TONE"), knob(Feedback, "FEEDBACK")},
        {knob(STime, "S-TIME"), list(Voice, "VOICE"), knob(Level, "LEVEL")},
        {foot(Hold, "HOLD", true), wordmark_of("ECHOZ"), foot(Effect, "EFFECT", true)}},
     {62, 62, 46}},
    {"DECK", Side::Dark, 2, {
        {knob(Sense, "SENSE"), knob(Motion, "MOTION"), knob(Width, "WIDTH")},
        {knob(Direct, "DIRECT"), knob(LoCut, "LO CUT"), none()}},
     {60, 60}, -1, field, 96},
    {"BENT", Side::Board, 3, {
        {knob(Clock, "Clock"), knob(Skip, "Skip"), knob(Drip, "Drip")},
        {knob(Rust, "Rust"), knob(Feed, "Feed"), knob(Leak, "Leak")},
        {choice(Chip, "Chip", "Stock", "Reverse", "Scatter"), toggle(Bend, "BEND"), none()}},
     {66, 66, 66}},
};
} // namespace
constexpr Spec echoz {&theme, pages, 3, Params, Effect, {{-1, STime}, {Effect, -1}}};
KIT_PANEL(echoz)

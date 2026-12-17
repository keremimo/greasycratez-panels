// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// MoodRing Panel: a companion screen (sdk/include/sample_companion.h, sdk/docs/companions.md) for MoodRing, GreasyCratez's
// MOOD MKII-style wet channel and micro-looper (github.com/GreasyCratez/MoodRing, MIT). The plug-in stays as it is
// released; this library only reads its parameters and asks the host for changes.
//
// The look is MoodRing's own skin (its tools/make_skin.py: lilac enclosure, plum print, pink caps, the hidden options'
// dark panel, the red dip banks, the bent board, Barlow Semi Condensed), redrawn for a 320 x 218 page and a 320 x 144
// strip. Its five tabs are five pages:
//   PEDAL   the face: TIME / MIX / LENGTH, MODIFY / CLOCK / MODIFY, the three toggles, footswitches and PRESET
//   HIDDEN  the hidden options, each where it lives on the pedal
//   DIPS    the sixteen dip switches
//   BENT    the circuit bends
//   MIDI    clock divisions, MIDI clock, ramping, tap, expression, preset saves
// MoodRing is an effect, so the host shows this in a chain: the strip under the slots, where the host keeps the
// wheel, Push (it opens the full page) and Minus / Plus (the slots), and K1-K3 turn the row in hand; and the full page.
// On the full page: Minus / Plus turn pages, the wheel picks a row, K1-K3 turn its three controls (left, centre,
// right), Push taps the loop footswitch (the wet one is K1 on PEDAL's bottom row; Shift + Push is the host's way back).
// On DIPS the wheel walks the switches and Push flips one.
//
// Written before the kit (kit/panel.h), so it has code of its own and is not in tools/describe.cpp's checks.
//
// screen.json lists all 60 of MoodRing's parameters in its own order, so a handle is the plug-in's index.
#include <sample_companion.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>

namespace {

struct Glyph { unsigned offset; int width; };
struct Font { const Glyph* glyphs; const unsigned char* pixels; int height; int ascent; };
#include "fonts.h"

constexpr float pi = 3.14159265359f;
constexpr uint32_t rgb(unsigned r, unsigned g, unsigned b) { return r << 16 | g << 8 | b; }

// MoodRing's skin colours (make_skin.py)
constexpr uint32_t body_hi = rgb(222, 184, 219), body_lo = rgb(186, 140, 184);
constexpr uint32_t print = rgb(106, 59, 110), print_soft = rgb(118, 68, 120);
constexpr uint32_t cap = rgb(226, 180, 216), cap_hi = rgb(247, 236, 245), cap_lo = rgb(176, 130, 170);
constexpr uint32_t art = rgb(142, 92, 147), art_stripe = rgb(166, 116, 168), letter = rgb(247, 226, 240);
constexpr uint32_t hid_top = rgb(74, 40, 80), hid_bottom = rgb(52, 27, 58), hid_line = rgb(205, 160, 202);
constexpr uint32_t hid_text = rgb(240, 214, 236), hid_pick = rgb(150, 96, 156);
constexpr uint32_t dip_red = rgb(204, 52, 46), dip_red_hi = rgb(226, 82, 72), dip_slot = rgb(110, 22, 22);
constexpr uint32_t side = rgb(163, 115, 163), red_led = rgb(255, 70, 60), focus_orange = rgb(255, 170, 40);
constexpr uint32_t board_top = rgb(66, 28, 92), board_bottom = rgb(40, 16, 58), card = rgb(18, 10, 22);
constexpr uint32_t card_line = rgb(92, 62, 104), bend_red = rgb(226, 44, 40), white = rgb(255, 255, 255);
constexpr uint32_t night_top = rgb(40, 22, 46), night_bottom = rgb(18, 10, 22);

uint32_t mix(uint32_t a, uint32_t b, float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    uint32_t out = 0;
    for (int s = 0; s < 24; s += 8)
        out |= uint32_t(std::lround(float(a >> s & 255) * (1 - t) + float(b >> s & 255) * t)) << s;
    return out;
}

struct Canvas {
    const sample_screen_frame_t& f;
    int w() const { return int(f.width); }
    int h() const { return int(f.height); }
    void dot(int x, int y, uint32_t c, float alpha = 1) {
        if (x < 0 || y < 0 || x >= w() || y >= h() || alpha <= 0) return;
        auto& p = f.pixels[size_t(y) * f.stride + size_t(x)];
        p = alpha >= 1 ? c : mix(p, c, alpha);
    }
    void fill(int x, int y, int bw, int bh, uint32_t c) {
        for (int yy = std::max(0, y); yy < std::min(h(), y + bh); ++yy)
            for (int xx = std::max(0, x); xx < std::min(w(), x + bw); ++xx) f.pixels[size_t(yy) * f.stride + size_t(xx)] = c;
    }
    void gradient(int y0, int y1, uint32_t top, uint32_t bottom) {
        for (int y = y0; y < y1; ++y) fill(0, y, w(), 1, mix(top, bottom, float(y - y0) / float(std::max(1, y1 - y0 - 1))));
    }
    // Rounded rectangle, anti-aliased; `inset` > 0 leaves a ring that wide (an outline).
    void rrect(float x, float y, float bw, float bh, float r, uint32_t c, float alpha = 1, float inset = 0) {
        auto cover = [&](float px, float py, float x0, float y0, float x1, float y1, float rr) {
            const float cx = std::clamp(px, x0 + rr, x1 - rr), cy = std::clamp(py, y0 + rr, y1 - rr);
            const float d = std::hypot(px - cx, py - cy) - rr;
            return std::clamp(0.5f - d, 0.0f, 1.0f);
        };
        for (int py = int(y) - 1; py <= int(y + bh) + 1; ++py)
            for (int px = int(x) - 1; px <= int(x + bw) + 1; ++px) {
                const float sx = float(px) + 0.5f, sy = float(py) + 0.5f;
                float a = cover(sx, sy, x, y, x + bw, y + bh, r);
                if (inset > 0) a -= cover(sx, sy, x + inset, y + inset, x + bw - inset, y + bh - inset, std::max(0.0f, r - inset));
                if (a > 0) dot(px, py, c, a * alpha);
            }
    }
    void disc(float cx, float cy, float r, uint32_t c, float alpha = 1) {
        for (int y = int(cy - r - 1); y <= int(cy + r + 1); ++y)
            for (int x = int(cx - r - 1); x <= int(cx + r + 1); ++x) {
                const float a = std::clamp(r + 0.5f - std::hypot(float(x) + 0.5f - cx, float(y) + 0.5f - cy), 0.0f, 1.0f);
                if (a > 0) dot(x, y, c, a * alpha);
            }
    }
    void ring(float cx, float cy, float r, float width, uint32_t c, float alpha = 1) {
        for (int y = int(cy - r - 1); y <= int(cy + r + 1); ++y)
            for (int x = int(cx - r - 1); x <= int(cx + r + 1); ++x) {
                const float d = std::fabs(std::hypot(float(x) + 0.5f - cx, float(y) + 0.5f - cy) - (r - width / 2));
                const float a = std::clamp(width / 2 + 0.5f - d, 0.0f, 1.0f);
                if (a > 0) dot(x, y, c, a * alpha);
            }
    }
    void line(float x0, float y0, float x1, float y1, float width, uint32_t c) {
        const int n = std::max(1, int(std::hypot(x1 - x0, y1 - y0) * 2));
        for (int i = 0; i <= n; ++i) {
            const float t = float(i) / float(n);
            disc(x0 + (x1 - x0) * t, y0 + (y1 - y0) * t, width / 2, c, 0.5f);
        }
    }
    int width(const char* s, const Font& font) const {
        int x = 0;
        for (; *s; ++s) if (*s >= 32 && *s < 127) x += font.glyphs[*s - 32].width;
        return x;
    }
    // `top` is the line's top; returns where the text ended.
    int text(int x, int top, const char* s, uint32_t c, const Font& font) {
        for (; *s; ++s) {
            const unsigned code = static_cast<unsigned char>(*s);
            if (code < 32 || code > 126) continue;
            const auto& g = font.glyphs[code - 32];
            for (int yy = 0; yy < font.height; ++yy)
                for (int xx = 0; xx < g.width; ++xx) {
                    const unsigned a = font.pixels[g.offset + unsigned(yy * g.width + xx)];
                    if (a) dot(x + xx, top + yy, c, float(a) / 255.0f);
                }
            x += g.width;
        }
        return x;
    }
    void centre(int cx, int top, const char* s, uint32_t c, const Font& font) { text(cx - width(s, font) / 2, top, s, c, font); }
    // Reads bottom to top, the line's top facing left; `bottom` is where the first letter starts.
    void text_up(int left, int bottom, const char* s, uint32_t c, const Font& font) {
        for (; *s; ++s) {
            const unsigned code = static_cast<unsigned char>(*s);
            if (code < 32 || code > 126) continue;
            const auto& g = font.glyphs[code - 32];
            for (int yy = 0; yy < font.height; ++yy)
                for (int xx = 0; xx < g.width; ++xx) {
                    const unsigned a = font.pixels[g.offset + unsigned(yy * g.width + xx)];
                    if (a) dot(left + yy, bottom - xx, c, float(a) / 255.0f);
                }
            bottom -= g.width;
        }
    }
};

// --- What the pages hold ---

enum Kind { None, Knob, Choice, Switch, Foot };
struct Control {
    Kind kind = None;
    int handle = -1;
    const char* label = "";
    const char* options[3] {};
};
enum Style { Pedal, Hidden, Dips, Bent, Midi, Arc }; // Arc: the pedal's bottom row, on the purple arc
struct Page {
    const char* tab;
    Style style;
    int rows;
    Control row[4][3];
    int height[4]; // each row's share of the page under the tabs
};

constexpr Control knob(int h, const char* l) { return {Knob, h, l, {}}; }
constexpr Control choice(int h, const char* l, const char* a, const char* b, const char* c = nullptr) { return {Choice, h, l, {a, b, c}}; }
constexpr Control toggle(int h, const char* l) { return {Switch, h, l, {}}; }
constexpr Control foot(int h, const char* l) { return {Foot, h, l, {}}; }
constexpr Control none() { return {}; }

// MoodRing's parameter indices (its src/mood_params.h)
enum : int {
    Time, ModW, WetMode, WetOn, Mix, Clock, Routing, Preset, Length, ModL, LoopMode, LoopOn,
    Width, Tone, Sync, Freeze, RampWave, Balance, SpreadSolo, RampSpeed, Fade, Direct, LoopSize, Overdub,
    DipTime, DipModW, DipClock, DipModL, DipLength, DipBounce, DipSweep, DipPolarity,
    DipClassic, DipMiso, DipSpread, DipDryKill, DipTrails, DipLatch, DipNoDub, DipSmooth,
    MidiClock, Ramping, DivWet, DivLoop, Tap, Expression, ExpActive, MidiCh, SaveL, SaveR,
    WetLed, LoopLed, BXtal, BFinger, BRot, BAddr, BStarve, BCross, BPins, Bend,
    ParamCount
};

const Page pages[] {
    {"PEDAL", Pedal, 4, {
        {knob(Time, "TIME"), knob(Mix, "MIX"), knob(Length, "LENGTH")},
        {knob(ModW, "MODIFY"), knob(Clock, "CLOCK"), knob(ModL, "MODIFY")},
        {choice(WetMode, "", "REVERB", "DELAY", "SLIP"), choice(Routing, "", "IN", "LOOP+IN", "LOOP"),
         choice(LoopMode, "", "ENV", "TAPE", "STRETCH")},
        {foot(WetOn, "WET"), choice(Preset, "PRESET", "L", "LIVE", "R"), foot(LoopOn, "LOOP")}},
     {66, 66, 26, 42}},
    {"HIDDEN", Hidden, 4, {
        {knob(Width, "WIDTH"), knob(RampWave, "RAMP WAVE"), knob(Fade, "FADE")},
        {knob(Tone, "TONE"), knob(Balance, "BALANCE"), knob(Direct, "DIRECT LOOP")},
        {choice(Sync, "SYNC", "L>W", "OFF", "W>L"), choice(SpreadSolo, "SPREAD SOLO", "WET", "BOTH", "LOOP"),
         choice(LoopSize, "LOOP SIZE", "HALF", "FULL")},
        {toggle(Freeze, "FREEZE"), knob(RampSpeed, "RAMP SPEED"), toggle(Overdub, "OVERDUB")}},
     {62, 62, 34, 42}},
    {"DIPS", Dips, 0, {}, {}},
    {"BENT", Bent, 3, {
        {knob(BXtal, "Xtal"), knob(BFinger, "Finger"), knob(BRot, "Bit Rot")},
        {knob(BAddr, "Addr Skip"), knob(BStarve, "Starve"), knob(BCross, "Cross Clk")},
        {choice(BPins, "Pins", "LSB", "MID", "MSB"), toggle(Bend, "BEND"), none()}},
     {66, 66, 68, 0}},
    {"MIDI", Midi, 3, {
        {knob(DivWet, "CLK DIV WET"), knob(DivLoop, "CLK DIV LOOP"), choice(MidiClock, "MIDI CLOCK", "IGNORE", "FOLLOW")},
        {choice(Ramping, "RAMPING", "STOP", "RUN"), toggle(Tap, "TAP"), knob(Expression, "EXPRESSION")},
        {toggle(ExpActive, "EXP ACTIVE"), toggle(SaveL, "SAVE L"), toggle(SaveR, "SAVE R")}},
     {68, 68, 64, 0}},
};
constexpr int page_count = int(sizeof(pages) / sizeof(pages[0]));

// The dip banks in the pedal's photo order: CUSTOMIZE 8..1, then CONTROL 8..1.
struct Dip { int handle; const char* legend; const char* name; const char* note; };
const Dip dips[16] {
    {DipSmooth, "SMOOTH", "SMOOTH", "CLOCK sweeps smoothly, not in steps"},
    {DipNoDub, "NO DUB", "NO DUB", "Loop feedback 0 while overdubbing"},
    {DipLatch, "LATCH", "LATCH", "Hold functions latch"},
    {DipTrails, "TRAILS", "TRAILS", "Wet effects ring out after bypass"},
    {DipDryKill, "DRY KILL", "DRY KILL", "No dry signal, even when bypassed"},
    {DipSpread, "SPREAD", "SPREAD", "Stereo: ping-pong, scattered taps, pans"},
    {DipMiso, "MISO", "MISO", "Mono in, stereo out"},
    {DipClassic, "CLASSIC", "CLASSIC", "MKI sound: noisy clock, worn loops"},
    {DipPolarity, "POLARITY", "POLARITY", "Expression direction: forward or reverse"},
    {DipSweep, "SWEEP", "SWEEP", "B: knob sets the top. T: knob sets the bottom"},
    {DipBounce, "BOUNCE", "BOUNCE", "On: ramps keep moving. Off: one ramp"},
    {DipLength, "LENGTH", "LENGTH (LOOP)", "Ramping moves the loop's LENGTH"},
    {DipModL, "MODIFY", "MODIFY (LOOP)", "Ramping moves the loop's MODIFY"},
    {DipClock, "CLOCK", "CLOCK", "Ramping moves CLOCK"},
    {DipModW, "MODIFY", "MODIFY (WET)", "Ramping moves the wet MODIFY"},
    {DipTime, "TIME", "TIME", "Ramping moves TIME"},
};

// --- State ---

struct Shown { // everything a picture depends on: a draw with the same Shown changes nothing
    float value[ParamCount];
    char text[ParamCount][32];
    int page, row, dip;
    int16_t pots[3];
    uint8_t live[3];
    uint32_t width, height, area;
};

struct Panel {
    const sample_companion_host_t* host;
    int page = 0, row = 0, dip = 0;
    Shown shown {};
    bool drawn = false;
};

sample_companion_param_t read(const Panel& p, int handle) {
    sample_companion_param_t v {};
    if (handle >= 0 && !p.host->param(p.host->host, uint32_t(handle), &v)) v = {};
    return v;
}
bool on(const Shown& s, int handle) { return s.value[handle] >= 0.5f; }
int option(const Shown& s, int handle, int count) {
    return std::clamp(int(std::lround(s.value[handle] * float(count - 1))), 0, count - 1);
}
int option_count(const Control& c) { return c.options[2] ? 3 : 2; }

// --- Drawing ---

struct Look { uint32_t ink, soft, pill, pill_text, band; };
Look look(Style s) {
    switch (s) {
    case Pedal: return {print, print_soft, print, letter, rgb(255, 255, 255)};
    case Arc: return {letter, rgb(236, 208, 234), print, letter, rgb(255, 255, 255)};
    case Hidden: case Midi: return {hid_text, hid_line, hid_pick, white, rgb(255, 255, 255)};
    case Bent: return {white, rgb(190, 170, 200), bend_red, white, rgb(255, 255, 255)};
    case Dips: return {white, letter, print, letter, rgb(255, 255, 255)};
    }
    return {};
}

// A knob as MoodRing draws it: pink cap, ridged skirt, plum pointer; the bent board's are black with a red arc.
void draw_knob(Canvas& g, float cx, float cy, float r, float value, Style style) {
    constexpr float start = -0.75f * pi, span = 1.5f * pi;
    const float a = start + span * value;
    g.disc(cx + 0.5f, cy + 1.5f, r + 0.5f, rgb(0, 0, 0), 0.35f);
    if (style == Bent) {
        for (int i = 0; i <= 48; ++i) {
            const float t = float(i) / 48.0f, at = start + span * t;
            g.disc(cx + std::sin(at) * (r + 3), cy - std::cos(at) * (r + 3), 1.1f, value > 0.004f && t <= value ? bend_red : rgb(70, 50, 76));
        }
        g.disc(cx, cy, r, rgb(12, 12, 14));
        g.ring(cx, cy, r, 1.5f, rgb(70, 70, 76));
        g.line(cx + std::sin(a) * r * 0.3f, cy - std::cos(a) * r * 0.3f, cx + std::sin(a) * r * 0.85f,
               cy - std::cos(a) * r * 0.85f, 2.0f, white);
        return;
    }
    // skirt with teeth, then the cap lit from the top left
    for (int y = int(cy - r - 1); y <= int(cy + r + 1); ++y)
        for (int x = int(cx - r - 1); x <= int(cx + r + 1); ++x) {
            const float dx = float(x) + 0.5f - cx, dy = float(y) + 0.5f - cy, d = std::hypot(dx, dy);
            const float cover = std::clamp(r + 0.5f - d, 0.0f, 1.0f);
            if (cover <= 0) continue;
            const float light = std::clamp(0.5f - (dx + dy) / (2.8f * r), 0.0f, 1.0f);
            uint32_t c;
            if (d > r * 0.78f) {
                const bool tooth = std::sin(std::atan2(dy, dx) * 18) > 0;
                c = mix(cap_lo, cap, light * 0.9f);
                if (tooth) c = mix(c, cap_lo, 0.35f);
            } else {
                c = light > 0.5f ? mix(cap, cap_hi, (light - 0.5f) * 1.6f) : mix(cap_lo, cap, light * 2);
            }
            g.dot(x, y, c, cover);
        }
    g.ring(cx, cy, r * 0.8f, 1.0f, cap_lo, 0.6f);
    g.line(cx + std::sin(a) * r * 0.25f, cy - std::cos(a) * r * 0.25f, cx + std::sin(a) * r * 0.74f,
           cy - std::cos(a) * r * 0.74f, 2.2f, print);
}

// The white mark where a pot sits while it has not reached its value.
void pickup_knob(Canvas& g, float cx, float cy, float r, int pot) {
    constexpr float start = -0.75f * pi, span = 1.5f * pi;
    const float at = start + span * float(pot) / 127.0f;
    const float x = cx + std::sin(at) * (r + 5), y = cy - std::cos(at) * (r + 5);
    g.disc(x, y, 2.6f, rgb(0, 0, 0), 0.4f);
    g.disc(x, y, 2.0f, white);
}

void pill(Canvas& g, int x, int y, int w, int h, const char* s, uint32_t fill, uint32_t ink, const Font& font) {
    g.rrect(float(x), float(y), float(w), float(h), float(h) / 2, fill);
    g.centre(x + w / 2, y + (h - font.height) / 2, s, ink, font);
}

// Segmented options, the one picked filled; where the words do not fit, the picked word over one dot per position
// (a three-way toggle).
void draw_options(Canvas& g, const Shown& s, const Control& c, int left, int top, int w, int h, const Look& lk, Style style,
                  bool focused, int pot) {
    const int n = option_count(c), picked = option(s, c.handle, n);
    const Font& font = small_font;
    int total = 0;
    for (int i = 0; i < n; ++i) total += g.width(c.options[i], font);
    const int spare = w - total;
    const uint32_t pick_fill = style == Bent ? bend_red : lk.pill;
    if (style == Bent) g.rrect(float(left), float(top), float(w), float(h), 4, rgb(40, 40, 44));
    if (style != Pedal && style != Arc && spare >= n * 4) { // the pedal's own toggles always look like toggles
        int x = left;
        for (int i = 0; i < n; ++i) {
            const int cw = g.width(c.options[i], font) + spare / n + (i == n - 1 ? spare % n : 0);
            if (i == picked) {
                if (style == Bent) g.rrect(float(x + 1), float(top + 1), float(cw - 2), float(h - 2), 3, pick_fill);
                else g.rrect(float(x), float(top), float(cw), float(h), float(h) / 2, pick_fill);
            }
            g.centre(x + cw / 2, top + (h - font.height) / 2, c.options[i],
                     i == picked ? (style == Pedal || style == Arc ? letter : white) : lk.soft, font);
            if (pot >= 0) {
                const int at = std::clamp(int(std::lround(float(pot) / 127.0f * float(n - 1))), 0, n - 1);
                if (at == i) { g.disc(float(x + cw / 2), float(top + h + 3), 2.6f, rgb(0, 0, 0), 0.4f); g.disc(float(x + cw / 2), float(top + h + 3), 2.0f, white); }
            }
            x += cw;
        }
    } else {
        const int pw = std::min(w, g.width(c.options[picked], font) + 18), px = left + (w - pw) / 2, cx = left + w / 2;
        g.rrect(float(px), float(top), float(pw), float(h - 5), float(h - 5) / 2, pick_fill);
        g.centre(cx, top + (h - 5 - font.height) / 2, c.options[picked], style == Pedal || style == Arc ? letter : white, font);
        for (int i = 0; i < n; ++i) {
            const float dx = float(cx) + (float(i) - float(n - 1) / 2) * 9, dy = float(top + h + 1);
            g.disc(dx, dy, i == picked ? 2.2f : 1.6f, i == picked ? lk.ink : lk.soft, i == picked ? 1.0f : 0.7f);
            if (pot >= 0 && std::clamp(int(std::lround(float(pot) / 127.0f * float(n - 1))), 0, n - 1) == i)
                g.ring(dx, dy, 4.2f, 1.4f, white);
        }
        if (focused && style != Bent) g.rrect(float(px - 3), float(top - 3), float(pw + 6), float(h + 1), float(h + 1) / 2, lk.ink, 0.5f, 1.2f);
        return;
    }
    if (focused && style != Bent) g.rrect(float(left - 2), float(top - 2), float(w + 4), float(h + 4), float(h + 4) / 2, lk.ink, 0.5f, 1.2f);
}

// A footswitch LED as MoodRing lights it: wet red when on, pale pink with Freeze; loop dim while it listens, red when
// on, orange while it overdubs.
uint32_t led_colour(const Shown& s, bool wet, float& glow) {
    glow = 0;
    if (wet) {
        if (!on(s, WetOn)) return rgb(110, 30, 34);
        glow = 0.45f;
        return on(s, Freeze) ? rgb(255, 214, 232) : red_led;
    }
    if (!on(s, LoopOn)) return rgb(150, 50, 52); // always listening
    glow = 0.45f;
    return on(s, Overdub) ? rgb(255, 150, 60) : red_led;
}
void led(Canvas& g, float x, float y, uint32_t colour, float glow) {
    if (glow > 0) g.disc(x, y, 8, colour, 0.25f);
    g.disc(x, y, 4.5f, rgb(60, 20, 30));
    g.disc(x, y, 3.3f, colour);
}

// One control in its slot: x0..x0+w across, y0..y0+h down.
void draw_control(Canvas& g, const Shown& s, const Control& c, Style style, int x0, int y0, int w, int h, bool focused, int pot) {
    const Look lk = look(style);
    const int cx = x0 + w / 2;
    if (c.kind == None) return;
    if (style == Bent) { // a dark card as on the bent board
        g.rrect(float(x0 + 3), float(y0 + 2), float(w - 6), float(h - 4), 6, card);
        g.rrect(float(x0 + 3), float(y0 + 2), float(w - 6), float(h - 4), 6, focused ? hid_line : card_line, 1, focused ? 1.6f : 1);
    }
    switch (c.kind) {
    case Knob: {
        if (style == Bent) {
            const float r = std::min(13.0f, float(h - 18) / 2);
            const float kx = float(x0 + 8) + r + 3, ky = float(y0 + h / 2);
            draw_knob(g, kx, ky, r, s.value[c.handle], style);
            if (pot >= 0) pickup_knob(g, kx, ky, r + 1, pot);
            const int tx = int(kx + r) + 8;
            const int th = small_font.height + value_font.height;
            g.text(tx, y0 + (h - th) / 2, c.label, lk.soft, small_font);
            g.text(tx, y0 + (h - th) / 2 + small_font.height, s.text[c.handle], white, value_font);
            break;
        }
        const bool roomy = h >= 50;
        const int below = label_font.height + (roomy ? value_font.height : 0);
        const float r = std::clamp(float(h - below - 5) / 2, 8.0f, 17.0f);
        const float ky = float(y0 + 3) + r;
        draw_knob(g, float(cx), ky, r, s.value[c.handle], style);
        if (pot >= 0) pickup_knob(g, float(cx), ky, r, pot);
        const int ly = int(ky + r) + 1;
        if (roomy || !focused) g.centre(cx, ly, c.label, lk.ink, label_font);
        if (focused) {
            const char* t = s.text[c.handle];
            const int pw = std::max(34, g.width(t, value_font) + 14);
            pill(g, cx - pw / 2, roomy ? ly + label_font.height : ly, pw, value_font.height, t, lk.pill, lk.pill_text, value_font);
        }
        break;
    }
    case Choice: {
        const bool labelled = c.label[0] && h >= 32;
        const int ph = 17, block = (labelled ? label_font.height + 1 : 0) + ph;
        int top = y0 + (h - block) / 2;
        if (style == Bent) { top = y0 + 8; g.text(x0 + 12, top, c.label, lk.soft, small_font); top += small_font.height + 6; }
        else if (labelled) { g.centre(cx, top, c.label, lk.soft, label_font); top += label_font.height + 1; }
        const int inset = style == Bent ? 12 : style == Pedal || style == Arc ? 3 : 6;
        draw_options(g, s, c, x0 + inset, top, w - 2 * inset, style == Bent ? 22 : ph, lk, style, focused, pot);
        break;
    }
    case Switch: {
        const bool lit = on(s, c.handle);
        if (style == Bent) { // the bend toggle with its LED
            const int bx = x0 + w / 2;
            g.text(x0 + 12, y0 + 8, c.label, white, value_font);
            g.rrect(float(bx + 8), float(y0 + 12), 26, float(h - 24), 5, rgb(40, 40, 44));
            const float lever = lit ? float(y0 + 18) : float(y0 + h - 18);
            g.line(float(bx + 21), float(y0 + h / 2), float(bx + 21), lever, 3, rgb(200, 200, 206));
            g.disc(float(bx + 21), lever, 4, rgb(230, 230, 236));
            g.disc(float(bx + 30), float(y0 + 17), 3, lit ? rgb(255, 60, 50) : rgb(90, 30, 30));
            g.text(x0 + 12, y0 + h - 12 - small_font.height * 2, "down = stock", lk.soft, small_font);
            g.text(x0 + 12, y0 + h - 12 - small_font.height, "up = bent", lk.soft, small_font);
            if (pot >= 0) g.disc(float(bx + 4), pot >= 64 ? float(y0 + 18) : float(y0 + h - 18), 2, white);
            break;
        }
        const int pw = std::min(w - 14, std::max(64, g.width(c.label, label_font) + 22)), ph = 24;
        const int px = cx - pw / 2, py = y0 + (h - ph) / 2;
        if (lit) g.rrect(float(px), float(py), float(pw), float(ph), ph / 2.0f, lk.pill);
        g.rrect(float(px), float(py), float(pw), float(ph), ph / 2.0f, lit ? lk.pill_text : lk.soft, 1, 1.5f);
        g.centre(cx, py + (ph - label_font.height) / 2, c.label, lit ? lk.pill_text : lk.ink, label_font);
        if (focused) g.rrect(float(px - 3), float(py - 3), float(pw + 6), float(ph + 6), ph / 2.0f + 3, lk.ink, 0.5f, 1.2f);
        if (pot >= 0) g.disc(pot >= 64 ? float(px + pw + 6) : float(px - 6), float(py + ph / 2), 2, white);
        break;
    }
    case Foot: { // the pedal's footswitch and its LED
        float glow = 0;
        const uint32_t led = led_colour(s, c.handle == WetOn, glow);
        const float fy = float(y0 + h / 2 + 1), fr = std::min(14.0f, float(h) / 2 - 3);
        const float lx = float(cx) + (c.handle == WetOn ? -fr - 14 : fr + 14);
        ::led(g, lx, fy, led, glow);
        g.disc(float(cx), fy + 1.5f, fr + 1, rgb(0, 0, 0), 0.35f);
        g.disc(float(cx), fy, fr, rgb(30, 28, 32));
        for (int y = int(fy - fr); y <= int(fy + fr); ++y)
            for (int x = int(float(cx) - fr); x <= int(float(cx) + fr); ++x) {
                const float dx = float(x) + 0.5f - float(cx), dy = float(y) + 0.5f - fy, d = std::hypot(dx, dy);
                const float rr = fr - 3, a = std::clamp(rr + 0.5f - d, 0.0f, 1.0f);
                if (a > 0) g.dot(x, y, mix(rgb(250, 250, 252), rgb(130, 128, 136), 0.3f + (dx + dy) / (4 * rr)), a);
            }
        g.ring(float(cx), fy, fr - 6, 1.0f, rgb(150, 148, 156));
        if (focused) g.ring(float(cx), fy, fr + 4, 1.2f, lk.ink, 0.6f);
        if (pot >= 0) g.disc(float(cx) + (pot >= 64 ? fr + 5 : -fr - 5), fy - fr, 2, white);
        break;
    }
    case None: break;
    }
}

void draw_tabs(Canvas& g, int page, Style style) {
    const Look lk = look(style);
    const int tw = g.w() / page_count;
    for (int i = 0; i < page_count; ++i) {
        const int x = i * tw;
        if (i == page) pill(g, x + 4, 2, tw - 8, 14, pages[i].tab, style == Pedal ? print : lk.pill, style == Pedal ? letter : white, small_font);
        else g.centre(x + tw / 2, 2 + (14 - small_font.height) / 2, pages[i].tab, lk.soft, small_font);
    }
}

// The strip's top line, in a chain under the slots: the page in hand (picked on the full page) and the two channels,
// each its LED and mode, so the pedal's state shows while the strip only turns three controls.
void draw_strip_header(Canvas& g, const Shown& s, int page, Style style) {
    const Look lk = look(style);
    const char* tab = pages[page].tab;
    pill(g, 4, 2, g.width(tab, small_font) + 16, 14, tab, style == Pedal ? print : lk.pill, style == Pedal ? letter : white, small_font);
    const Control& wet = pages[0].row[2][0];
    const Control& loop = pages[0].row[2][2];
    int x = g.w() - 6;
    for (const Control* c : {&loop, &wet}) {
        const char* word = c->options[option(s, c->handle, 3)];
        x -= g.width(word, small_font);
        g.text(x, 2 + (14 - small_font.height) / 2, word, lk.ink, small_font);
        float glow = 0;
        const uint32_t colour = led_colour(s, c == &wet, glow);
        led(g, float(x - 8), 9, colour, glow);
        x -= 24;
    }
}

void draw_background(Canvas& g, Style style, int top) {
    switch (style) {
    case Pedal: case Arc: g.gradient(0, g.h(), body_hi, body_lo); break;
    case Hidden: g.gradient(0, g.h(), hid_top, hid_bottom); break;
    case Dips: g.gradient(0, g.h(), mix(side, rgb(0, 0, 0), 0.05f), mix(side, rgb(0, 0, 0), 0.35f)); break;
    case Bent:
        g.gradient(0, g.h(), board_top, board_bottom);
        for (int x = 6; x < g.w(); x += 12) { g.disc(float(x), float(top) - 1, 0.9f, rgb(160, 130, 60), 0.6f); g.disc(float(x), float(g.h() - 3), 0.9f, rgb(160, 130, 60), 0.6f); }
        break;
    case Midi: g.gradient(0, g.h(), night_top, night_bottom); break;
    }
}

void draw_dips(Canvas& g, const Shown& s, int top, bool compact) {
    const int w = g.w(), h = g.h() - top;
    const bool legends = !compact && h >= 170;
    const int margin = 8, gap = 10, bank = (w - 2 * margin - gap) / 2;
    const float pitch = float(bank) / 8;
    const int legend_bottom = top + 54, block_top = legends ? top + 58 : top + 6, block_h = 48;
    for (int b = 0; b < 2; ++b) {
        const int bx = margin + b * (bank + gap);
        g.rrect(float(bx) + 1, float(block_top) + 2, float(bank), float(block_h), 5, rgb(0, 0, 0), 0.3f);
        g.rrect(float(bx), float(block_top), float(bank), float(block_h), 5, dip_red);
        g.rrect(float(bx), float(block_top), float(bank), float(block_h), 5, dip_red_hi, 0.7f, 1);
        for (int i = 0; i < 8; ++i) {
            const int n = b * 8 + i;
            const Dip& d = dips[n];
            const float sx = float(bx) + pitch * float(i) + 2.5f, sw = pitch - 5;
            const float sy = float(block_top + 6), sh = float(block_h - 12);
            g.rrect(sx, sy, sw, sh, 2, dip_slot);
            const bool up = !on(s, d.handle); // OFF is up, as on the pedal
            const float ky = up ? sy + 1 : sy + sh / 2;
            g.rrect(sx + 1, ky, sw - 2, sh / 2 - 1, 1.5f, rgb(248, 244, 240));
            for (int l = 0; l < 3; ++l) g.fill(int(sx + 3), int(ky + 4 + float(l) * 3), int(sw - 6), 1, rgb(200, 196, 196));
            if (n == s.dip) g.rrect(sx - 2.5f, sy - 3, sw + 5, sh + 6, 3, focus_orange, 1, 1.6f);
            if (legends) {
                const uint32_t c = d.handle == DipClassic ? rgb(255, 176, 214) : rgb(255, 246, 250);
                g.text_up(int(sx + sw / 2) - small_font.height / 2, legend_bottom, d.legend, c, small_font);
            }
        }
        const int ly = block_top + block_h + 4;
        g.fill(bx + 4, ly, bank - 8, 1, rgb(255, 246, 250));
        g.centre(bx + bank / 2, ly + 3, b ? "CONTROL" : "CUSTOMIZE", rgb(255, 246, 250), label_font);
    }
    // the switch in hand
    const Dip& d = dips[s.dip];
    const int ny = block_top + block_h + 6 + label_font.height + (legends ? 10 : 2);
    char head[64];
    const bool lit = on(s, d.handle);
    if (d.handle == DipSweep) std::snprintf(head, sizeof(head), "%s  %s", d.name, lit ? "T" : "B");
    else if (d.handle == DipPolarity) std::snprintf(head, sizeof(head), "%s  %s", d.name, lit ? "R" : "F");
    else std::snprintf(head, sizeof(head), "%s  %s", d.name, lit ? "ON" : "OFF");
    if (ny + value_font.height <= g.h()) g.centre(w / 2, ny, head, white, value_font);
    if (ny + value_font.height + small_font.height <= g.h()) g.centre(w / 2, ny + value_font.height, d.note, letter, small_font);
}

void draw_pedal_art(Canvas& g, int bottom_row_top) {
    // the purple arc with its stripes behind the footswitches, and the boxes round the wet and loop strips
    const float r = float(g.w()) * 0.6f, cy = float(bottom_row_top) + r - 16;
    for (int y = std::max(0, bottom_row_top - 16); y < g.h(); ++y)
        for (int x = 0; x < g.w(); ++x) {
            const float d = std::hypot(float(x) + 0.5f - float(g.w()) / 2, float(y) + 0.5f - cy);
            const float a = std::clamp(r + 0.5f - d, 0.0f, 1.0f);
            if (a > 0) g.dot(x, y, (y % 3) ? art : art_stripe, a);
        }
}

void draw(Panel& p, const sample_screen_frame_t& f) {
    Canvas g {f};
    const Shown& s = p.shown;
    const Page& pg = pages[p.page];
    const int top = 18;
    const int w = g.w(), avail = g.h() - top;
    int total = 0;
    for (int r = 0; r < pg.rows; ++r) total += pg.height[r];
    // A strip (an effect in a chain), or a page too short for all rows: the row in hand only. On a strip the host keeps
    // the wheel, Push and Minus / Plus, so the page and row stay as they were left on the full page.
    const bool compact = f.area == SAMPLE_SCREEN_STRIP || avail < (pg.style == Dips ? 170 : total - 20);
    draw_background(g, pg.style, top);
    if (compact) draw_strip_header(g, s, p.page, pg.style);
    else draw_tabs(g, p.page, pg.style);
    if (pg.style == Dips) { draw_dips(g, s, top, compact); return; }

    int y[5] {};
    if (compact) {
        const int natural = std::min(avail, std::max(pg.height[p.row], 60));
        y[p.row] = top + (avail - natural) / 2;
        y[p.row + 1] = y[p.row] + natural;
    } else {
        int at = top;
        for (int r = 0; r < pg.rows; ++r) {
            y[r] = at;
            at += r == pg.rows - 1 ? g.h() - at : pg.height[r] * avail / total;
        }
        y[pg.rows] = g.h();
    }
    if (pg.style == Pedal && !compact) {
        draw_pedal_art(g, y[3]);
        // the strip boxes round TIME / MODIFY and LENGTH / MODIFY
        for (int c : {0, 2}) g.rrect(float(c * w / 3 + 5), float(y[0] + 1), float(w / 3 - 10), float(y[2] - y[0] - 3), 9, print, 0.9f, 1.6f);
    }
    if ((pg.style == Hidden || pg.style == Midi) && !compact)
        for (int c = 1; c < 3; ++c)
            for (int yy = y[0] + 4; yy < g.h() - 4; yy += 4) g.disc(float(c * w / 3), float(yy), 0.8f, hid_line, 0.7f);

    for (int r = 0; r < pg.rows; ++r) {
        if (compact && r != p.row) continue;
        const bool focused = r == p.row;
        if (focused && pg.style != Bent) g.fill(0, y[r] + 2, 3, y[r + 1] - y[r] - 4, look(pg.style).ink);
        for (int c = 0; c < 3; ++c) {
            const Control& ctl = pg.row[r][c];
            const int pot = focused && ctl.kind != None && f.pots[c] >= 0 && !f.pots_live[c] ? f.pots[c] : -1;
            int x0 = c * w / 3, cw = w / 3;
            if (pg.style == Pedal && c != 1) x0 += c == 0 ? 2 : -2; // inside the strip boxes
            if (pg.style == Bent && ctl.kind == Switch) cw = w - x0; // the bend card takes the rest of the row
            const Style style = pg.style == Pedal && r == 3 && !compact ? Arc : pg.style;
            draw_control(g, s, ctl, style, x0, y[r], cw, y[r + 1] - y[r], focused, pot);
        }
    }
}

// --- The companion's calls ---

void* create(const sample_companion_host_t* host) {
    if (!host || host->abi < 1 || host->param_count < ParamCount || !host->param || !host->set) return nullptr;
    // malloc and placement new: the library needs no C++ runtime of its own, only the C library
    void* memory = std::malloc(sizeof(Panel));
    if (!memory) return nullptr;
    auto* p = new (memory) Panel;
    p->host = host;
    return p;
}
void destroy(void* screen) {
    static_cast<Panel*>(screen)->~Panel();
    std::free(screen);
}

bool draw_call(void* screen, const sample_screen_frame_t* f) {
    auto& p = *static_cast<Panel*>(screen);
    Shown now {};
    for (int i = 0; i < ParamCount; ++i) {
        const auto v = read(p, i);
        now.value[i] = v.value;
        std::snprintf(now.text[i], sizeof(now.text[i]), "%s", v.text);
    }
    now.page = p.page;
    now.row = p.row;
    now.dip = p.dip;
    for (int k = 0; k < 3; ++k) { now.pots[k] = f->pots[k]; now.live[k] = f->pots_live[k]; }
    now.width = f->width;
    now.height = f->height;
    now.area = f->area;
    if (p.drawn && !f->redraw_all && !std::memcmp(&now, &p.shown, sizeof(now))) return false;
    p.shown = now;
    p.drawn = true;
    draw(p, *f);
    return true;
}

void flip(Panel& p, int handle) {
    const auto v = read(p, handle);
    p.host->set(p.host->host, uint32_t(handle), v.value >= 0.5f ? 0.0f : 1.0f);
}

bool input(void* screen, const sample_screen_input_t* in) {
    auto& p = *static_cast<Panel*>(screen);
    const Page& pg = pages[p.page];
    switch (in->kind) {
    case SAMPLE_SCREEN_STEP:
        p.page = std::clamp(p.page + (in->value > 0 ? 1 : -1), 0, page_count - 1);
        if (pages[p.page].rows) p.row = std::min(p.row, pages[p.page].rows - 1); // DIPS keeps the row for the next page
        return true;
    case SAMPLE_SCREEN_WHEEL:
        if (pg.style == Dips) p.dip = std::clamp(p.dip + in->value, 0, 15);
        else p.row = std::clamp(p.row + in->value, 0, pg.rows - 1);
        return true;
    case SAMPLE_SCREEN_PUSH:
        if (pg.style == Dips) flip(p, dips[p.dip].handle);
        else flip(p, LoopOn); // Shift + Push is the host's: back from an effect's full page
        return true;
    default: return false;
    }
}

void controls(void* screen, uint32_t handles[3]) {
    const auto& p = *static_cast<Panel*>(screen);
    const Page& pg = pages[p.page];
    for (int k = 0; k < 3; ++k) {
        const Control* c = pg.rows ? &pg.row[p.row][k] : nullptr;
        handles[k] = c && c->kind != None ? uint32_t(c->handle) : SAMPLE_SCREEN_NO_CONTROL;
    }
}

const sample_companion_t table {SAMPLE_COMPANION_ABI, sizeof(sample_companion_t), create, destroy, draw_call, input, controls, nullptr};

} // namespace

extern "C" __attribute__((visibility("default"))) const sample_companion_t* sample_companion_entry(uint32_t host_abi) {
    return host_abi >= 1 ? &table : nullptr;
}

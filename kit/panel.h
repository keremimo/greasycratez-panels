// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// The shared part of every panel: a companion screen (sdk/docs/companions.md) made from a description of an effect's
// pages. A panel is one file: its parameter indices, a Theme, its pages of rows of three controls, and a Spec; it ends
// with KIT_PANEL(spec). kit/README.md says how to write one.
//
// Minus / Plus turn pages, the wheel picks a row (on a DIP page a switch, on a program page a program), K1-K3 turn the
// row's three controls, Push flips the page's main switch. On a file page the wheel moves through the plug-in's own file
// list and Push opens a folder or loads a file; on a step page the wheel picks a step and Push flips it. In an effect chain the host keeps all but K1-K3, and the
// strip shows the row in hand.
//
// The library needs only the C library: no exceptions, no allocation but the panel itself.
#pragma once
#include <sample_companion.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>

namespace kit {

struct Glyph { unsigned offset; int width; };
struct Font { const Glyph* glyphs; const unsigned char* pixels; int height; int ascent; };
#include "fonts.h"

constexpr float pi = 3.14159265359f;
constexpr uint32_t rgb(unsigned r, unsigned g, unsigned b) { return r << 16 | g << 8 | b; }
constexpr uint32_t white = rgb(255, 255, 255), black = 0;

inline uint32_t mix(uint32_t a, uint32_t b, float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    uint32_t out = 0;
    for (int s = 0; s < 24; s += 8)
        out |= uint32_t(std::lround(float(a >> s & 255) * (1 - t) + float(b >> s & 255) * t)) << s;
    return out;
}

// --- Drawing ---

struct Canvas {
    const sample_screen_frame_t& f;
    int w() const { return int(f.width); }
    int h() const { return int(f.height); }
    void dot(int x, int y, uint32_t c, float alpha = 1) {
        if (x < 0 || y < 0 || x >= w() || y >= h() || alpha <= 0) return;
        auto& p = f.pixels[size_t(y) * f.stride + size_t(x)];
        p = alpha >= 1 ? c : mix(p, c, alpha);
    }
    void fill(int x, int y, int bw, int bh, uint32_t c, float alpha = 1) {
        for (int yy = std::max(0, y); yy < std::min(h(), y + bh); ++yy)
            for (int xx = std::max(0, x); xx < std::min(w(), x + bw); ++xx) dot(xx, yy, c, alpha);
    }
    void gradient(int x, int y, int bw, int bh, uint32_t top, uint32_t bottom) {
        for (int i = 0; i < bh; ++i) fill(x, y + i, bw, 1, mix(top, bottom, float(i) / float(std::max(1, bh - 1))));
    }
    // Rounded rectangle, anti-aliased; `line` > 0 draws an outline that wide.
    void rrect(float x, float y, float bw, float bh, float r, uint32_t c, float alpha = 1, float line = 0) {
        auto cover = [](float px, float py, float x0, float y0, float x1, float y1, float rr) {
            const float dx = px - std::clamp(px, x0 + rr, std::max(x0 + rr, x1 - rr));
            const float dy = py - std::clamp(py, y0 + rr, std::max(y0 + rr, y1 - rr));
            return std::clamp(0.5f - std::sqrt(dx * dx + dy * dy) + rr, 0.0f, 1.0f);
        };
        r = std::min({r, bw / 2, bh / 2});
        for (int py = int(y) - 1; py <= int(y + bh) + 1; ++py)
            for (int px = int(x) - 1; px <= int(x + bw) + 1; ++px) {
                const float sx = float(px) + 0.5f, sy = float(py) + 0.5f;
                float a = cover(sx, sy, x, y, x + bw, y + bh, r);
                if (line > 0) a -= cover(sx, sy, x + line, y + line, x + bw - line, y + bh - line, std::max(0.0f, r - line));
                if (a > 0) dot(px, py, c, a * alpha);
            }
    }
    void disc(float cx, float cy, float r, uint32_t c, float alpha = 1) {
        for (int y = std::max(0, int(cy - r - 1)); y <= std::min(h() - 1, int(cy + r + 1)); ++y)
            for (int x = std::max(0, int(cx - r - 1)); x <= std::min(w() - 1, int(cx + r + 1)); ++x) {
                const float dx = float(x) + 0.5f - cx, dy = float(y) + 0.5f - cy;
                const float a = std::clamp(r + 0.5f - std::sqrt(dx * dx + dy * dy), 0.0f, 1.0f);
                if (a > 0) dot(x, y, c, a * alpha);
            }
    }
    void ring(float cx, float cy, float r, float width, uint32_t c, float alpha = 1) {
        for (int y = std::max(0, int(cy - r - 1)); y <= std::min(h() - 1, int(cy + r + 1)); ++y)
            for (int x = std::max(0, int(cx - r - 1)); x <= std::min(w() - 1, int(cx + r + 1)); ++x) {
                const float dx = float(x) + 0.5f - cx, dy = float(y) + 0.5f - cy;
                const float a = std::clamp(width / 2 + 0.5f - std::fabs(std::sqrt(dx * dx + dy * dy) - (r - width / 2)), 0.0f, 1.0f);
                if (a > 0) dot(x, y, c, a * alpha);
            }
    }
    void line(float x0, float y0, float x1, float y1, float width, uint32_t c, float alpha = 1) {
        const float vx = x1 - x0, vy = y1 - y0, length = std::max(0.001f, vx * vx + vy * vy), r = width / 2;
        for (int y = int(std::min(y0, y1) - r - 1); y <= int(std::max(y0, y1) + r + 1); ++y)
            for (int x = int(std::min(x0, x1) - r - 1); x <= int(std::max(x0, x1) + r + 1); ++x) {
                const float px = float(x) + 0.5f - x0, py = float(y) + 0.5f - y0;
                const float t = std::clamp((px * vx + py * vy) / length, 0.0f, 1.0f);
                const float dx = px - vx * t, dy = py - vy * t;
                const float a = std::clamp(r + 0.5f - std::sqrt(dx * dx + dy * dy), 0.0f, 1.0f);
                if (a > 0) dot(x, y, c, a * alpha);
            }
    }
    static const Glyph* glyph(char ch, const Font& font) { return ch >= 32 && ch < 127 ? &font.glyphs[ch - 32] : nullptr; }
    int width(const char* s, const Font& font) const {
        int x = 0;
        for (; *s; ++s) if (const Glyph* g = glyph(*s, font)) x += g->width;
        return x;
    }
    // `top` is the line's top. Returns where the text ended.
    int text(int x, int top, const char* s, uint32_t c, const Font& font) {
        for (; *s; ++s) {
            const Glyph* g = glyph(*s, font);
            if (!g) continue;
            for (int yy = 0; yy < font.height; ++yy)
                for (int xx = 0; xx < g->width; ++xx)
                    if (const unsigned a = font.pixels[g->offset + unsigned(yy * g->width + xx)]) dot(x + xx, top + yy, c, float(a) / 255.0f);
            x += g->width;
        }
        return x;
    }
    void centre(int cx, int top, const char* s, uint32_t c, const Font& font) { text(cx - width(s, font) / 2, top, s, c, font); }
    // Centred in `room` pixels: in `font`, else the small one, else cut with two dots.
    void fit(int cx, int top, const char* s, uint32_t c, const Font& font, int room) {
        if (width(s, font) <= room) { centre(cx, top, s, c, font); return; }
        const int drop = font.ascent - small.ascent;
        if (width(s, small) <= room) { centre(cx, top + drop, s, c, small); return; }
        char cut[40];
        std::snprintf(cut, sizeof(cut) - 2, "%s", s);
        for (size_t n = std::strlen(cut); n > 1; --n) {
            cut[n - 1] = '.', cut[n] = '.', cut[n + 1] = 0;
            if (width(cut, small) <= room) break;
        }
        centre(cx, top + drop, cut, c, small);
    }
    // Reads bottom to top; `bottom` is where the first letter starts.
    void text_up(int left, int bottom, const char* s, uint32_t c, const Font& font) {
        for (; *s; ++s) {
            const Glyph* g = glyph(*s, font);
            if (!g) continue;
            for (int yy = 0; yy < font.height; ++yy)
                for (int xx = 0; xx < g->width; ++xx)
                    if (const unsigned a = font.pixels[g->offset + unsigned(yy * g->width + xx)]) dot(left + yy, bottom - xx, c, float(a) / 255.0f);
            bottom -= g->width;
        }
    }
};

// --- What a panel says about itself ---

constexpr int most_params = 512; // the host's limit (sdk/docs/companions.md)

// Everything a picture depends on. Two draws with the same Shown are the same picture.
struct Shown {
    float value[most_params];    // 0..1
    char text[most_params][32];  // the plug-in's own words for the value
    int page, row, dip;
    int program, programs;
    char program_name[64];
    int16_t pots[3];
    uint8_t live[3];
    uint32_t width, height, area;
    bool on(int handle) const { return value[handle] >= 0.5f; }
    // A knob with the range 0..top, as the plug-in holds it.
    float plain(int handle, float top) const { return value[handle] * top; }
    int option(int handle, int count) const { return std::clamp(int(std::lround(value[handle] * float(count - 1))), 0, count - 1); }
};

enum class Cap { Ridged, Grooved, Smooth, Dotted };
struct Knobs {
    Cap cap;
    uint32_t hi, mid, lo, pointer;
    uint32_t ring; // Smooth: a ring round the cap; Dotted: the dots and the inner ring
};
struct Ink { uint32_t hi, lo;       // the page's colour, top and bottom
             uint32_t text, soft;   // names; captions and lines
             uint32_t pick, on_pick; }; // what is picked or lit, and the text on it
struct Board { uint32_t hi, lo, card, line, dim, copper, bend; };
// What is painted on a Face page behind its last row: a filled band, a dome from the bottom edge, three lines over the
// row, rings round its middle; or a frame round the page.
enum class Art : uint8_t { None, Band, Dome, Lines, Rings, Frame };
struct Theme {
    Ink face, dark;
    Board board;
    Knobs knobs;
    uint32_t led;
    // The wordmark between the footswitches, if a page has one: its letters, their colour and the edge round them.
    const Font* word = nullptr;
    uint32_t word_ink = 0, word_edge = 0;
    Art art = Art::None;
    uint32_t art_a = 0, art_b = 0;
};

enum class Kind : uint8_t { None, Knob, Choice, List, Switch, Foot, Mark };
struct Control {
    Kind kind = Kind::None;
    int handle = -1;
    const char* label = "";
    const char* options[3] {};
    bool led = false;   // Foot: has a lamp that shows it is on
    bool lit_off = false; // ... or that it is off: a switch that bypasses when on
};
constexpr Control none() { return {}; }
constexpr Control knob(int h, const char* l) { return {Kind::Knob, h, l, {}, false}; }
// Two or three words, all on the screen.
constexpr Control choice(int h, const char* l, const char* a, const char* b, const char* c = nullptr) { return {Kind::Choice, h, l, {a, b, c}, false}; }
// More positions than fit: the plug-in's word for the one picked.
constexpr Control list(int h, const char* l) { return {Kind::List, h, l, {}, false}; }
constexpr Control toggle(int h, const char* l) { return {Kind::Switch, h, l, {}, false}; }
constexpr Control foot(int h, const char* l, bool led) { return {Kind::Foot, h, l, {}, led}; }

constexpr Control foot_off(int h, const char* l) { return {Kind::Foot, h, l, {}, true, true}; }
// The effect's name in Theme::word's letters, one or two lines ("NIGHT\nTERRORZ").
constexpr Control wordmark_of(const char* l) { return {Kind::Mark, -1, l, {}, false}; }
constexpr bool turns(const Control& c) { return c.kind != Kind::None && c.kind != Kind::Mark; }

enum class Side : uint8_t { Face, Dark, Board, Dips, Files, Steps };
struct Area { int x, y, w, h; };
// A panel's own drawing, in `at`. A backdrop gets the rows' tops too: rows[0] .. rows[n], the last one's end.
using Draw = void (*)(Canvas&, const Shown&, const Area& at);
using Backdrop = void (*)(Canvas&, const Shown&, const int* rows, int count);
// A plug-in's own file browser, as the parameters behind its screen's keys: `count` lines whose text is a name, a key for
// each, and keys to go up a folder and through the list. Each flip of a key is one press (GreasyCratez's gc_browser.h, and
// the samplers' own lists).
struct Files {
    int line, key, count;      // the first line's and the first key's handle
    int path;                  // its text says where the list is
    int up, back, on;          // up a folder; a page back and on, or with `middle` a line back and on
    int load = -1;             // loads the file last picked; -1: picking it again does
    int middle = -1;           // the plug-in itself keeps this line in hand; -1: the panel does
};
// Switches in rows of eight, from `first` on or as `handles` lists them.
struct Steps { int first, count; const short* handles = nullptr; int at(int i) const { return handles ? handles[i] : first + i; } };
constexpr int up_line = -1;    // Shown::dip on a file page: the path line, where Push goes up a folder
struct Page {
    const char* tab;
    Side side;
    int rows;
    Control row[4][3];
    int height[4];             // each row's share of the page
    int push = -1;             // the switch Push flips here; -1: the Spec's
    Draw banner = nullptr;     // a picture above the rows
    int banner_height = 0;     // its share
    Backdrop backdrop = nullptr; // over the page's colour, under the controls
    bool programs = false;     // the wheel picks the plug-in's program; the one row stays in hand
    int bars = -1, bar_count = 0; // in place of a banner: this many parameters from `bars` on, as bars
    const Files* files = nullptr; // Side::Files. The page's one row stays in hand
    const Steps* steps = nullptr; // Side::Steps. The same
};
struct Dip { int handle; /* -1: no switch there */ const char* legend; const char* note; const char* off = "OFF"; const char* on = "ON"; };
struct Status { int led; int word; bool lit_off = false; }; // the strip's top line: a lamp (-1 none) and a parameter's text (-1 none)
struct Spec {
    const Theme* theme;
    const Page* pages;
    int page_count;
    int params;
    int push;                  // the switch Push flips
    Status status[2];
    const Dip* dips = nullptr; // sixteen, two banks of eight; a second bank with no switch is not drawn
    const char* banks[2] {"", ""};
    int jump = 1;              // pages one click of Shift + wheel turns, when more than 1; by_section: to the next name
};
constexpr int by_section = -1; // pages named alike but for a number after them ("FILTER", "FILTER 2") are a section
inline size_t section_length(const char* tab) {
    size_t n = std::strlen(tab);
    if (n > 2 && tab[n - 1] >= 'B' && tab[n - 1] <= 'Z' && tab[n - 2] >= '0' && tab[n - 2] <= '9') --n; // "OSC 1B"
    const size_t all = n;
    while (n > 1 && tab[n - 1] >= '0' && tab[n - 1] <= '9') --n;
    return n > 1 && n < all && tab[n - 1] == ' ' ? n - 1 : all;
}
inline bool same_section(const char* a, const char* b) {
    const size_t n = section_length(a);
    return n == section_length(b) && !std::strncmp(a, b, n);
}
// The next switch there is from `at`, `by` switches on.
inline int step_dip(const Dip* dips, int at, int by) {
    for (int n = std::abs(by); n; --n)
        for (int to = at + (by > 0 ? 1 : -1); to >= 0 && to < 16; to += by > 0 ? 1 : -1)
            if (dips[to].handle >= 0) { at = to; break; }
    return at;
}

// --- Controls ---

constexpr float knob_start = -0.75f * pi, knob_span = 1.5f * pi;

inline void draw_cap(Canvas& g, const Knobs& k, float cx, float cy, float r, float value) {
    const float a = knob_start + knob_span * value, sx = std::sin(a), sy = -std::cos(a);
    g.disc(cx + 0.5f, cy + 2, r + 0.8f, black, 0.35f);
    if (k.cap == Cap::Dotted) {
        for (int i = 0; i < 11; ++i) {
            const float at = knob_start + knob_span * float(i) / 10;
            g.disc(cx + std::sin(at) * (r - 0.8f), cy - std::cos(at) * (r - 0.8f), 1.0f, k.ring);
        }
        r -= 3.5f;
    }
    const float edge = k.cap == Cap::Ridged ? 0.78f : 0.9f;
    for (int y = int(cy - r - 1); y <= int(cy + r + 1); ++y)
        for (int x = int(cx - r - 1); x <= int(cx + r + 1); ++x) {
            const float dx = float(x) + 0.5f - cx, dy = float(y) + 0.5f - cy, d = std::sqrt(dx * dx + dy * dy);
            const float cover = std::clamp(r + 0.5f - d, 0.0f, 1.0f);
            if (cover <= 0) continue;
            const float light = std::clamp(0.5f - (dx + dy) / (2.8f * r), 0.0f, 1.0f);
            uint32_t c;
            if (d > r * edge) {
                c = mix(k.lo, k.mid, light * 0.9f);
                if (k.cap != Cap::Smooth && std::sin(std::atan2(dy, dx) * 18) > 0) c = mix(c, k.lo, 0.4f);
            } else {
                c = light > 0.5f ? mix(k.mid, k.hi, (light - 0.5f) * 1.6f) : mix(k.lo, k.mid, light * 2);
                if (k.cap == Cap::Grooved && std::fmod(d, 3.0f) < 1) c = mix(c, k.lo, 0.45f);
            }
            g.dot(x, y, c, cover);
        }
    if (k.cap == Cap::Smooth) g.ring(cx, cy, r + 1.5f, 1.4f, k.ring);
    if (k.cap == Cap::Dotted) g.ring(cx, cy, r * 0.72f, 1.2f, k.ring, 0.8f);
    const float from = k.cap == Cap::Grooved ? 0.0f : 0.28f;
    g.line(cx + sx * r * from, cy + sy * r * from, cx + sx * r * 0.82f, cy + sy * r * 0.82f, 2.0f, k.pointer);
}

// Where a pot sits while it has not reached its value.
inline void mark(Canvas& g, float x, float y) { g.disc(x, y, 3.2f, black, 0.55f); g.disc(x, y, 2.0f, white); }
inline void knob_mark(Canvas& g, float cx, float cy, float r, int pot) {
    if (pot < 0) return;
    const float at = knob_start + knob_span * float(pot) / 127.0f;
    mark(g, cx + std::sin(at) * (r + 4), cy - std::cos(at) * (r + 4));
}
inline int pot_option(int pot, int count) { return std::clamp(int(std::lround(float(pot) / 127.0f * float(count - 1))), 0, count - 1); }

inline void pill(Canvas& g, int cx, int top, int h, const char* s, uint32_t fill, uint32_t ink, const Font& font, int least, int most) {
    const int pw = std::clamp(g.width(s, font) + 14, least, most);
    g.rrect(float(cx - pw / 2), float(top), float(pw), float(h), float(h) / 2, fill);
    g.fit(cx, top + (h - font.height) / 2, s, ink, font, pw - 8);
}

inline void lamp(Canvas& g, float x, float y, uint32_t colour, bool lit) {
    if (lit) g.disc(x, y, 8, colour, 0.28f);
    g.disc(x, y, 4.5f, rgb(24, 18, 20));
    g.disc(x, y, 3.3f, lit ? colour : mix(colour, black, 0.68f));
    if (lit) g.disc(x - 1, y - 1, 1.0f, white, 0.8f);
}

// Words side by side with the picked one filled; where they do not fit, the picked word over one dot per position.
inline void draw_words(Canvas& g, const Shown& s, const Control& c, Area at, const Ink& ink, uint32_t pick, uint32_t on_pick, float round,
                       bool focused, int pot) {
    const int n = c.options[2] ? 3 : 2, picked = s.option(c.handle, n);
    int total = 0;
    for (int i = 0; i < n; ++i) total += g.width(c.options[i], small);
    const int spare = at.w - total;
    if (spare >= n * 6) {
        int x = at.x;
        for (int i = 0; i < n; ++i) {
            const int cw = g.width(c.options[i], small) + spare / n;
            if (i == picked) g.rrect(float(x), float(at.y), float(cw), float(at.h), round, pick);
            g.centre(x + cw / 2, at.y + (at.h - small.height) / 2, c.options[i], i == picked ? on_pick : ink.soft, small);
            if (pot >= 0 && pot_option(pot, n) == i) mark(g, float(x + cw / 2), float(at.y + at.h + 2));
            x += cw;
        }
        if (focused) g.rrect(float(at.x - 2), float(at.y - 2), float(at.w + 4), float(at.h + 4), round + 2, ink.text, 0.45f, 1.2f);
        return;
    }
    const int cx = at.x + at.w / 2, pw = std::min(at.w, g.width(c.options[picked], small) + 18);
    if (focused) g.rrect(float(cx - pw / 2 - 2), float(at.y - 2), float(pw + 4), float(at.h), round + 2, ink.text, 0.45f, 1.2f);
    g.rrect(float(cx - pw / 2), float(at.y), float(pw), float(at.h - 4), round, pick);
    g.centre(cx, at.y + (at.h - 4 - small.height) / 2, c.options[picked], on_pick, small);
    for (int i = 0; i < n; ++i) {
        const float dx = float(cx) + (float(i) - float(n - 1) / 2) * 9, dy = float(at.y + at.h + 2);
        g.disc(dx, dy, i == picked ? 2.2f : 1.6f, i == picked ? ink.text : ink.soft, i == picked ? 1.0f : 0.7f);
        if (pot >= 0 && pot_option(pot, n) == i) g.ring(dx, dy, 4.4f, 1.4f, white);
    }
}

inline void draw_foot(Canvas& g, const Shown& s, const Theme& t, const Control& c, const Ink& ink, Area at, bool focused, int pot) {
    const int cx = at.x + at.w / 2;
    const bool labelled = at.h >= 36;
    const int below = labelled ? small.height : 0;
    const float r = std::clamp(float(at.h - below - 5) / 2, 8.0f, 17.0f);
    const float fy = float(at.y) + (float(at.h - below) - 2 * r) / 2 + r;
    g.disc(float(cx), fy + 2, r + 1, black, 0.4f);
    g.disc(float(cx), fy, r, rgb(34, 32, 36));
    const float cap = r - 2.5f;
    for (int y = int(fy - cap); y <= int(fy + cap); ++y)
        for (int x = int(float(cx) - cap); x <= int(float(cx) + cap); ++x) {
            const float dx = float(x) + 0.5f - float(cx), dy = float(y) + 0.5f - fy;
            const float a = std::clamp(cap + 0.5f - std::sqrt(dx * dx + dy * dy), 0.0f, 1.0f);
            if (a > 0) g.dot(x, y, mix(rgb(252, 252, 254), rgb(124, 122, 130), 0.3f + (dx + dy) / (4 * cap)), a);
        }
    g.ring(float(cx), fy, cap * 0.62f, 1.0f, rgb(150, 148, 156));
    if (focused) g.ring(float(cx), fy, r + 3.5f, 1.2f, ink.text, 0.6f);
    if (c.led) lamp(g, float(cx) + (cx > g.w() / 2 ? r + 15 : -r - 15), fy, t.led, s.on(c.handle) != c.lit_off);
    if (pot >= 0) mark(g, float(cx) + (pot >= 64 ? r + 5 : -r - 5), fy - r);
    if (labelled && c.label[0]) { // on a plate of the page's colour: a panel may draw behind its footswitches
        const int tw = std::min(g.width(c.label, small), at.w - 4) + 8, ty = at.y + at.h - small.height - 1;
        g.rrect(float(cx - tw / 2), float(ty + 1), float(tw), float(small.height - 2), 4, ink.lo, 0.92f);
        g.fit(cx, ty, c.label, ink.text, small, at.w - 4);
    }
}

inline void draw_word(Canvas& g, const Theme& t, const char* name, Area at) {
    if (!t.word) return;
    char lines[2][32] {};
    const char* cut = std::strchr(name, '\n');
    std::snprintf(lines[0], sizeof(lines[0]), "%.*s", cut ? int(cut - name) : 31, name);
    if (cut) std::snprintf(lines[1], sizeof(lines[1]), "%s", cut + 1);
    const int n = cut ? 2 : 1, pitch = t.word->ascent + 2, cx = at.x + at.w / 2;
    for (int i = 0; i < n; ++i) {
        const int x = cx - g.width(lines[i], *t.word) / 2, top = at.y + at.h / 2 - (n * pitch) / 2 + i * pitch - 1;
        if (t.word_edge != t.word_ink)
            for (int dy = -2; dy <= 2; ++dy)
                for (int dx = -2; dx <= 2; ++dx) if (dx * dx + dy * dy <= 5) g.text(x + dx, top + dy, lines[i], t.word_edge, *t.word);
    }
    for (int i = 0; i < n; ++i)
        g.text(cx - g.width(lines[i], *t.word) / 2, at.y + at.h / 2 - (n * pitch) / 2 + i * pitch - 1, lines[i], t.word_ink, *t.word);
}

// A control on the pedal's face or a dark page.
inline void draw_control(Canvas& g, const Shown& s, const Theme& t, const Control& c, const Ink& ink, Area at, bool focused, int pot) {
    const int cx = at.x + at.w / 2;
    switch (c.kind) {
    case Kind::None: return;
    case Kind::Mark: draw_word(g, t, c.label, at); return;
    case Kind::Foot: draw_foot(g, s, t, c, ink, at, focused, pot); return;
    case Kind::Knob: {
        const bool roomy = at.h >= 53;
        const int below = label.height + (roomy ? value.height : 0);
        const float r = std::clamp(float(at.h - below - 5) / 2, 8.0f, 25.0f), ky = float(at.y) + (float(at.h - below) - 2 * r) / 2 + r + 0.5f;
        draw_cap(g, t.knobs, float(cx), ky, r, s.value[c.handle]);
        knob_mark(g, float(cx), ky, r, pot);
        const int ly = int(ky + r) + 1;
        if (roomy || !focused) g.fit(cx, ly, c.label, ink.text, label, at.w - 4);
        const int vy = roomy ? ly + label.height - 1 : ly;
        if (focused) pill(g, cx, vy, value.height - 1, s.text[c.handle], ink.pick, ink.on_pick, value, 36, at.w - 4);
        else if (roomy) g.fit(cx, vy + (value.height - 1 - value.height) / 2, s.text[c.handle], ink.soft, value, at.w - 4);
        return;
    }
    case Kind::Choice: {
        const bool labelled = c.label[0] && at.h >= 32;
        const bool tall = at.h >= 50; // level with a List beside it
        const int ph = tall ? 19 : 17, gap = tall ? 2 : 1, block = (labelled ? label.height + gap : 0) + ph + (tall ? 5 : 3);
        int top = at.y + (at.h - block) / 2;
        if (labelled) { g.fit(cx, top, c.label, ink.text, label, at.w - 4); top += label.height + gap; }
        draw_words(g, s, c, {at.x + 5, top, at.w - 10, ph}, ink, ink.pick, ink.on_pick, float(ph) / 2, focused, pot);
        return;
    }
    case Kind::List: {
        const int ph = 19, block = label.height + 2 + ph + 5;
        const int top = at.y + (at.h - block) / 2, py = top + label.height + 2;
        g.fit(cx, top, c.label, ink.text, label, at.w - 4);
        const bool dark_text = ((ink.text >> 8) & 255) < 128; // a field the value reads on: lighter than a light face, darker than a dark one
        g.rrect(float(at.x + 5), float(py), float(at.w - 10), float(ph), 4, focused ? ink.pick : dark_text ? mix(ink.hi, white, 0.45f) : mix(ink.lo, black, 0.35f));
        g.rrect(float(at.x + 5), float(py), float(at.w - 10), float(ph), 4, ink.soft, 0.6f, 1);
        g.fit(cx, py + (ph - value.height) / 2, s.text[c.handle], focused ? ink.on_pick : ink.text, value, at.w - 18);
        const int bx = at.x + 9, bw = at.w - 18, by = py + ph + 3;
        g.fill(bx, by, bw, 1, ink.soft, 0.6f);
        g.disc(float(bx) + s.value[c.handle] * float(bw), float(by) + 0.5f, 2.2f, ink.text);
        if (pot >= 0) mark(g, float(bx) + float(pot) / 127 * float(bw), float(by) + 0.5f);
        return;
    }
    case Kind::Switch: {
        const bool lit = s.on(c.handle);
        const int pw = std::min(at.w - 10, std::max(64, g.width(c.label, label) + 20)), ph = 24, px = cx - pw / 2, py = at.y + (at.h - ph) / 2;
        if (lit) g.rrect(float(px), float(py), float(pw), float(ph), ph / 2.0f, ink.pick);
        else g.rrect(float(px), float(py), float(pw), float(ph), ph / 2.0f, ink.soft, 0.8f, 1.3f);
        g.fit(cx, py + (ph - label.height) / 2, c.label, lit ? ink.on_pick : ink.soft, label, pw - 12);
        if (focused) g.rrect(float(px - 3), float(py - 3), float(pw + 6), float(ph + 6), ph / 2.0f + 3, ink.text, 0.5f, 1.2f);
        if (pot >= 0) mark(g, pot >= 64 ? float(px + pw + 4) : float(px - 4), float(py + ph / 2));
        return;
    }
    }
}

// The bent board: each control on a dark card, black knobs with an arc, the bend lever.
inline void draw_bent(Canvas& g, const Shown& s, const Theme& t, const Control& c, Area at, bool focused, int pot) {
    if (!turns(c)) return;
    const Board& b = t.board;
    const Ink ink {b.hi, b.lo, white, b.dim, b.bend, white};
    const float x = float(at.x + 3), y = float(at.y + 2), w = float(at.w - 6), h = float(at.h - 4);
    g.rrect(x, y, w, h, 6, b.card);
    g.rrect(x, y, w, h, 6, b.line, focused ? 1.0f : 0.35f, focused ? 1.8f : 1.0f);
    if (c.kind == Kind::Knob) {
        const float r = std::min(14.0f, (h - 12) / 2), kx = x + r + 9, ky = y + h / 2 + 1;
        for (int i = 0; i <= 40; ++i) {
            const float v = float(i) / 40, a = knob_start + knob_span * v;
            g.disc(kx + std::sin(a) * (r + 3), ky - std::cos(a) * (r + 3), 1.1f, s.value[c.handle] > 0.004f && v <= s.value[c.handle] ? b.bend : mix(b.card, b.dim, 0.3f));
        }
        g.disc(kx, ky, r, rgb(12, 12, 14));
        g.ring(kx, ky, r, 1.5f, rgb(74, 74, 80));
        const float a = knob_start + knob_span * s.value[c.handle];
        g.line(kx + std::sin(a) * r * 0.3f, ky - std::cos(a) * r * 0.3f, kx + std::sin(a) * r * 0.82f, ky - std::cos(a) * r * 0.82f, 2, white);
        knob_mark(g, kx, ky, r + 1, pot);
        const int left = int(kx + r) + 7, room = int(x + w) - left - 3, top = int(y + h / 2) - (small.height + value.height) / 2;
        g.fit(left + room / 2, top, c.label, b.dim, small, room);
        g.fit(left + room / 2, top + small.height, s.text[c.handle], white, value, room);
        return;
    }
    if (c.kind == Kind::Switch) {
        const bool lit = s.on(c.handle), narrow = w < 130;
        const float lx = x + w - (narrow ? 20.0f : 26.0f), mid = y + h / 2;
        const int left = int(x) + 10, top = int(mid) - (value.height + small.height) / 2;
        g.text(left, top, c.label, white, value);
        g.text(left, top + value.height, narrow ? (lit ? "bent" : "stock") : lit ? "up: bent" : "down: stock", b.dim, small);
        g.rrect(lx - 12, y + 6, 24, h - 12, 5, rgb(44, 44, 48));
        const float lever = lit ? mid - 12 : mid + 12;
        g.line(lx, mid, lx, lever, 4, rgb(190, 190, 198));
        g.disc(lx, lever, 5, rgb(236, 236, 242));
        lamp(g, narrow ? lx - 22 : lx - 24, narrow ? mid - 12 : mid, rgb(255, 60, 50), lit);
        if (pot >= 0) mark(g, lx + (narrow ? 15.0f : 16.0f), pot >= 64 ? mid - 12 : mid + 12);
        return;
    }
    const int top = int(y + h / 2) - (small.height + 24) / 2;
    g.fit(int(x + w / 2), top, c.label, b.dim, small, int(w) - 8);
    if (c.kind == Kind::List) {
        const float py = float(top + small.height + 2), bx = x + 10, bw = w - 20;
        g.rrect(x + 6, py, w - 12, 18, 4, rgb(12, 12, 14));
        g.fit(int(x + w / 2), int(py) + (18 - value.height) / 2, s.text[c.handle], white, value, int(w) - 20);
        g.disc(bx + s.value[c.handle] * bw, py + 20, 2, b.bend);
        if (pot >= 0) mark(g, bx + float(pot) / 127 * bw, py + 20);
        return;
    }
    draw_words(g, s, c, {int(x) + 6, top + small.height + 2, int(w) - 12, 18}, ink, b.bend, white, 4, false, pot);
}

// --- Pages ---

inline void draw_art(Canvas& g, const Theme& t, int top, int bottom) {
    const int w = g.w();
    switch (t.art) {
    case Art::None: return;
    case Art::Band:
        g.fill(0, top, w, bottom - top + 1, t.art_a);
        g.fill(0, top, w, 2, t.art_b);
        return;
    case Art::Dome: {
        const float rise = float(bottom - top - 2), r = (rise * rise + 150.0f * 150.0f) / (2 * rise);
        g.disc(float(w) / 2, float(bottom) - rise + r, r, t.art_a);
        for (int i = 1; i < 4; ++i) g.ring(float(w) / 2, float(bottom) - rise + r, r - float(i) * 9, 1.2f, t.art_b, 0.5f);
        return;
    }
    case Art::Lines:
        for (int i = 0; i < 3; ++i) g.fill(0, top - 2 + i * 4, w, 2, i == 1 ? t.art_b : t.art_a);
        return;
    case Art::Rings:
        for (int i = 0; i < 5; ++i) g.ring(float(w) / 2, float(top + bottom) / 2, 30 + float(i) * 11, 1.4f, i % 2 ? t.art_b : t.art_a, 0.75f - float(i) * 0.13f);
        return;
    case Art::Frame:
        for (int i = 0; i < 3; ++i) {
            const uint32_t c = i == 1 ? t.art_a : t.art_b;
            g.fill(i, i, w - 2 * i, 1, c);
            g.fill(i, g.h() - 1 - i, w - 2 * i, 1, c);
            g.fill(i, i, 1, g.h() - 2 * i, c);
            g.fill(w - 1 - i, i, 1, g.h() - 2 * i, c);
        }
        return;
    }
}

// One bar per parameter, as high as its value; the ones on the row in hand are lit.
inline void draw_bars(Canvas& g, const Shown& s, const Page& pg, const Ink& ink, Area at) {
    const int x = at.x + 10, y = at.y + 3, w = at.w - 20, h = at.h - 7, n = pg.bar_count;
    g.rrect(float(x), float(y), float(w), float(h), 4, mix(ink.lo, black, 0.45f));
    for (int i = 0; i < n; ++i) {
        const int left = x + 4 + i * (w - 8) / n, right = x + 4 + (i + 1) * (w - 8) / n, high = std::max(1, int(std::lround(s.value[pg.bars + i] * float(h - 8))));
        bool lit = false;
        for (const Control& c : pg.row[s.row]) lit |= turns(c) && c.handle == pg.bars + i;
        g.fill(left + 2, y + h - 4 - high, right - left - 4, high, ink.pick, lit ? 1.0f : 0.5f);
    }
}

struct Panel {
    const sample_companion_host_t* host;
    int page = 0, row = 0, dip = 0;
    int asked = -1, asked_from = -1; // a program asked for, until the host's copy moves
    int owed = 0, owed_key[2] {-1, -1}; // presses a fast wheel left to make, of the keys back and on
    std::chrono::steady_clock::time_point pressed {};
    int asks = 0; // how often a file list's lines were read again since its last press; 0: no need to
    uint32_t said = 0; // what they said at the press
    std::chrono::steady_clock::time_point listed {};
    bool drawn = false;
    Shown shown;
};

inline const Ink& ink_of(const Theme& t, Side side) { return side == Side::Face || side == Side::Dips ? t.face : t.dark; }

// One line at the top: every page's name where they fit, else the name in hand and a dot for each page.
inline void draw_tabs(Canvas& g, const Spec& spec, const Shown& s, int page) {
    const Page& pg = spec.pages[page];
    const Ink& ink = ink_of(*spec.theme, pg.side);
    const bool board = pg.side == Side::Board;
    const uint32_t soft = board ? spec.theme->board.dim : ink.soft, pick = board ? spec.theme->board.bend : ink.pick, on = board ? white : ink.on_pick;
    int total = 0;
    for (int i = 0; i < spec.page_count; ++i) total += g.width(spec.pages[i].tab, small);
    const int spare = g.w() - 8 - total, ty = 2 + (14 - small.height) / 2;
    if (spare >= spec.page_count * 10) {
        int x = 4;
        for (int i = 0; i < spec.page_count; ++i) {
            const int cw = g.width(spec.pages[i].tab, small) + spare / spec.page_count;
            if (i == page) g.rrect(float(x + 1), 2, float(cw - 2), 14, 7, pick);
            g.centre(x + cw / 2, ty, spec.pages[i].tab, i == page ? on : soft, small);
            x += cw;
        }
        return;
    }
    const int pw = g.width(pg.tab, small) + 18;
    g.rrect(6, 2, float(pw), 14, 7, pick);
    g.centre(6 + pw / 2, ty, pg.tab, on, small);
    if (pg.push >= 0 && !pg.programs) { // the module this page is for, and that Push switches it
        const bool lit = s.on(pg.push);
        lamp(g, float(pw + 18), 9, spec.theme->led, lit);
        const char* name = ""; // said too, when it is not simply the page's own switch
        for (int r = 0; r < pg.rows; ++r)
            for (const Control& c : pg.row[r]) if (c.kind == Kind::Switch && c.handle == pg.push && !std::strstr(c.label, "ON")) name = c.label;
        char word[48];
        std::snprintf(word, sizeof(word), "%s%s%s", name, name[0] ? " " : "", lit ? "ON" : "OFF");
        g.text(pw + 28, ty, word, lit ? ink.text : soft, small);
    }
    if (spec.page_count > 24) { // too many for dots
        char place[16];
        std::snprintf(place, sizeof(place), "%d / %d", page + 1, spec.page_count);
        g.text(g.w() - 8 - g.width(place, small), ty, place, soft, small);
        return;
    }
    const float pitch = std::min(11.0f, float(g.w() - pw - (pg.push >= 0 && !pg.programs ? 84 : 36)) / float(std::max(1, spec.page_count - 1)));
    for (int i = 0; i < spec.page_count; ++i)
        g.disc(float(g.w() - 12) - float(spec.page_count - 1 - i) * pitch, 9, i == page ? 3.2f : 2.0f, i == page ? pick : soft);
}

inline void draw_strip_line(Canvas& g, const Spec& spec, const Shown& s, int page) {
    const Page& pg = spec.pages[page];
    const Ink& ink = ink_of(*spec.theme, pg.side);
    const bool board = pg.side == Side::Board;
    const int pw = g.width(pg.tab, small) + 16, ty = 2 + (14 - small.height) / 2;
    g.rrect(6, 2, float(pw), 14, 7, board ? spec.theme->board.bend : ink.pick);
    g.centre(6 + pw / 2, ty, pg.tab, board ? white : ink.on_pick, small);
    int x = g.w() - 8;
    for (const Status& st : {spec.status[1], spec.status[0]}) {
        if (st.word >= 0) {
            x -= g.width(s.text[st.word], small);
            g.text(x, ty, s.text[st.word], board ? white : ink.text, small);
            x -= 9;
        }
        if (st.led >= 0) { lamp(g, float(x - 3), 9, spec.theme->led, s.on(st.led) != st.lit_off); x -= 16; }
    }
}

inline void draw_dips(Canvas& g, const Spec& spec, const Shown& s, int top, bool compact) {
    const Ink& ink = spec.theme->face;
    constexpr uint32_t red = rgb(204, 52, 46), red_hi = rgb(226, 82, 72), slot = rgb(110, 22, 22), focus = rgb(255, 170, 40);
    const int w = g.w(), h = g.h() - top, margin = 8, gap = 10, bank = (w - 2 * margin - gap) / 2;
    int banks = 1;
    for (int i = 8; i < 16; ++i) if (spec.dips[i].handle >= 0) banks = 2;
    const bool legends = !compact && h >= 170;
    const float pitch = float(bank) / 8;
    const int legend_bottom = top + 60, block = legends ? top + 64 : top + 6, bh = 48;
    for (int b = 0; b < banks; ++b) {
        const int bx = banks == 1 ? (w - bank) / 2 : margin + b * (bank + gap);
        g.rrect(float(bx) + 1, float(block) + 2, float(bank), float(bh), 5, black, 0.35f);
        g.rrect(float(bx), float(block), float(bank), float(bh), 5, red);
        g.rrect(float(bx), float(block), float(bank), float(bh), 5, red_hi, 0.8f, 1);
        for (int i = 0; i < 8; ++i) {
            const int n = b * 8 + i;
            if (spec.dips[n].handle < 0) continue;
            const float sx = float(bx) + pitch * float(i) + 2.5f, sw = pitch - 5, sy = float(block + 6), sh = float(bh - 12);
            g.rrect(sx, sy, sw, sh, 2, slot);
            const float ky = s.on(spec.dips[n].handle) ? sy + sh / 2 : sy + 1; // off is up, as on the pedal
            g.rrect(sx + 1, ky, sw - 2, sh / 2 - 1, 1.5f, rgb(248, 244, 240));
            for (int l = 0; l < 3; ++l) g.fill(int(sx + 3), int(ky) + 4 + l * 3, int(sw - 6), 1, rgb(200, 196, 196));
            if (n == s.dip) g.rrect(sx - 2.5f, sy - 3, sw + 5, sh + 6, 3, focus, 1, 1.8f);
            if (legends) g.text_up(int(sx + sw / 2) - small.height / 2, legend_bottom, spec.dips[n].legend, n == s.dip ? ink.text : ink.soft, small);
        }
        g.centre(bx + bank / 2, block + bh + 3, spec.banks[b], ink.soft, label);
    }
    const Dip& d = spec.dips[s.dip];
    char head[64];
    std::snprintf(head, sizeof(head), "%s:  %s", d.legend, s.on(d.handle) ? d.on : d.off);
    const int ny = block + bh + 4 + label.height + (legends ? 8 : 0);
    g.centre(w / 2, ny, head, ink.text, value);
    if (ny + value.height + small.height <= g.h()) g.fit(w / 2, ny + value.height, d.note, ink.soft, small, w - 8);
}

// The plug-in's file list: the path on top, then its lines. The one in hand is lit; with the path in hand, Push goes up.
inline void draw_files(Canvas& g, const Shown& s, const Page& pg, const Ink& ink, Area at) {
    const Files& f = *pg.files;
    const int x = at.x + 6, w = at.w - 12, hand = f.middle >= 0 ? f.middle : s.dip, head = small.height + 2;
    g.rrect(float(x), float(at.y + 2), float(w), float(at.h - 4), 5, mix(ink.lo, black, 0.82f));
    const bool up = f.middle < 0 && s.dip == up_line;
    if (up) g.rrect(float(x + 2), float(at.y + 3), float(w - 4), float(head), 3, ink.pick);
    const uint32_t name = rgb(240, 240, 236), dim = rgb(168, 168, 164);
    const char* place = f.path >= 0 && s.text[f.path][0] ? s.text[f.path] : "FILES";
    g.text(x + 8, at.y + 4, place, up ? ink.on_pick : name, small);
    const char* hint = f.middle >= 0 ? "Shift + wheel: folder up" : up ? "Push: folder up" : "";
    if (g.width(place, small) + g.width(hint, small) < w - 26) g.text(x + w - 8 - g.width(hint, small), at.y + 4, hint, up ? ink.on_pick : dim, small);
    const int top = at.y + 3 + head, room = at.h - 6 - head;
    int from = 0, lines = std::min(f.count, room / (small.height + 1)); // the strip shows the lines round the one in hand
    if (lines < 1) return;
    if (lines < f.count) from = std::clamp(hand - lines / 2, 0, f.count - lines);
    for (int i = 0; i < lines; ++i) {
        const int y0 = top + i * room / lines, h = (i + 1) * room / lines - i * room / lines, n = from + i;
        const char* text = s.text[f.line + n];
        const bool lit = n == hand;
        if (lit) g.rrect(float(x + 2), float(y0), float(w - 4), float(h - 1), 3, ink.pick);
        char cut[32];
        std::snprintf(cut, sizeof(cut), "%s", text);
        for (size_t len = std::strlen(cut); len > 2 && g.width(cut, small) > w - 20; --len) cut[len - 1] = 0, cut[len - 2] = '.';
        g.text(x + 10, y0 + (h - small.height) / 2, cut, lit ? ink.on_pick : name, small);
    }
}
inline void draw_steps(Canvas& g, const Shown& s, const Theme& t, const Page& pg, const Ink& ink, Area at) {
    const Steps& p = *pg.steps;
    const int rows = (p.count + 7) / 8, pitch = (at.w - 12) / 8;
    const int high = std::min(at.h / std::max(1, rows), 40), top = at.y + (at.h - rows * high) / 2;
    for (int i = 0; i < p.count; ++i) {
        const float x = float(at.x + 6 + i % 8 * pitch + 2), y = float(top + i / 8 * high + 3), w = float(pitch - 4), h = float(high - 6);
        const bool on = s.on(p.at(i));
        if (on) g.rrect(x, y, w, h, 4, t.led);
        else g.rrect(x, y, w, h, 4, mix(ink.lo, black, i / 4 % 2 ? 0.28f : 0.5f));
        char n[8];
        std::snprintf(n, sizeof(n), "%d", i + 1);
        g.centre(int(x + w / 2), int(y + (h - float(small.height)) / 2), n, on ? (((t.led >> 8) & 255) > 120 ? black : white) : rgb(190, 190, 186), small);
        if (i == s.dip) g.rrect(x - 2, y - 2, w + 4, h + 4, 5, ink.pick, 1, 2);
    }
}
// An envelope from its four knobs, attack, decay, sustain and release: as far along as each knob is turned.
inline void draw_env(Canvas& g, const Shown& s, const Ink& ink, int a, int d, int sustain, int r, Area at) {
    const int x = at.x + 10, y = at.y + 3, w = at.w - 20, h = at.h - 7;
    g.rrect(float(x), float(y), float(w), float(h), 5, mix(ink.lo, black, 0.6f));
    g.rrect(float(x), float(y), float(w), float(h), 5, ink.soft, 0.5f, 1);
    const float part = float(w - 16) / 4, top = float(y + 7), base = float(y + h - 6), level = base - s.value[sustain] * (base - top);
    float px[5] {float(x + 8)}, py[5] {base, top, level, level, base};
    px[1] = px[0] + 2 + s.value[a] * part, px[2] = px[1] + 2 + s.value[d] * part, px[3] = float(x + w - 8) - 2 - s.value[r] * part - 2, px[4] = px[3] + 2 + s.value[r] * part;
    for (int i = 0; i < 4; ++i) {
        const int from = int(px[i]), to = std::max(from + 1, int(px[i + 1]));
        for (int xx = from; xx < to; ++xx) {
            const int yy = int(py[i] + (py[i + 1] - py[i]) * float(xx - from) / float(to - from));
            g.fill(xx, yy, 1, int(base) - yy, ink.pick, 0.25f);
        }
        g.line(px[i], py[i], px[i + 1], py[i + 1], 2, ink.pick);
    }
    for (int i = 1; i < 4; ++i) g.disc(px[i], py[i], 2.8f, white);
}
// The plug-in's sound: its name and its place in the list, with arrows, as the wheel picks it.
inline void draw_sound(Canvas& g, const Shown& s, const Ink& ink, Area at) {
    const int x = at.x + 8, y = at.y + 3, w = at.w - 16, h = at.h - 6, cx = at.x + at.w / 2, mid = y + h / 2;
    const uint32_t name = rgb(246, 246, 242), dim = rgb(170, 170, 166);
    g.rrect(float(x), float(y), float(w), float(h), 6, mix(ink.lo, black, 0.6f));
    g.rrect(float(x), float(y), float(w), float(h), 6, ink.pick, 0.9f, 1.4f);
    for (int i = 0; i < 7; ++i) for (int side : {-1, 1}) g.fill(cx + side * (w / 2 - 12) - side * i - (side > 0 ? 0 : 1) + side * 3, mid - i, 1, 2 * i + 1, ink.pick);
    char place[40];
    std::snprintf(place, sizeof(place), "SOUND  %d / %d", s.program + 1, s.programs);
    const int top = mid - (value.height + small.height) / 2;
    g.fit(cx, top, s.program_name[0] ? s.program_name : "-", name, value, w - 50);
    g.centre(cx, top + value.height, s.program >= 0 ? place : "SOUND", dim, small);
}

inline void draw_page(const Spec& spec, const Shown& s, const sample_screen_frame_t& f) {
    Canvas g {f};
    const Theme& t = *spec.theme;
    const Page& pg = spec.pages[s.page];
    const Ink& ink = ink_of(t, pg.side);
    const int top = 18, w = g.w(), avail = g.h() - top;
    int total = pg.banner_height;
    for (int r = 0; r < pg.rows; ++r) total += pg.height[r];
    const bool dips = pg.side == Side::Dips;
    const bool compact = f.area == SAMPLE_SCREEN_STRIP || avail < (dips ? 170 : total - 20);
    if (pg.side == Side::Board) {
        g.gradient(0, 0, w, g.h(), t.board.hi, t.board.lo);
        for (int x = 8; x < w; x += 14) { g.disc(float(x), float(g.h()) - 1.5f, 1.2f, t.board.copper); }
    } else g.gradient(0, 0, w, g.h(), ink.hi, ink.lo);
    int y[6] {};
    if (compact) {
        const int natural = dips ? 0 : std::min(avail - 4, std::max(pg.height[s.row], 84));
        y[s.row] = top + (avail - natural) / 2;
        y[s.row + 1] = y[s.row] + natural;
    } else if (!dips) {
        int sum = pg.banner_height;
        for (int r = 0; r < pg.rows; ++r) { y[r] = top + sum * avail / total; sum += pg.height[r]; }
        y[pg.rows] = g.h() - (pg.side == Side::Board ? 4 : 1);
        if (pg.side == Side::Face) draw_art(g, t, y[pg.rows - 1], g.h() - 1);
        if (pg.backdrop) pg.backdrop(g, s, y, pg.rows);
        if (pg.bar_count) draw_bars(g, s, pg, ink, {0, top, w, y[0] - top});
        if (pg.banner) pg.banner(g, s, {0, top, w, y[0] - top});
    }
    if (compact) draw_strip_line(g, spec, s, s.page);
    else draw_tabs(g, spec, s, s.page);
    if (dips) { draw_dips(g, spec, s, top, compact); return; }
    if ((pg.files || pg.steps) && !compact) { // in the strip only K1-K3 are the panel's: it shows their row
        const Area at {0, top, w, y[0] - top};
        if (pg.files) draw_files(g, s, pg, ink, at);
        else draw_steps(g, s, t, pg, ink, at);
    }
    for (int r = 0; r < pg.rows; ++r) {
        if (compact && r != s.row) continue;
        const bool focused = r == s.row;
        if (focused && !compact && pg.rows > 1 && pg.side != Side::Board) g.rrect(0, float(y[r] + 3), 3, float(y[r + 1] - y[r] - 6), 1.5f, ink.pick);
        for (int c = 0; c < 3; ++c) {
            const Control& ctl = pg.row[r][c];
            const int pot = focused && turns(ctl) && s.pots[c] >= 0 && !s.live[c] ? s.pots[c] : -1;
            Area at {c * w / 3, y[r], (c + 1) * w / 3 - c * w / 3, y[r + 1] - y[r]};
            if (pg.side == Side::Board) {
                if (c == 1 && pg.row[r][2].kind == Kind::None) at.w = w - at.x; // the bend card takes the rest of its row
                draw_bent(g, s, t, ctl, at, focused, pot);
            } else {
                // A list whose text is too long for its column takes an empty one beside it.
                if (ctl.kind == Kind::List && c < 2 && pg.row[r][c + 1].kind == Kind::None && g.width(s.text[ctl.handle], small) > at.w - 24) at.w += w / 3;
                at.x += 4;
                at.w -= 6;
                draw_control(g, s, t, ctl, ink, at, focused, pot);
            }
        }
    }
}

// --- The companion's calls ---

template <const Spec& spec> struct Companion {
    static Panel& self(void* p) { return *static_cast<Panel*>(p); }
    static void* create(const sample_companion_host_t* host) {
        static_assert(spec.params <= most_params);
        if (!host || host->abi < 1 || int(host->param_count) < spec.params || !host->param || !host->set) return nullptr;
        void* memory = std::malloc(sizeof(Panel));
        if (!memory) return nullptr;
        auto* p = new (memory) Panel {};
        p->host = host;
        return p;
    }
    static void destroy(void* p) { std::free(p); }

    static int program(Panel& p, sample_companion_program_t& now) {
        now = {};
        now.current = -1;
        if (p.host->program) p.host->program(p.host->host, &now);
        if (p.asked >= 0 && now.current != p.asked_from) p.asked = -1;
        return p.asked >= 0 ? p.asked : now.current;
    }
    static bool draw(void* me, const sample_screen_frame_t* f) {
        auto& p = self(me);
        if (p.owed) press_owed(p);
        static Shown now; // one thread calls (sample_companion.h)
        std::memset(static_cast<void*>(&now), 0, sizeof(now));
        for (int i = 0; i < spec.params; ++i) {
            sample_companion_param_t v {};
            if (!p.host->param(p.host->host, uint32_t(i), &v)) continue;
            now.value[i] = v.value;
            std::snprintf(now.text[i], sizeof(now.text[i]), "%s", v.text);
        }
        sample_companion_program_t prog;
        now.program = program(p, prog);
        now.programs = int(prog.count);
        std::snprintf(now.program_name, sizeof(now.program_name), "%s", prog.name);
        if (p.asks) read_again(p, now);
        now.page = p.page, now.row = p.row, now.dip = p.dip;
        for (int k = 0; k < 3; ++k) { now.pots[k] = f->pots[k]; now.live[k] = f->pots_live[k]; }
        now.width = f->width, now.height = f->height, now.area = f->area;
        if (p.drawn && !f->redraw_all && !std::memcmp(&now, &p.shown, sizeof(now))) return false;
        std::memcpy(static_cast<void*>(&p.shown), &now, sizeof(now));
        p.drawn = true;
        draw_page(spec, now, *f);
        return true;
    }
    static void flip(Panel& p, int handle) {
        sample_companion_param_t v {};
        if (handle >= 0 && p.host->param(p.host->host, uint32_t(handle), &v)) p.host->set(p.host->host, uint32_t(handle), v.value >= 0.5f ? 0.0f : 1.0f);
    }
    // A key is pressed by a flip, and two flips before the plug-in looks are none: presses go out one at a time.
    static void press_owed(Panel& p) {
        const auto now = std::chrono::steady_clock::now();
        if (now - p.pressed >= std::chrono::milliseconds(60)) {
            flip(p, p.owed_key[p.owed > 0]);
            p.owed += p.owed > 0 ? -1 : 1;
            p.pressed = now;
        }
        if (p.owed && p.host->redraw) p.host->redraw(p.host->host);
    }
    // A host reads a parameter's text again when its value moves, and a list that says something new need not move any. So
    // after a press the lines, which only show, are moved by hand until what they say has changed, or for four seconds.
    static uint32_t lines_of(const Files& f, const Shown& s) {
        uint32_t sum = 2166136261u;
        auto add = [&](int h) { if (h >= 0) for (const char* c = s.text[h]; ; ++c) { sum = (sum ^ uint8_t(*c)) * 16777619u; if (!*c) break; } };
        for (int i = 0; i < f.count; ++i) add(f.line + i);
        add(f.path);
        return sum;
    }
    static void list_changes(Panel& p, const Files& f) {
        p.asks = 1, p.said = lines_of(f, p.shown), p.listed = std::chrono::steady_clock::now();
        if (p.host->redraw) p.host->redraw(p.host->host);
    }
    static void read_again(Panel& p, const Shown& now) {
        static constexpr int after[] {0, 120, 350, 800, 1800, 4000};
        const Files* f = spec.pages[p.page].files;
        if (!f) { p.asks = 0; return; }
        if (std::chrono::steady_clock::now() - p.listed >= std::chrono::milliseconds(after[p.asks])) {
            const bool changed = lines_of(*f, now) != p.said;
            for (int i = 0; i < f->count; ++i) flip(p, f->line + i);
            flip(p, f->path);
            p.asks = changed || p.asks == 5 ? 0 : p.asks + 1; // once more after the first change: a list comes line by line
        }
        if (p.asks && p.host->redraw) p.host->redraw(p.host->host);
    }
    static void owe(Panel& p, const Files& f, int by) {
        p.owed = std::clamp(p.owed + by, -12, 12);
        p.owed_key[0] = f.back >= 0 || f.middle < 0 ? f.back : f.key + f.middle - 1; // no key for it: the line above's own
        p.owed_key[1] = f.on >= 0 || f.middle < 0 ? f.on : f.key + f.middle + 1;
        press_owed(p);
        list_changes(p, f);
    }
    static void turn_page(Panel& p, int by) {
        p.page = std::clamp(p.page + by, 0, spec.page_count - 1);
        p.owed = 0;
        const Page& pg = spec.pages[p.page];
        if (pg.rows) p.row = std::min(p.row, pg.rows - 1); // DIPS keeps the row
        if (pg.files) p.dip = std::clamp(p.dip, 0, pg.files->count - 1);
        else if (pg.steps) p.dip = std::clamp(p.dip, 0, pg.steps->count - 1);
        else if (pg.side == Side::Dips) { p.dip = std::clamp(p.dip, 0, 15); if (spec.dips[p.dip].handle < 0) p.dip = step_dip(spec.dips, 0, 1); }
    }
    static void turn_section(Panel& p, int by) {
        auto joined = [](int page) { return same_section(spec.pages[page - 1].tab, spec.pages[page].tab); }; // to the page before it
        int to = p.page;
        for (; by > 0; --by) {
            int next = to + 1;
            while (next < spec.page_count && joined(next)) ++next;
            if (next < spec.page_count) to = next;
        }
        for (; by < 0; ++by) { // this section's first page, then the one before's
            to = std::max(0, to - 1);
            while (to > 0 && joined(to)) --to;
        }
        turn_page(p, to - p.page);
    }
    static void wheel_files(Panel& p, const Files& f, int by, bool up) {
        if (up) { if (by < 0) { flip(p, f.up); list_changes(p, f); } return; }
        if (f.middle >= 0) { owe(p, f, by); return; }
        for (; by; by += by > 0 ? -1 : 1) {
            p.dip += by > 0 ? 1 : -1;
            if (p.dip >= f.count) { p.dip = 0; owe(p, f, 1); }
            else if (p.dip < up_line) { p.dip = f.count - 1; owe(p, f, -1); }
        }
    }
    static void push_files(Panel& p, const Files& f) {
        list_changes(p, f);
        if (f.middle >= 0) { flip(p, f.load >= 0 ? f.load : f.key + f.middle); return; }
        if (p.dip == up_line) { flip(p, f.up); p.dip = 0; return; }
        flip(p, f.key + p.dip);
        if (p.shown.text[f.line + p.dip][0] == '>') p.dip = 0; // a folder: its first line next
    }
    static bool input(void* me, const sample_screen_input_t* in) {
        auto& p = self(me);
        const Page& pg = spec.pages[p.page];
        switch (in->kind) {
        case SAMPLE_SCREEN_STEP: turn_page(p, in->value > 0 ? 1 : -1); return true;
        case SAMPLE_SCREEN_WHEEL: // Shift + Minus / Plus never comes: the host's undo and redo (Melodee)
            if (pg.files && (pg.files->middle >= 0 || !in->shift)) wheel_files(p, *pg.files, in->value, in->shift);
            else if (in->shift && spec.jump == by_section) turn_section(p, in->value);
            else if (in->shift && spec.jump > 1) turn_page(p, in->value * spec.jump);
            else if (pg.programs) {
                sample_companion_program_t now;
                const int at = program(p, now), next = std::clamp(at + in->value * (in->shift ? 10 : 1), 0, std::max(0, int(now.count) - 1));
                if (p.host->select_program && next != at) {
                    p.asked = next, p.asked_from = now.current;
                    p.host->select_program(p.host->host, next);
                }
            } else if (pg.steps) p.dip = std::clamp(p.dip + in->value, 0, pg.steps->count - 1);
            else if (pg.side == Side::Dips) p.dip = step_dip(spec.dips, p.dip, in->value);
            else p.row = std::clamp(p.row + in->value, 0, pg.rows - 1);
            return true;
        case SAMPLE_SCREEN_PUSH:
            if (pg.files) { push_files(p, *pg.files); return true; }
            if (pg.steps) { flip(p, pg.steps->at(p.dip)); return true; }
            if (pg.side != Side::Dips && pg.push < 0 && spec.push < 0) { // no main switch: the first one in the row
                if (pg.rows) for (const Control& c : pg.row[p.row]) if (c.kind == Kind::Switch || c.kind == Kind::Foot) { flip(p, c.handle); break; }
            } else flip(p, pg.side == Side::Dips ? spec.dips[p.dip].handle : pg.push >= 0 ? pg.push : spec.push);
            return true;
        default: return false;
        }
    }
    static void controls(void* me, uint32_t handles[3]) {
        const auto& p = self(me);
        const Page& pg = spec.pages[p.page];
        for (int k = 0; k < 3; ++k) {
            const Control* c = pg.rows ? &pg.row[p.row][k] : nullptr;
            handles[k] = c && turns(*c) ? uint32_t(c->handle) : SAMPLE_SCREEN_NO_CONTROL;
        }
    }
    static constexpr sample_companion_t table {SAMPLE_COMPANION_ABI, sizeof(sample_companion_t), create, destroy, draw, input, controls, nullptr};
};

// For tools/describe.cpp: which parameters the panel shows, and where.
inline void describe(const Spec& spec) {
    std::printf("-2\t%d\tparameters\n", spec.params);
    for (int i = 0; i < spec.page_count; ++i) {
        const Page& pg = spec.pages[i];
        if (pg.side == Side::Dips) { for (int d = 0; d < 16; ++d) if (spec.dips[d].handle >= 0) std::printf("%d\t%s\t%s\n", spec.dips[d].handle, pg.tab, spec.dips[d].legend); continue; }
        if (pg.steps) for (int d = 0; d < pg.steps->count; ++d) std::printf("%d\t%s\tStep %d\n", pg.steps->at(d), pg.tab, d + 1);
        if (pg.files) {
            const Files& f = *pg.files;
            for (int d = 0; d < f.count; ++d) {
                if (f.line != f.key) std::printf("%d\t%s\tLine %d\n", f.line + d, pg.tab, d + 1); // some press the line itself
                std::printf("%d\t%s\tKey %d\n", f.key + d, pg.tab, d + 1);
            }
            const int more[] {f.path, f.up, f.back, f.on, f.load};
            for (int h : more) if (h >= 0) std::printf("%d\t%s\tFiles\n", h, pg.tab);
        }
        int total = pg.banner_height;
        for (int r = 0; r < pg.rows; ++r) total += pg.height[r];
        if (total > 220) std::printf("-1\t%s\tHeight\t%d\n", pg.tab, total); // draw_page() would show it as the strip on the MPC
        for (int r = 0; r < pg.rows; ++r)
            for (const Control& c : pg.row[r])
                if (turns(c)) {
                    std::printf("%d\t%s\t%s", c.handle, pg.tab, c.label);
                    if (c.kind == Kind::Choice) std::printf("\t%d", c.options[2] ? 3 : 2);
                    std::printf("\n");
                }
        if (pg.push >= 0) std::printf("%d\t%s\tPush\n", pg.push, pg.tab);
    }
}

} // namespace kit

#define KIT_PANEL(spec)                                                                                                        \
    extern "C" __attribute__((visibility("default"))) const sample_companion_t* sample_companion_entry(uint32_t host_abi) { \
        return host_abi >= 1 ? &kit::Companion<spec>::table : nullptr;                                                         \
    }                                                                                                                          \
    void kit_describe() { kit::describe(spec); }

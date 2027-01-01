// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
// Drives one panel with random inputs, values, long texts and every kind of size, with guards round the picture.
// Built with the address and undefined-behaviour sanitizers (make test).
//
//   stress PARAMETER_COUNT DRAWS
#include <sample_companion.h>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

extern "C" const sample_companion_t* sample_companion_entry(uint32_t);

namespace {

uint32_t count;
float values[512];
int program_now = 0, texts = 0;
uint32_t seed = 1;
uint32_t rnd() { return seed = seed * 1664525u + 1013904223u, seed >> 8; }
void fail(const char* why) { std::printf("FAILED: %s\n", why); std::exit(1); }

bool param(const void*, uint32_t h, sample_companion_param_t* out) {
    if (h >= count) return false;
    *out = {};
    out->value = values[h];
    const char* t[] {"", "0", "+0.0 dB", "WWWWWWWWWWWWWWWWWWWWWWWWWWWWWWW", "\xc3\xbc\x01 50 %"};
    std::snprintf(out->text, sizeof(out->text), "%s", t[(h + uint32_t(texts)) % 5]);
    return true;
}
void set(const void*, uint32_t h, float v) {
    if (h >= count || !(v >= 0 && v <= 1)) fail("set out of range");
    values[h] = v;
}
void program(const void*, sample_companion_program_t* out) {
    *out = {};
    out->current = program_now;
    out->count = 419;
    std::snprintf(out->name, sizeof(out->name), "A patch with a name that goes on and on and on and on");
}
void select_program(const void*, int32_t n) {
    if (n < 0 || n >= 419) fail("program out of range");
    if (rnd() & 1) program_now = n;
}
void redraw(const void*) {}
const void* extension(const void*, const char*) { return nullptr; }

} // namespace

int main(int argc, char** argv) {
    if (argc < 3) return 2;
    count = uint32_t(std::atoi(argv[1]));
    const sample_companion_host_t host {1, sizeof(host), nullptr, count, 0, param, set, program, select_program, redraw, extension};
    const auto* t = sample_companion_entry(1);
    if (!t || sample_companion_entry(0)) fail("entry");
    sample_companion_host_t few = host;
    few.param_count = count - 1;
    if (t->create(&few)) fail("made with too few parameters");
    void* me = t->create(&host);
    if (!me) fail("create");
    constexpr uint32_t guard = 0xDEADBEEF;
    double worst = 0, all = 0;
    const int turns = std::atoi(argv[2]);
    for (int n = 0; n < turns; ++n) {
        sample_screen_frame_t f {};
        const bool melodee = n & 1;
        f.area = rnd() % 3 == 0;
        f.width = melodee ? 320 : 240 + rnd() % 81;
        f.height = melodee ? (f.area ? 144 : 218) : f.area ? 96 + rnd() % 145 : 160 + rnd() % 81;
        f.stride = f.width + rnd() % 9;
        std::vector<uint32_t> pixels(size_t(f.stride) * f.height, guard);
        f.pixels = pixels.data();
        f.redraw_all = 1;
        for (int k = 0; k < 3; ++k) {
            f.pots[k] = int16_t(int(rnd() % 129) - 1);
            f.pots_live[k] = rnd() & 1;
        }
        texts = int(rnd() % 5);
        for (uint32_t i = 0; i < count; ++i)
            if (rnd() % 4 == 0) values[i] = rnd() % 3 == 0 ? float(rnd() & 1) : float(rnd() % 1001) / 1000;
        const auto from = std::chrono::steady_clock::now();
        if (!t->draw(me, &f)) fail("drew nothing");
        const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - from).count();
        worst = ms > worst ? ms : worst;
        all += ms;
        for (uint32_t y = 0; y < f.height; ++y)
            for (uint32_t x = 0; x < f.stride; ++x)
                if ((pixels[size_t(y) * f.stride + x] == guard) != (x >= f.width)) fail("a pixel not drawn, or drawn past the width");
        f.redraw_all = 0;
        const std::vector<float> before(values, values + count);
        if (t->draw(me, &f) && !std::memcmp(before.data(), values, count * sizeof(float))) fail("drew again with nothing changed");
        uint32_t handles[3];
        t->controls(me, handles);
        for (uint32_t h : handles)
            if (h != SAMPLE_SCREEN_NO_CONTROL && h >= count) fail("a control that is not there");
        const uint32_t kinds[] {SAMPLE_SCREEN_WHEEL, SAMPLE_SCREEN_WHEEL, SAMPLE_SCREEN_PUSH, SAMPLE_SCREEN_STEP, SAMPLE_SCREEN_MUTE};
        const sample_screen_input_t in {kinds[rnd() % 5], int(rnd() % 7) - 3, rnd() & 1};
        t->input(me, &in);
    }
    t->destroy(me);
    std::printf("%d draws, average %.2f ms, longest %.2f ms\n", turns, all / turns, worst);
}

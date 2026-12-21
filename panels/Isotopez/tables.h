// SPDX-License-Identifier: MIT
// Copyright (C) 2026 GreasyCratez
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// Isotopez's wavetables, their recipes taken from its iso_tables.h (MIT): the one table a panel shows, made when it is
// drawn.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace tables {

constexpr int count = 513; // every second point of the plug-in's 1025

// ---- helpers ----
constexpr double kPi = 3.14159265358979323846;
inline double clamp1(double x) { return x < -1.0 ? -1.0 : x > 1.0 ? 1.0 : x; }
inline double sgn(double x) { return x < 0.0 ? -1.0 : 1.0; }
inline double cheb(int n, double x) { return std::cos(n * std::acos(clamp1(x))); }
inline double triFold(double x)   // folds anything into -1..1 with straight slopes
{
    double u = std::fmod(x + 1.0, 4.0);
    if (u < 0.0) u += 4.0;
    return u < 2.0 ? u - 1.0 : 3.0 - u;
}
inline double wrap(double x)      // digital overflow: anything past +-1 comes back round the other side
{
    double u = std::fmod(x + 1.0, 2.0);
    if (u < 0.0) u += 2.0;
    return u - 1.0;
}
inline uint32_t hash(uint32_t a)
{
    a ^= a >> 16; a *= 0x7feb352dU; a ^= a >> 15; a *= 0x846ca68bU; a ^= a >> 16;
    return a;
}
inline double rnd(uint32_t seed, uint32_t i) { return (hash(seed * 0x9E3779B9U + i * 0x85EBCA6BU + 1U) & 0xFFFFFF) / 8388607.5 - 1.0; }
inline int code(double x) { return std::clamp((int)std::lround((x + 1.0) * 2047.5), 0, 4095); }
inline double uncode(int c) { return c / 2047.5 - 1.0; }
inline double knots(uint32_t seed, int n, double x)   // smooth random curve through n+1 knots (cosine steps)
{
    const double p = (x + 1.0) * 0.5 * n;
    const int i = std::clamp((int)p, 0, n - 1);
    const double f = p - i, w = 0.5 - 0.5 * std::cos(f * kPi);
    return rnd(seed, (uint32_t)i) * (1.0 - w) + rnd(seed, (uint32_t)i + 1) * w;
}

inline double shape(int b, int t, double x)
{
    const double s = t / 15.0;
    switch (b)
    {
        // ---------------- classic banks 0..F ----------------
        case 0:   // Drive: clean -> heavy tanh
        {
            if (t == 0) return x;
            const double g = 1.0 + 14.0 * std::pow(s, 1.5);
            return std::tanh(g * x);
        }
        case 1:   // Clip: hard clip, harder and harder
            return clamp1((1.0 + 15.0 * s * s) * x);
        case 2:   // Fold: sine folding, more folds each table
            return std::sin(0.5 * kPi * (1.0 + 11.0 * s) * x);
        case 3:   // Tri Fold: straight-line wavefolder
            return triFold((1.0 + 9.0 * s) * x);
        case 4:   // Rectify: towards full wave (octave up), then folded rectifiers
            if (s <= 0.5) { const double a = 2.0 * s; return (1.0 - a) * x + a * std::fabs(x); }
            return std::fabs(std::sin(0.5 * kPi * x * (1.0 + 8.0 * (s - 0.5))));
        case 5:   // Harmonic: Chebyshev T(n) puts a sine onto its n-th harmonic
            return cheb(t + 1, x);
        case 6:   // Odd Stack: odd harmonics piling up, 1/k weights
        {
            double v = 0.0;
            for (int k = 1; k <= 2 * t + 1; k += 2) v += cheb(k, x) / k;
            return v;
        }
        case 7:   // Stairs: 32 steps down to 2
        {
            const double n = std::round(32.0 * std::pow(1.0 / 16.0, s));
            return std::round(x * n * 0.5) / (n * 0.5);
        }
        case 8:   // Tube: asymmetric bias, even harmonics
        {
            const double bias = 0.65 * s, g = 1.5 + 5.0 * s;
            return std::tanh(g * (x + bias)) - std::tanh(g * bias);
        }
        case 9:   // Sine: sin(k pi x), a ring-modulator-like bloom
            return std::sin(kPi * (0.5 + 0.75 * t) * x);
        case 10:  // XOR: the code XORed with a pattern that reaches higher bits each table
        {
            const int m = (int)(hash(1000U + (uint32_t)t) & ((1u << (3 + (t * 9) / 15)) - 1u));
            return uncode(code(x) ^ m);
        }
        case 11:  // Pulse: a comparator whose threshold walks across, soft to razor edges
        {
            const double c = -0.6 + 1.2 * s, sharp = 6.0 + 60.0 * s;
            return std::tanh(sharp * (x - c * 0.25)) * (0.4 + 0.6 * std::fabs(x));
        }
        case 12:  // Ripple: a wobble written on the straight line
            return x + 0.6 * s * std::sin(2.0 * kPi * (4.0 + t) * x);
        case 13:  // Curve: power law, from expanded to crushed
        {
            const double p = std::pow(2.0, 2.5 - 5.0 * s);
            return sgn(x) * std::pow(std::fabs(x), p);
        }
        case 14:  // Drift: smooth random bends, more knots and further from straight each table
            return (1.0 - 0.75 * s) * x + (0.25 + 0.75 * s) * knots(500U + (uint32_t)t, 6 + 2 * t, x);
        case 15:  // Noise: from straight to a scatter of points
            return (1.0 - s) * x + s * (0.6 * knots(900U + (uint32_t)t, 64 + 32 * t, x) + 0.4 * rnd(77U + (uint32_t)t, (uint32_t)code(x)));

        // ---------------- dotted banks 0...F. ----------------
        case 16:  // Wrap: overflow, a sawtooth staircase of wraps
            return wrap((1.0 + 15.0 * s) * x);
        case 17:  // Fold Harm: a sine folder feeding a Chebyshev polynomial
            return cheb(2 + t / 3, std::sin(0.5 * kPi * (1.0 + 3.0 * s) * x));
        case 18:  // Gray: the code turned to Gray code with the top bits only
        {
            const int c = code(x), keep = 4 + (t * 8) / 15;
            const int sh = 12 - keep, q = c >> sh, g = q ^ (q >> 1);
            return uncode(g << sh);
        }
        case 19:  // Ring: x times a cosine of itself
            return x * std::cos(kPi * (1.0 + t) * x);
        case 20:  // Chirp: the sine speeds up towards the edges
            return std::sin(kPi * (1.0 + 1.5 * t) * x * std::fabs(x));
        case 21:  // Reverse: the bit order of the code reversed, blended in
        {
            int c = code(x), r = 0;
            for (int k = 0; k < 12; ++k) if (c & (1 << k)) r |= 1 << (11 - k);
            return (1.0 - s) * std::tanh(2.0 * x) + s * uncode(r);
        }
        case 22:  // Crossover: a dead zone round zero (a dying class B amp)
        {
            const double w = 0.02 + 0.6 * s;
            return sgn(x) * std::max(std::fabs(x) - w, 0.0) / (1.0 - w);
        }
        case 23:  // Spikes: narrow spikes standing on the line
        {
            double v = x;
            for (int k = 0; k < t + 2; ++k)
            {
                const double c = rnd(300U + (uint32_t)t, (uint32_t)k), a = 1.2 * rnd(400U + (uint32_t)t, (uint32_t)k);
                const double d = (x - c) * 40.0;
                v += a * std::exp(-d * d);
            }
            return v;
        }
        case 24:  // Half Wave: one side folded, the other side thinned
            return x > 0.0 ? std::sin(0.5 * kPi * (1.0 + 6.0 * s) * x) : x * (1.0 - 0.9 * s);
        case 25:  // Formant: a windowed sine, the window keeps the edges tame
            return std::sin(kPi * (2.0 + t) * x) * (1.0 - 0.5 * x * x);
        case 26:  // Soft Steps: rounded stairs
        {
            const double n = 3.0 + t, v = (x + 1.0) * 0.5 * n, fl = std::floor(v), f = v - fl;
            const double sh = 8.0, st = 0.5 + 0.5 * std::tanh(sh * (f - 0.5)) / std::tanh(sh * 0.5);
            return (fl + st) / n * 2.0 - 1.0;
        }
        case 27:  // Logistic: the logistic map iterated, order -> chaos
        {
            double u = (x + 1.0) * 0.5;
            const double r = 2.9 + 1.1 * s;
            for (int k = 0; k < 3; ++k) u = r * u * (1.0 - u);
            return 2.0 * u - 1.0 + 0.5 * x;
        }
        case 28:  // Zigzag: straight segments at random heights
        {
            const int n = 3 + t;
            const double p = (x + 1.0) * 0.5 * n;
            const int i = std::clamp((int)p, 0, n - 1);
            const double f = p - i;
            const double a = i == 0 ? -1.0 : rnd(600U + (uint32_t)t, (uint32_t)i);
            const double c = i == n - 1 ? 1.0 : rnd(600U + (uint32_t)t, (uint32_t)i + 1);
            return a + (c - a) * f;
        }
        case 29:  // Cheby Mix: random blends of the first eight harmonics
        {
            double v = cheb(1, x);
            for (int k = 2; k <= 8; ++k) v += rnd(700U + (uint32_t)t, (uint32_t)k) * (0.3 + 0.7 * s) * cheb(k, x) / std::sqrt((double)k);
            return v;
        }
        case 30:  // Bit Mask: the code with more and more bit lines held low
        {
            const int m = 0xFFF & ~(int)(hash(800U + (uint32_t)t) & ((1u << (2 + (t * 8) / 15)) - 1u) & 0x7FF);
            return uncode(code(std::tanh(1.5 * x)) & m);
        }
        default:  // Meltdown: wrap, fold and scatter all at once
        {
            const double a = wrap((1.0 + 6.0 * s) * x) * 0.6 + std::sin(kPi * (1.0 + 2.0 * t) * x) * 0.4;
            return a + 0.3 * s * rnd(1200U + (uint32_t)t, (uint32_t)code(x) >> 2);
        }
    }
}

inline void one(int bank, int table, float* y)
{
    for (int i = 0; i < count; ++i)
    {
        const double v = shape(bank, table, -1.0 + 2.0 * i / (count - 1));
        y[i] = std::isfinite(v) ? (float)v : 0.0f;
    }
    const float centre = y[count / 2];
    float most = 0;
    for (int i = 0; i < count; ++i) { y[i] -= centre; most = std::max(most, std::fabs(y[i])); }
    for (int i = 0; i < count; ++i) y[i] = most < 1e-6f ? -1 + 2 * (float)i / (count - 1) : y[i] / most;
}
// pos: 0..15, between two tables a blend of both (MORPH).
inline void make(int bank, float pos, float* y)
{
    const int first = std::clamp((int)pos, 0, 15);
    one(bank, first, y);
    const float part = pos - (float)first;
    if (part <= 1e-4f || first >= 15) return;
    static float next[count]; // one thread calls (sample_companion.h)
    one(bank, first + 1, next);
    for (int i = 0; i < count; ++i) y[i] += part * (next[i] - y[i]);
}

} // namespace tables

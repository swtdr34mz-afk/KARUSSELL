/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 swtdr34mz (KARUSSELL) */
/* KARUSSELL: a phaser and a flanger on one merry-go-round, each with its own speed. The phaser is a chain of eight
 * all-pass filters with feedback, the flanger a delay from 0.2 to 7 ms; both turn a quarter apart on the two sides. */
#include "FxCore.h"
using namespace fx;

enum { SPA, DPA, PHASER, FEED, SPB, DPB, FLANGER, MIX };
const Spec &fxSpec()
{
    static const Spec s{
        "KARUSSELL", "KARUSSELL", "karussell", "PHASER + FLANGER", 0xffff3fb4u, 3, Lay::L3,
        {{"speeda", "Speed A", 0.02f, 8, 0.31f, Unit::Hz, 0.6f}, {"deptha", "Depth A", 0, 1, 0.7f}, {"phaser", "Phaser", 0, 1, 0.7f}, {"feedback", "Feedback", -1, 1, 0.45f},
         {"speedb", "Speed B", 0.02f, 8, 0.17f, Unit::Hz, 0.6f}, {"depthb", "Depth B", 0, 1, 0.6f}, {"flanger", "Flanger", 0, 1, 0.25f}, {"mix", "Mix", 0, 1, 1}},
        -1, "", {SPA, PHASER, FLANGER, MIX}, {SPA, DPA, PHASER, FEED, SPB, DPB, FLANGER, MIX},
        {{"INIT", {}},
         {"SUNDAY RIDE", {{SPA, 0.12f}, {DPA, 0.8f}, {PHASER, 0.75f}, {FEED, 0.3f}, {FLANGER, 0}}},
         {"JET OVER THE FAIR", {{PHASER, 0}, {SPB, 0.09f}, {DPB, 0.9f}, {FLANGER, 0.95f}, {FEED, 0.7f}}},
         {"TOO MUCH CANDY FLOSS", {{SPA, 3.1f}, {DPA, 0.6f}, {PHASER, 0.9f}, {FEED, 0.6f}, {SPB, 0.9f}, {DPB, 0.5f}, {FLANGER, 0.6f}, {MIX, 0.85f}}}},
        -1, true};
    return s;
}
namespace
{
struct Ride : Engine {
    double sr = 48000, pa = 0, pb = 0; float z[2][8] = {}, fb[2] = {}, fz[2] = {}, a[2] = {}; std::vector<float> b[2]; int w = 0, mask = 0, tick = 0; Smooth s[8]; Biquad dc[2];
    void prepare(double r, int) override { sr = r; int n = 1; while (n < sr * 0.02) n <<= 1; mask = n - 1; for (auto &q : b) q.assign((size_t)n, 0); for (auto &q : s) q.prepare(sr, 40); for (auto &q : dc) q.hp(15, 0.7071, sr); reset(); }
    void reset() override { for (auto &c : z) for (auto &q : c) q = 0; fb[0] = fb[1] = fz[0] = fz[1] = 0; for (auto &q : b) std::fill(q.begin(), q.end(), 0.0f); for (auto &q : s) q.first = true; for (auto &q : dc) q.reset(); pa = pb = 0; w = tick = 0; }
    void process(float *L, float *R, int n, const float *p, const Host &) override
    {
        for (int i = 0; i < n; i++) {
            float v[8]; for (int k = 0; k < 8; k++) v[k] = s[k](p[k]);
            pa += v[SPA] / sr; if (pa >= 1) pa -= 1; pb += v[SPB] / sr; if (pb >= 1) pb -= 1;
            if ((tick++ & 7) == 0) for (int c = 0; c < 2; c++) { const float l = (float)std::sin(6.283185307179586 * (pa + 0.25 * c)), f = 750 * std::exp2(2.2f * v[DPA] * l); const float t = std::tan(PI * std::min(f, (float)sr * 0.4f) / (float)sr); a[c] = (t - 1) / (t + 1); }
            float *io[2] = {L, R}; const float q = v[FEED] * 0.86f;
            for (int c = 0; c < 2; c++) {
                const float x = io[c][i]; float y = x;
                /* the phaser: the chain is mixed half and half, that makes the four notches */
                float h = x + fb[c] * q; h = std::tanh(h * 0.7f) / 0.7f * 0.35f + h * 0.65f; for (float &st : z[c]) { const float o = a[c] * h + st; st = h - a[c] * o; h = o; } fb[c] = clamp(h, -4, 4);
                y = x + v[PHASER] * (0.5f * (x + h) * (1.25f - 0.35f * std::fabs(q)) - x);
                /* the flanger */
                const float l = 0.5f + 0.5f * (float)std::sin(6.283185307179586 * (pb + 0.25 * c)), ms = 0.25f + 6.6f * v[DPB] * l * l; const float pos = (float)(w + mask + 1) - ms * 0.001f * (float)sr; const int j = (int)pos; const float t = pos - (float)j; const auto at = [&](int k) { return b[c][(size_t)((j + k) & mask)]; };
                const float y0 = at(-1), y1 = at(0), y2 = at(1), y3 = at(2), d = (((0.5f * (y3 - y0) + 1.5f * (y1 - y2)) * t + (y0 - 2.5f * y1 + 2 * y2 - 0.5f * y3)) * t + 0.5f * (y2 - y0)) * t + y1;
                b[c][(size_t)w] = y + clamp(d * q * 0.92f * v[FLANGER], -4, 4); y += v[FLANGER] * (0.62f * (y + d) - y) ;
                y = dc[c](y); io[c][i] = v[MIX] < 1e-5f ? x : x + v[MIX] * (y - x);
            }
            w = (w + 1) & mask;
        }
        float pk = 0; for (int i = 0; i < n; i++) pk = std::max(pk, std::fabs(L[i])); m[0] = (float)pa; m[1] = (float)pb; m[2] = pk;
    }
};
} // namespace
std::unique_ptr<Engine> fxMakeEngine() { return std::make_unique<Ride>(); }

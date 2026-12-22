/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 swtdr34mz (KARUSSELL) */
/* The merry-go-round from above: the outer ring turns with the phaser, the inner one with the flanger, in the middle the notches they cut. */
#include "FxCanvas.h"
using juce::Colour;

namespace
{
struct Pic : FxDisplay {
    float pa = 0, pb = 0, a = 0, b = 0, lev = 0, turnA = 0, turnB = 0, da = 0, db = 0, shown = -1, spa = 0, spb = 0; int still = 0;
    float lamp(int i) const override { const float p = (float)i / 28 * 4 - turnA * 1.6f, x = p - std::floor(p); return (0.10f + 0.90f * lev) * (x < 0.5f ? 1.0f - 0.5f * x : 0.06f); }
    bool advance(const fx::View &v) override
    {
        const float x = juce::jlimit(0.0f, 1.0f, (fx::lin2db(v.meter(2)) + 48) / 40); lev += (x - lev) * (x > lev ? 0.6f : 0.08f); pa = v.meter(0); pb = v.meter(1); const auto to = [](float &q, float w) { q += (w - q) * 0.25f; }; to(a, v.value(2)); to(b, v.value(6)); to(da, v.value(1)); to(db, v.value(5)); spa = v.value(0); spb = v.value(4);
        if (lev > 0.01f) { turnA += v.dt * spa; turnB += v.dt * spb; } const float s = lev * 20 + turnA * 3 + turnB * 5 + a * 9 + b * 7 + da * 5 + db * 4 + spa + spb; still = std::abs(s - shown) < 0.003f ? still + 1 : 0; shown = s; return still < 3;
    }
    void draw(const fx::View &, const fx::Layer &layer) override
    {
        layer([this](fx::Canvas &c) {
            juce::ColourGradient g(c.a.withMultipliedBrightness(0.32f), 50, 50, c.a.withMultipliedBrightness(0.06f), 50, 106, true); g.addColour(0.6, c.a.withMultipliedBrightness(0.17f)); c.g.setGradientFill(g); c.g.fillAll();
            for (int i = 0; i < 12; i++) { const float t = ((float)i / 6 + turnA * 0.12f) * fx::PI; juce::Path p; p.addPieSegment(-3, -3, 106, 106, t, t + fx::PI / 12, 0); c.g.setGradientFill({c.a.withAlpha(0.03f), 50, 50, c.a.interpolatedWith(juce::Colours::white, 0.2f).withAlpha(0.26f), 50, 102, true}); c.g.fillPath(p); }
        }, 0);
        const auto ring = [&](float R, int n, float turn, float amt, float dir, float len) {
            layer([&](fx::Canvas &c) { c.g.setColour(c.a.withAlpha(0.35f)); c.g.drawEllipse(50 - R, 50 - R, 2 * R, 2 * R, 0.4f); }, 0.2f);
            layer([&](fx::Canvas &c) { for (int i = 0; i < n; i++) { const float t = dir * turn * 2.2f + (float)i * 2 * fx::PI / (float)n, bob = 1.5f * std::sin(turn * 12 + (float)i * 2.1f), r = R + bob, al = 0.25f + 0.75f * amt; for (int q = 14; q >= 0; q--) { const float u = t - dir * (float)q * len; c.dot(50 + r * std::cos(u), 50 + r * std::sin(u), 2.4f * (1 - (float)q / 15), q ? c.a.withAlpha(al * 0.38f * std::pow(1 - (float)q / 15, 1.5f)) : c.hi.interpolatedWith(juce::Colours::white, 0.3f).withAlpha(al)); } } }, 0.3f + 0.35f * amt); };
        ring(39, 12, turnA, a, 1, 0.026f); ring(24.5f, 8, turnB, b, -1, 0.04f);
        layer([](fx::Canvas &c) { c.dot(50, 50, 17, Colour(0xf00a030b)); }, 0);
        layer([&](fx::Canvas &c) {      /* the response of phaser and flanger together, as it stands this moment */
            juce::Path p; const float fc = 750 * std::exp2(2.2f * da * std::sin(6.2831853f * pa)), l = 0.5f + 0.5f * std::sin(6.2831853f * pb), ms = 0.25f + 6.6f * db * l * l;
            for (int i = 0; i <= 90; i++) { const float q = (float)i / 90, f = 60 * std::pow(180.0f, q), ang = 8 * 2 * std::atan(f / fc), ph = std::sqrt(0.5f + 0.5f * std::cos(ang)), fl = std::sqrt(0.5f + 0.5f * std::cos(6.2831853f * f * ms * 0.001f)); const float g = (1 - a + a * ph) * (1 - b + b * fl); const float y = 56 - 12 * g; i ? p.lineTo(36.5f + 27 * q, y) : p.startNewSubPath(36.5f, y); } c.stroke(p, 0.9f, juce::Colours::white); }, 0.8f);
        layer([&](fx::Canvas &c) { c.text("A  " + juce::String(spa, 2) + " Hz", 50, 41.5f, 4.6f, c.hi, 0.5f); c.text("B  " + juce::String(spb, 2) + " Hz", 50, 62.5f, 4.6f, c.hi, 0.5f); }, 0.35f);
    }
};
} // namespace
std::unique_ptr<FxDisplay> fxMakeDisplay() { return std::make_unique<Pic>(); }

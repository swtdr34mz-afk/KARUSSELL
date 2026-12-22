#include "fxtest.h"
static double clicks(const Buf &b, size_t from = 4800) { fx::Biquad h1, h2; h1.hp(6000, 0.7, 48000); h2.hp(6000, 0.7, 48000); double m = 0; for (size_t i = 0; i < b.size(); i++) { const float y = h2(h1(b[i])); if (i > from) m = std::max(m, (double)std::fabs(y)); } return m; }
enum { SPA, DPA, PHASER, FEED, SPB, DPB, FLANGER, MIX };
void pluginTests()
{
    { auto v = values(); v[PHASER] = v[FLANGER] = 0; auto in = sine(48000, 1, 700, -12), o = run(v, in, 48000); CHECK(std::fabs(rms(o.L, 24000) - rms(in.L, 24000)) < 0.05, "both off is not the original"); }
    for (int k : {PHASER, FLANGER}) { auto v = values(); v[PHASER] = v[FLANGER] = 0; v[(size_t)k] = 1; v[SPA] = v[SPB] = 0.5f; v[FEED] = 0.6f; double lo = 99, hi = -99; auto o = run(v, sine(48000, 5, 900, -18), 48000); for (size_t i = 48000; i + 960 < o.L.size(); i += 960) { const double l = rms(o.L, i, i + 960); lo = std::min(lo, l); hi = std::max(hi, l); } std::printf("  %s: %.0f to %.0f dB, clicks %.4f\n", k == PHASER ? "PHASER" : "FLANGER", lo, hi, clicks(o.L)); CHECK(hi - lo > 12, "no notches"); CHECK(clicks(o.L) < 0.01, "clicks"); }
    for (float f : {-1.0f, 1.0f}) { auto v = values(); for (int k = 0; k < 8; k++) v[(size_t)k] = 1; v[FEED] = f; v[SPA] = 8; v[SPB] = 8; auto o = run(v, drums(48000, 6), 48000); float p = 0; for (float x : o.L) p = std::max(p, std::fabs(x)); std::printf("  everything up, FEEDBACK %+.0f: peak %.2f\n", (double)f, (double)p); CHECK(p < 2.5f, "the ride flies off"); }
}

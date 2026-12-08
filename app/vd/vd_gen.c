/* SPDX-License-Identifier: GPL-3.0-only WITH GPL-3.0-linking-exception
 * VibeMachine's drum pattern generator (Drums.generate / generateIdm /
 * mutate) and its eight styles. Control task only. */
#include "vd.h"
#include <string.h>

/* The templates live with the kit tables. */
extern const uint8_t vd_tpl_packed[][VD_PARTS][8];
extern const uint8_t vd_tpl_counts[8], vd_tpl_first[8];
VD_SMALL static unsigned tpl_code(unsigned style, unsigned t, unsigned part, unsigned s)
{
    unsigned b = vd_tpl_packed[vd_tpl_first[style] + t][part][s >> 1];
    return (s & 1U) ? b >> 4 : b & 15U;
}

static uint32_t seed = 0x2545F491U;
VD_SMALL static uint32_t vd_random(void)
{
    seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5;
    seed += fm1_millis() * 0x9E3779B9U >> 7;
    return seed;
}
VD_SMALL static unsigned rnd(unsigned n) { return n ? vd_random() % n : 0; }
VD_SMALL static int chance(unsigned percent) { return rnd(100) < percent; }

VD_SMALL static void euclid(uint8_t *out, unsigned k, unsigned n, unsigned r)
{
    for (unsigned i = 0; i < n; ++i) out[(i + r) % n] = ((i * k) % n) < k;
}

/* IDM: every part has its own cycle (polymeter), euclidean hits, misplaced
 * accents, ratchets, micro-shifts and snare rolls every two bars. */
VD_SMALL static void generate_idm(vd_pattern *p, unsigned len, unsigned density, unsigned variation)
{
    static const uint8_t cycles[8] = {16, 16, 12, 14, 15, 13, 7, 10};
    p->len = (uint8_t)len;
    memset(p->drum, 0, sizeof p->drum);
    for (unsigned part = 0; part < VD_PARTS; ++part) {
        unsigned n = part < 2 ? 16 : cycles[2 + rnd(6)], k;
        switch (part) {
        case VD_KICK: k = 3 + rnd(3); break;
        case VD_SNARE: k = 2 + rnd(2); break;
        case VD_CLAP: k = rnd(3); break;
        case VD_HATC: { unsigned h = (unsigned)((float)n * (0.35f + (float)density / 100.0f * 0.45f) + 0.5f); k = h > 3 ? h : 3; break; }
        case VD_HATO: k = 1 + rnd(2); break;
        case VD_TOM: k = 1 + rnd(3); break;
        case VD_PERC: k = 2 + rnd(4); break;
        default: k = 2 + rnd(5);
        }
        uint8_t e[16] = {0};
        euclid(e, k < n ? k : n, n, rnd(n));
        if (part == VD_KICK) e[0] = 1;
        if (part == VD_SNARE) {
            memset(e, 0, sizeof e);
            e[4 + (rnd(3) == 0 ? 1 : 0)] = 1;
            e[12 - (rnd(3) == 0 ? 1 : 0)] = 1;
        }
        for (unsigned s = 0; s < len; ++s) {
            if (!e[s % n]) continue;
            unsigned v = VD_HIT;
            if (part == VD_KICK && s % 16 == 0) v = VD_ACCENT;
            else if (chance(12 + variation / 5)) v = VD_ACCENT;
            if ((part == VD_HATC || part == VD_PERC || part == VD_SNARE || part == VD_TOM) && chance(10 + variation / 4))
                v = VD_RATCHET;
            p->drum[part][s] = (uint8_t)v;
        }
    }
    for (unsigned i = 0; i < 2 + variation / 20; ++i) {
        unsigned part = rnd(8), s = rnd(len);
        if (p->drum[part][s] && !(part == VD_KICK && s == 0)) {
            unsigned t = (s + (rnd(2) ? 1 : len - 1)) % len;
            if (!p->drum[part][t]) { p->drum[part][t] = p->drum[part][s]; p->drum[part][s] = 0; }
        }
    }
    for (unsigned bar = 1; bar < len / 16; bar += 2)
        if (chance(60))
            for (unsigned s = 13; s < 16; ++s) p->drum[rnd(2) ? VD_SNARE : VD_PERC][bar * 16 + s] = VD_RATCHET;
}

VD_SMALL static void fill(vd_pattern *p, unsigned off, unsigned style)
{
    if (style == 7) return; /* the drone never fills */
    for (unsigned s = 12; s < 16; ++s) {
        unsigned part = style == 4 ? VD_SNARE : style == 5 ? VD_HATC
            : (style == 0 || style == 6) ? (s % 2 == 0 ? VD_CLAP : VD_TOM)
            : (rnd(2) ? VD_SNARE : VD_TOM);
        p->drum[part][off + s] = (uint8_t)(s == 15 || style == 3 ? VD_RATCHET : VD_HIT);
    }
}

/* FM-1 styles. Templates per bar: KICK SNARE CLAP HATC HATO TOM PERC RIDE;
 * 'X' accent, 'x' hit, 'r' roll, 'o' optional (density), '.' rest. */
/* Templates per bar (KICK SNARE CLAP HATC HATO TOM PERC RIDE): 2 bits per
 * step (0 rest, 1 hit, 2 accent, 3 roll) plus a mask of optional hits. */
static const uint32_t amen_m[3][VD_PARTS] = {
    {0x00A00022U, 0x02044200U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x11111111U},
    {0x00200022U, 0xB2044200U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x11111111U},
    {0x08200022U, 0x42044204U, 0x00000000U, 0x00000000U, 0x00000002U, 0x00000000U, 0x00000000U, 0x11111110U},
};
static const uint16_t amen_o[3][VD_PARTS] = {
    {0x0000U, 0x8000U, 0x2040U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U},
    {0x0000U, 0x0000U, 0x0080U, 0x0000U, 0x0000U, 0x0000U, 0x4000U, 0x0000U},
    {0x0000U, 0x0000U, 0x0404U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U},
};
static const uint32_t gabber_m[2][VD_PARTS] = {
    {0x02020202U, 0x00000000U, 0x01000100U, 0x11111111U, 0x10101010U, 0x00000000U, 0x00000000U, 0x00000002U},
    {0xF2020202U, 0x40000000U, 0x41000100U, 0x11511151U, 0x10101010U, 0x00000000U, 0x00000000U, 0x00000000U},
};
static const uint16_t gabber_o[2][VD_PARTS] = {
    {0x0000U, 0x1010U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0001U, 0x0000U},
    {0x0000U, 0x1010U, 0x0000U, 0x0000U, 0x0000U, 0x0400U, 0x0101U, 0x0000U},
};
static void apply_template(vd_pattern *p, unsigned bar, const uint32_t *m, const uint16_t *o, unsigned density)
{
    static const uint8_t val[4] = {0, VD_HIT, VD_ACCENT, VD_RATCHET};
    for (unsigned part = 0; part < VD_PARTS; ++part)
        for (unsigned s = 0; s < 16; ++s) {
            unsigned v = val[(m[part] >> (2 * s)) & 3U];
            if (((o[part] >> s) & 1U) && chance(density)) v = VD_HIT;
            p->drum[part][bar * 16 + s] = (uint8_t)v;
        }
}
/* IDM drill: polymeter IDM plus 32nd-note bursts and stuttered fills. */
static void generate_drill(vd_pattern *p, unsigned len, unsigned density, unsigned variation)
{
    generate_idm(p, len, density, variation);
    for (unsigned s = 0; s < len; ++s) {
        if (chance(20 + variation / 3)) p->drum[chance(50) ? VD_SNARE : VD_HATC][s] = VD_RATCHET;
        if (chance(8)) p->drum[VD_PERC][s] = VD_RATCHET;
    }
    for (unsigned bar = 0; bar < len / 16; ++bar) {
        unsigned start = bar * 16 + 8 + rnd(5), run = 2 + rnd(4);
        for (unsigned s = start; s < start + run && s < len; ++s) p->drum[VD_SNARE][s] = VD_RATCHET;
    }
}
VD_SMALL void vd_generate(vd_pattern *p, unsigned style, unsigned len, unsigned density, unsigned variation)
{
    if (style >= 8 && style < VD_STYLES) {
        if (len != 16 && len != 32 && len != 64) len = 16;
        memset(p->drum, 0, sizeof p->drum);
        p->len = (uint8_t)len;
        if (style == 10) { generate_drill(p, len, density, variation); return; }
        for (unsigned bar = 0; bar < len / 16; ++bar) {
            if (style == 8) { unsigned t = bar == len / 16 - 1 && len > 16 ? 2 : (bar & 1) ? 1 : (chance(variation) ? rnd(3) : 0); apply_template(p, bar, amen_m[t], amen_o[t], density); }
            else { unsigned t = (bar & 1) || chance(variation / 2) ? 1 : 0; apply_template(p, bar, gabber_m[t], gabber_o[t], density); }
        }
        /* chopped variation: move a few snare and kick hits like a re-sliced break */
        for (unsigned i = 0; style == 8 && i < variation / 15; ++i) {
            unsigned a = rnd(len), b = rnd(len), part = rnd(2);
            uint8_t t = p->drum[part][a]; p->drum[part][a] = p->drum[part][b]; p->drum[part][b] = t;
        }
        return;
    }
    if (style >= VD_STYLES) style = 0;
    if (len != 16 && len != 32 && len != 64) len = 16;
    if (style == 3) { generate_idm(p, len, density, variation); return; }
    unsigned options = vd_tpl_counts[style];
    unsigned base = rnd(options);
    p->len = (uint8_t)len;
    memset(p->drum, 0, sizeof p->drum);
    for (unsigned bar = 0; bar < len / 16; ++bar) {
        int last = bar == len / 16 - 1 && len > 16;
        unsigned t = (bar > 0 && chance(variation)) ? rnd(options) : base;
        for (unsigned part = 0; part < VD_PARTS; ++part) {
            for (unsigned s = 0; s < 16; ++s) {
                unsigned v = tpl_code(style, t, part, s);
                if (v == 4) v = chance(density) ? VD_HIT : 0;
                if (!(part == VD_KICK && s == 0) && chance(variation / 6)) {
                    if (v && part >= VD_HATC) v = 0;
                    else if (!v && (part == VD_HATC || part == VD_PERC || part == VD_SNARE)) v = chance(70) ? VD_HIT : VD_RATCHET;
                }
                p->drum[part][bar * 16 + s] = (uint8_t)v;
            }
        }
        if (last) fill(p, bar * 16, style);
    }
}

VD_SMALL void vd_mutate(vd_pattern *p)
{
    unsigned changes = 3 + rnd(3), len = p->len ? p->len : 16;
    for (unsigned c = 0; c < changes; ++c) {
        unsigned part = 1 + rnd(7), s = rnd(len);
        unsigned cur = p->drum[part][s];
        p->drum[part][s] = (uint8_t)(cur == 0 ? (rnd(4) == 0 ? VD_RATCHET : VD_HIT) : 0);
    }
}

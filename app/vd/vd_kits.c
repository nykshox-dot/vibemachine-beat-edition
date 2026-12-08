/* SPDX-License-Identifier: GPL-3.0-only WITH GPL-3.0-linking-exception
 * VibeMachine drum kits, names and parameter scaling (control task). */
#include "vd.h"
#include <string.h>
/* The FM1 SDK has no libm: small replacements for the control task. */
VD_SMALL static float k_floorf(float x) { int i = (int)x; return (float)(x < (float)i ? i - 1 : i); }
VD_SMALL static float k_log2f(float x)
{
    if (x <= 0) return -126.0f;
    union { float f; uint32_t u; } v = {x};
    int e = (int)((v.u >> 23) & 255U) - 127;
    v.u = (v.u & 0x007fffffU) | 0x3f800000U;   /* mantissa in [1,2) */
    float m = v.f, t = (m - 1.0f) / (m + 1.0f), t2 = t * t;
    /* log2(m) = 2/ln2 * atanh(t) */
    float a = t * (1.0f + t2 * (1.0f / 3.0f + t2 * (1.0f / 5.0f + t2 * (1.0f / 7.0f + t2 * (1.0f / 9.0f)))));
    return (float)e + 2.8853900818f * a;
}
VD_SMALL static float k_exp2f(float x)
{
    if (x < -126.0f) return 0.0f;
    if (x > 126.0f) x = 126.0f;
    int i = (int)k_floorf(x);
    float f = x - (float)i;
    float p = 1.0f + f * (0.69314718f + f * (0.24022651f + f * (0.05550411f + f * (0.00961813f + f * (0.00133336f + f * 0.00015404f)))));
    union { float f; uint32_t u; } v;
    v.u = (uint32_t)(i + 127) << 23;
    return p * v.f;
}
#define logf(x) k_log2f(x)
#define powf(a, b) k_exp2f((b) * k_log2f(a))
#define floorf(x) k_floorf(x)

#include "vd_tables.inc"

VD_SMALL static float preset_value(unsigned part, unsigned preset, unsigned k)
{
    union { uint32_t u; float f; } v;
    v.u = (uint32_t)vd_presets_bf16[part][preset][k] << 16;
    return v.f;
}

const char *const vd_part_names[VD_PARTS] = {"KICK", "SNARE", "CLAP", "HAT C", "HAT O", "TOM", "PERC", "RIDE"};
const char *const vd_part_short[VD_PARTS] = {"KK", "SN", "CP", "HC", "HO", "TM", "PC", "RD"};

VD_SMALL const char *vd_sound_name(unsigned part, unsigned preset)
{ return part < VD_PARTS && preset < VD_NKIT ? vd_sound_names[part][preset] : "?"; }
VD_SMALL const char *vd_kit_name(unsigned kit) { return kit < VD_NKIT ? vd_kit_names[kit] : "MIXTO"; }
VD_SMALL unsigned vd_kit_family(unsigned kit) { return kit < VD_NKIT ? vd_kit_color[kit] : 0; }
/* Styles 8.. exist only on the FM-1: AMEN breaks, GABBER, IDM DRILL. */
static const char *const extra_styles[3] = {"AMEN", "GABBER", "DRILL"};
static const uint8_t extra_style_kit[3] = {22, 21, 23};
static const uint8_t extra_style_swing[3] = {53, 50, 50};
VD_SMALL const char *vd_style_name(unsigned style)
{ return style < 8 ? vd_style_names[style] : style < VD_STYLES ? extra_styles[style - 8] : "?"; }
VD_SMALL unsigned vd_style_swing(unsigned style) { return style < 8 ? vd_style_swing_tab[style] : style < VD_STYLES ? extra_style_swing[style - 8] : 50; }

VD_SMALL int vd_kit_style(void)
{
    for (unsigned i = 1; i < VD_PARTS; ++i) if (vd.kit.preset[i] != vd.kit.preset[0]) return -1;
    return vd.kit.preset[0];
}
VD_SMALL void vd_set_sound(unsigned part, unsigned preset)
{
    if (part >= VD_PARTS || preset >= VD_NKIT) return;
    vd.kit.preset[part] = (uint8_t)preset;
    for (unsigned k = 0; k < VD_NSYN; ++k) vd.kit.p[part][k] = preset_value(part, preset, k);
}
VD_SMALL void vd_set_kit(unsigned kit)
{
    for (unsigned i = 0; i < VD_PARTS; ++i) vd_set_sound(i, kit % VD_NKIT);
}
VD_SMALL void vd_style_kit(unsigned style)
{
    if (style >= VD_STYLES) return;
    for (unsigned i = 0; i < VD_PARTS; ++i) vd_set_sound(i, style < 8 ? vd_style_kit_tab[style][i] : extra_style_kit[style - 8]);
}

/* ---------- the sixteen synthesis parameters (Drums.SYN_*) ---------- */
const char *const vd_syn_names[VD_NSYN] = {"WAVE", "PITCH START", "PITCH END", "PITCH DROP", "TONE LEVEL",
    "TONE DECAY", "RATIO 2", "LEVEL 2", "METAL", "METAL FREQ", "NOISE", "NOISE DECAY", "FILTER",
    "FILTER FREQ", "CLAPS", "DRIVE"};
static const float syn_range[VD_NSYN][3] = {{0, 5, 0}, {20, 8000, 1}, {20, 8000, 1}, {.002f, .3f, 1}, {0, 1, 0},
    {.005f, 3.f, 1}, {0, 6, 0}, {0, 2, 0}, {0, 1, 0}, {100, 1200, 1}, {0, 1, 0}, {.005f, 3.f, 1}, {0, 3, 0},
    {200, 30000, 1}, {0, 4, 0}, {1, 8, 0}};
VD_SMALL float vd_syn_norm(unsigned k, float v)
{
    const float *r = syn_range[k];
    float f = r[2] != 0 ? logf((v > r[0] ? v : r[0]) / r[0]) / logf(r[1] / r[0]) : (v - r[0]) / (r[1] - r[0]);
    return f < 0 ? 0 : f > 1 ? 1 : f;
}
VD_SMALL float vd_syn_denorm(unsigned k, float f)
{
    const float *r = syn_range[k];
    f = f < 0 ? 0 : f > 1 ? 1 : f;
    float v = r[2] != 0 ? r[0] * powf(r[1] / r[0], f) : r[0] + (r[1] - r[0]) * f;
    if (k == 0 || k == 12 || k == 14) v = floorf(v + 0.5f);
    return v;
}
VD_SMALL static void put_int(char *out, int v)
{
    char tmp[12]; unsigned n = 0, neg = v < 0; unsigned u = neg ? (unsigned)-v : (unsigned)v;
    do { tmp[n++] = (char)('0' + u % 10); u /= 10; } while (u);
    if (neg) *out++ = '-';
    while (n) *out++ = tmp[--n];
    *out = 0;
}
VD_SMALL void vd_syn_text(unsigned k, float v, char *out)
{
    static const char *const wave[] = {"SINE", "TRI", "SQUARE", "NES TRI", "NES 25%", "VOX"};
    static const char *const filt[] = {"OFF", "HP", "BP", "LP"};
    int iv = (int)floorf(v + 0.5f);
    if (k == 0) { strcpy(out, wave[iv < 0 ? 0 : iv > 5 ? 5 : iv]); return; }
    if (k == 12) { strcpy(out, filt[iv < 0 ? 0 : iv > 3 ? 3 : iv]); return; }
    if (k == 1 || k == 2 || k == 9 || k == 13) { put_int(out, iv); strcat(out, " HZ"); return; }
    if (k == 3 || k == 5 || k == 11) { put_int(out, (int)floorf(v * 1000 + 0.5f)); strcat(out, " MS"); return; }
    if (k == 14) { put_int(out, iv); return; }
    int c = (int)floorf(v * 100 + 0.5f);
    put_int(out, c / 100); strcat(out, ".");
    char d[4] = {(char)('0' + (c % 100) / 10), (char)('0' + c % 10), 0, 0};
    strcat(out, d);
}

/* ---------- FX rack ---------- */
const char *const vd_fx_names[VD_FX_TYPES] = {"DIST", "DELAY", "REVERB", "CRUSH", "SHUTTER", "PHASER", "GATE",
    "FILTER", "STUTTER", "RING", "FLANGER", "TAPE STOP", "REVERSE", "SCATTER", "ROLL", "FREEZE", "OCT DOWN",
    "SLICER", "BITFLIP", "COMB", "MANGLE", "CHORUS", "AUTO PAN", "PUMP", "TAPE", "WAH", "SQUASH", "PITCH", "FORMANT"};
const char *const vd_fx_short[VD_FX_TYPES] = {"DS", "DL", "RV", "CR", "SH", "PH", "GT", "FL", "ST", "RG",
    "FG", "TS", "RE", "SC", "RO", "FZ", "OC", "SL", "BF", "CB", "MG", "CH", "AP", "PU", "TP", "WA", "SQ", "PT", "FO"};
const char *const vd_fx_pnames[VD_FX_TYPES][4] = {
    {"DRIVE", "TONE", "TYPE", "LEVEL"}, {"TIME", "FEEDBACK", "TONE", "MODE"}, {"SIZE", "DAMP", "WIDTH", "LOW CUT"},
    {"BITS", "RATE", "DRIVE", "SMOOTH"}, {"RHYTHM", "OPEN", "SMOOTH", "DEPTH"}, {"SPEED", "FEEDBACK", "DEPTH", "CENTER"},
    {"PATTERN", "SMOOTH", "DEPTH", "LENGTH"}, {"SWEEP", "RESO", "DRIVE", "WOBBLE"}, {"LENGTH", "DECAY", "PITCH", "GATE"},
    {"FREQ", "DEPTH", "SHAPE", "DRIFT"}, {"SPEED", "DEPTH", "MANUAL", "STEREO"}, {"TIME", "CURVE", "WOBBLE", "DARKEN"},
    {"LENGTH", "DECAY", "TONE", "SWELL"}, {"GRAIN", "REVERSE", "RANGE", "PITCH"}, {"START", "ACCEL", "TONE", "SHORTEST"},
    {"SIZE", "TONE", "DRIFT", "LEVEL"}, {"WINDOW", "DRY", "TONE", "DRIVE"}, {"SLICE", "CHAOS", "REVERSE", "RANGE"},
    {"BITS", "AMOUNT", "RATE", "MODE"}, {"PITCH", "FEEDBACK", "DAMP", "SPREAD"}, {"SLICE", "CHAOS", "GAPS", "STUTTER"},
    {"RATE", "DEPTH", "VOICES", "WIDTH"}, {"RATE", "DEPTH", "SHAPE", "PHASE"}, {"RATE", "DEPTH", "RELEASE", "ATTACK"},
    {"WOW", "FLUTTER", "SATURATE", "TONE"}, {"FREQ", "RESO", "AMOUNT", "MODE"}, {"AMOUNT", "RATIO", "ATTACK", "RELEASE"},
    {"INTERVAL", "DRY", "WINDOW", "DETUNE"}, {"VOWEL", "MOVE", "RESO", "DRIVE"}};
#define RGB(r, g, b) (uint16_t)((((r) >> 3) << 11) | (((g) >> 2) << 5) | ((b) >> 3))
const uint16_t vd_fx_colors[VD_FX_TYPES] = {RGB(255, 59, 31), RGB(255, 159, 28), RGB(61, 123, 255),
    RGB(255, 232, 31), RGB(255, 43, 214), RGB(31, 244, 255), RGB(230, 255, 77), RGB(163, 92, 255),
    RGB(255, 31, 110), RGB(214, 31, 255), RGB(31, 255, 176), RGB(255, 179, 71), RGB(124, 255, 31),
    RGB(240, 240, 240), RGB(255, 90, 160), RGB(120, 200, 255), RGB(200, 120, 255), RGB(255, 210, 120),
    RGB(255, 60, 60), RGB(60, 255, 120), RGB(255, 255, 0), RGB(130, 255, 255), RGB(255, 150, 230),
    RGB(255, 110, 40), RGB(200, 170, 120), RGB(180, 255, 90), RGB(255, 200, 200), RGB(150, 160, 255), RGB(255, 120, 255)};
/* Parameters shown as names: key = type * 4 + parameter, then the choices
 * separated by '|' (a knob is split evenly between them). */
static const struct { uint8_t key; const char *list; } fx_enums[] = {
    {VD_FX_DIST * 4 + 2, "SOFT|HARD|FOLD|BITE"},
    {VD_FX_DELAY * 4, "1/16|1/8|3/16|1/4|3/8|1/2"}, {VD_FX_DELAY * 4 + 3, "MONO|WIDE|PING PONG"},
    {VD_FX_SHUTTER * 4, "1/4|1/8|1/8T|1/16|1/16T|1/32"},
    {VD_FX_GATE * 4, "P1|P2|P3|P4|P5|P6|P7|P8"},
    {VD_FX_STUTTER * 4, "1/4|1/8|1/16|1/32|1/64"}, {VD_FX_REVERSE * 4, "1/4|1/8|1/16|1/32|1/64"},
    {VD_FX_ROLL * 4, "1/4|1/8|1/16|1/32|1/64"},
    {VD_FX_SLICER * 4, "1/8|1/16|1/32"}, {VD_FX_MANGLE * 4, "1/8|1/16|1/32"},
    {VD_FX_BITFLIP * 4 + 3, "XOR|ZERO|SET"}, {VD_FX_CHORUS * 4 + 2, "1|2|3"},
    {VD_FX_AUTOPAN * 4, "1 BAR|1/2|1/4|1/8|1/16|1/32"}, {VD_FX_AUTOPAN * 4 + 2, "SINE|TRIANGLE|SQUARE"},
    {VD_FX_PUMP * 4, "1/2|1/4|1/8|1/16"}, {VD_FX_WAH * 4 + 3, "LFO 1/4|LFO 1/8|LFO 1/16|ENVELOPE"},
    {VD_FX_FORMANT * 4, "A|A-E|E|E-I|I|I-O|O|O-U|U"}, {VD_FX_FORMANT * 4 + 1, "OFF|1 BAR|1/2|1/4|1/8|1/16"},
};
VD_SMALL static void fx_int(char *out, int v, const char *unit)
{
    char tmp[12]; unsigned n = 0, neg = v < 0; unsigned u = neg ? (unsigned)-v : (unsigned)v;
    do { tmp[n++] = (char)('0' + u % 10); u /= 10; } while (u);
    if (neg) *out++ = '-';
    while (n) *out++ = tmp[--n];
    *out = 0;
    strcat(out, unit);
}
VD_SMALL void vd_fx_text(unsigned type, unsigned k, unsigned v, char *out)
{
    unsigned key = type * 4U + k;
    for (unsigned e = 0; e < sizeof fx_enums / sizeof fx_enums[0]; ++e) {
        if (fx_enums[e].key != key) continue;
        const char *l = fx_enums[e].list;
        unsigned n = 1;
        for (const char *c = l; *c; ++c) n += *c == '|';
        unsigned want = v * n / 128U;
        while (want--) { while (*l != '|') ++l; ++l; }
        unsigned len = 0;
        while (l[len] && l[len] != '|') { out[len] = l[len]; ++len; }
        out[len] = 0;
        return;
    }
    switch (key) {
    case VD_FX_CRUSH * 4: fx_int(out, 16 - (int)(v * 14U / 127U), " BIT"); return;
    case VD_FX_FILTER * 4: strcpy(out, v < 60 ? "LOWPASS" : v > 68 ? "HIPASS" : "OPEN"); return;
    case VD_FX_STUTTER * 4 + 2: fx_int(out, ((int)v - 64) * 12 / 64, " ST"); return;
    case VD_FX_SQUASH * 4 + 1: fx_int(out, 1 + (int)(v * 19U / 127U), ":1"); return;
    case VD_FX_PITCH * 4: { int st = (int)((v * 24U + 63U) / 127U) - 12; if (st > 0) *out++ = '+'; fx_int(out, st, " ST"); return; }
    case VD_FX_PITCH * 4 + 3: fx_int(out, ((int)v - 64) * 50 / 64, " CT"); return;
    default: fx_int(out, (int)v, "");
    }
}
/* Sensible starting values for every type (A, B, C, D). */
static const uint8_t fx_type_def[VD_FX_TYPES][4] = {
    {70, 60, 0, 80}, {70, 60, 90, 0}, {80, 50, 90, 20}, {90, 60, 30, 20}, {80, 50, 70, 127},
    {40, 60, 80, 50}, {40, 30, 127, 100}, {25, 80, 20, 0}, {64, 110, 64, 127}, {60, 90, 0, 0},
    {30, 80, 10, 60}, {60, 60, 40, 80}, {40, 120, 100, 60}, {50, 60, 60, 20}, {30, 80, 100, 40},
    {30, 80, 30, 80}, {60, 20, 100, 0}, {64, 90, 30, 60}, {70, 70, 60, 0}, {50, 90, 40, 40},
    {64, 100, 50, 80}, {40, 60, 64, 100}, {50, 90, 0, 0}, {50, 110, 60, 10}, {50, 40, 60, 90},
    {40, 90, 90, 32}, {70, 60, 30, 50}, {85, 40, 60, 64}, {30, 70, 90, 30}};
VD_SMALL void vd_fx_type_defaults(vd_slot *s)
{
    unsigned t = s->type < VD_FX_TYPES ? s->type : 0;
    s->a = fx_type_def[t][0]; s->b = fx_type_def[t][1]; s->c = fx_type_def[t][2]; s->d = fx_type_def[t][3];
}
/* One effect per black key (F#3 ... F#5). Any slot can take any type. */
VD_SMALL void vd_fx_defaults(vd_slot fx[VD_SLOTS])
{
    static const uint8_t def[VD_SLOTS] = {VD_FX_FILTER, VD_FX_SLICER, VD_FX_MANGLE, VD_FX_STUTTER, VD_FX_ROLL,
        VD_FX_DELAY, VD_FX_REVERB, VD_FX_PUMP, VD_FX_DIST, VD_FX_TAPESTOP, VD_FX_WAH};
    for (unsigned s = 0; s < VD_SLOTS; ++s) {
        fx[s].type = def[s]; vd_fx_type_defaults(&fx[s]); fx[s].wet = 127; fx[s].latch = 0;
    }
}

VD_SMALL void vd_pattern_clear(vd_pattern *p)
{
    memset(p->drum, 0, sizeof p->drum);
    p->len = 16; p->swing = 50;
}
VD_SMALL void vd_bank_defaults(vd_bank *b)
{
    static const uint8_t level[VD_PARTS] = {110, 95, 95, 75, 70, 90, 80, 70};
    static const int8_t pan[VD_PARTS] = {0, 0, 6, -14, -14, 10, 16, 18};
    memset(b, 0, sizeof *b);
    vd_fx_defaults(b->fx);
    for (unsigned i = 0; i < VD_PATTERNS; ++i) vd_pattern_clear(&b->pat[i]);
    for (unsigned i = 0; i < VD_PARTS; ++i) {
        unsigned preset = i == VD_TOM ? 1 : 0; /* VibeMachine default: 808 MID tom */
        b->kit.preset[i] = (uint8_t)preset;
        for (unsigned k = 0; k < VD_NSYN; ++k) b->kit.p[i][k] = preset_value(i, preset, k);
        b->kit.decay[i] = 64; b->kit.level[i] = level[i]; b->kit.pan[i] = pan[i];
    }
    b->bpm10 = 1250; b->drumvol = 100; b->cur = 0;
    b->gstyle = 0; b->glen = 0; b->gdens = 50; b->gvar = 30; b->gkit = 1;
    b->song[0].pat = 0; b->song[0].reps = 2; b->song_len = 1; b->song_loop = 1;
    /* The VibeMachine starter groove: four on the floor, claps, off-beat hats. */
    vd_pattern *p = &b->pat[0];
    p->swing = 54;
    for (unsigned i = 0; i < 16; ++i) {
        if (i % 4 == 0) p->drum[VD_KICK][i] = VD_ACCENT;
        if (i == 4 || i == 12) p->drum[VD_CLAP][i] = VD_HIT;
        if (i % 4 == 2) p->drum[VD_HATO][i] = VD_HIT;
        if (i % 2 == 1) p->drum[VD_HATC][i] = VD_HIT;
    }
}

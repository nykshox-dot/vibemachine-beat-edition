/* SPDX-License-Identifier: GPL-3.0-only WITH GPL-3.0-linking-exception
 * VIBEMACHINE BEAT EDITION: the VibeMachine drum machine ported to the M-VAVE FM-1.
 * Shared state between the control task (UI, storage) and the audio ISR. */
#ifndef VD_H
#define VD_H
#include <stdint.h>
#include "fm1.h"
/* Control-side code is optimised for size (the firmware image is tight). */
#define VD_SMALL __attribute__((minsize))

enum {
    VD_PARTS = 8, VD_STEPS = 64, VD_PATTERNS = 16, VD_BANKS = 6,
    VD_NKIT = 25, VD_NSYN = 16, VD_STYLES = 11,
    VD_SLOTS = 11,          /* one performance FX per black key */
    VD_FX_TYPES = 29,
    VD_SONG = 32,           /* song chain entries */
    VD_UNDO = 8
};
enum { VD_KICK, VD_SNARE, VD_CLAP, VD_HATC, VD_HATO, VD_TOM, VD_PERC, VD_RIDE };
/* Step values, as in VibeMachine: 0 none, 1 hit, 2 accent, 3 ratchet (roll). */
enum { VD_OFF, VD_HIT, VD_ACCENT, VD_RATCHET };
enum { VD_FX_DIST, VD_FX_DELAY, VD_FX_REVERB, VD_FX_CRUSH, VD_FX_SHUTTER,
       VD_FX_PHASER, VD_FX_GATE, VD_FX_FILTER, VD_FX_STUTTER, VD_FX_RING,
       VD_FX_FLANGER, VD_FX_TAPESTOP, VD_FX_REVERSE, VD_FX_SCATTER, VD_FX_ROLL,
       VD_FX_FREEZE, VD_FX_OCTDOWN, VD_FX_SLICER, VD_FX_BITFLIP, VD_FX_COMB, VD_FX_MANGLE,
       VD_FX_CHORUS, VD_FX_AUTOPAN, VD_FX_PUMP, VD_FX_TAPE, VD_FX_WAH, VD_FX_SQUASH, VD_FX_PITCH, VD_FX_FORMANT };
/* Live performance modifiers (PERFORM page), not stored. */
enum { VD_PERF_HALF = 1, VD_PERF_DOUBLE = 2, VD_PERF_REVERSE = 4, VD_PERF_REPEAT = 8,
       VD_PERF_RANDOM = 16, VD_PERF_BUILD = 32, VD_PERF_DROP = 64, VD_PERF_BREAK = 128 };

typedef struct {
    uint8_t drum[VD_PARTS][VD_STEPS];
    uint8_t len;   /* 1..64 */
    uint8_t swing; /* 50..75 % */
} vd_pattern;

typedef struct {
    float p[VD_PARTS][VD_NSYN];  /* editable synthesis, copied from a preset */
    uint8_t preset[VD_PARTS];    /* 0..20 */
    int8_t tune[VD_PARTS];       /* semitones -12..12 */
    uint8_t decay[VD_PARTS];     /* 0..127, 64 = preset */
    uint8_t level[VD_PARTS];     /* 0..127, as VibeMachine kitLevel */
    int8_t pan[VD_PARTS];        /* -63..63 */
} vd_kit;

typedef struct { uint8_t type, a, b, c, d, wet, latch; } vd_slot;   /* four parameters per effect */
typedef struct { uint8_t pat, reps; } vd_song_entry;

/* One bank: sixteen patterns, its kit, its FX rack and its song. */
typedef struct {
    vd_pattern pat[VD_PATTERNS];
    vd_kit kit;
    vd_slot fx[VD_SLOTS];
    uint16_t bpm10;     /* tempo x10: 300..3000 */
    uint8_t drumvol;    /* 0..127 */
    uint8_t mute, solo; /* bit per part */
    uint8_t cur;        /* playing/edited pattern */
    uint8_t gstyle, glen, gdens, gvar, gkit; /* RANDOM page */
    vd_song_entry song[VD_SONG];
    uint8_t song_len, song_loop;
} vd_bank;

/* sync: 0 internal, 1 external (slave), 2 auto. channel 16 = omni.
 * ports: MIDI output bits (1 << FM1_MIDI_USB/BLE), 0 = stock routing.
 * apc: 0 off, 1 APC mini (mk1), 2 APC mini mk2. */
typedef struct {
    uint8_t theme, channel, sync, clock_out, notes_out, bank, thru, ports;
    uint8_t apc, song_mode, reserved[2];
} vd_prefs;

extern vd_bank vd;          /* the bank being played and edited */
extern vd_prefs vd_pref;

/* ---------- audio (vd_audio.c) ---------- */
void vd_audio_init(void);
FM1_AUDIO_CODE void vd_audio_render(int32_t *out);
void vd_play(int on);
void vd_rec(unsigned mode);
void vd_hit(unsigned part, unsigned velocity127, int record);
void vd_queue(unsigned pattern);      /* switch at next bar (now if stopped) */
void vd_jump(unsigned pattern);       /* switch now, restart the pattern */
void vd_pan_update(void);
int vd_playing(void);
unsigned vd_step(void);
unsigned vd_queued(void);
unsigned vd_beat_phase(void);
unsigned vd_ext_bpm10(void);
int vd_following(void);
int vd_armed(void);
unsigned vd_clock_source(void);        /* 0 DIN, 1 USB, 2 BLE, 3 none */
unsigned vd_midi_in_count(unsigned src);
unsigned vd_midi_out_count(void);
unsigned vd_scope(int8_t *dst, unsigned n);
float vd_meter(unsigned part);
float vd_level(void);                  /* output envelope, for the smiley */
unsigned vd_fx_active(void);           /* slots sounding (bits 0..26) */
void vd_fx_hold(uint32_t mask);        /* slots held by the panel */
void vd_perform(unsigned mask);
unsigned vd_song_pos(void);            /* entry being played */
void vd_song_restart(unsigned entry);
unsigned vd_flash_mask(void);
void vd_midi_receive(unsigned source, const uint8_t *m, unsigned n); /* routing task */
int vd_apc_pop(uint32_t *msg);         /* control task: APC mini input */
uint32_t vd_record_revision(void);

/* ---------- kit / tables (vd_kits.c) ---------- */
extern const char *const vd_part_names[VD_PARTS];
extern const char *const vd_part_short[VD_PARTS];
const char *vd_sound_name(unsigned part, unsigned preset);
const char *vd_kit_name(unsigned kit);
unsigned vd_kit_family(unsigned kit);
const char *vd_style_name(unsigned style);
int vd_kit_style(void);
void vd_set_sound(unsigned part, unsigned preset);
void vd_set_kit(unsigned kit);
void vd_style_kit(unsigned style);
unsigned vd_style_swing(unsigned style);
extern const char *const vd_syn_names[VD_NSYN];
float vd_syn_norm(unsigned k, float v);
float vd_syn_denorm(unsigned k, float f);
void vd_syn_text(unsigned k, float v, char *out);
extern const char *const vd_fx_names[VD_FX_TYPES];
extern const char *const vd_fx_short[VD_FX_TYPES];
extern const char *const vd_fx_pnames[VD_FX_TYPES][4];
void vd_fx_type_defaults(vd_slot *s);  /* parameters of a freshly chosen type */
extern const uint16_t vd_fx_colors[VD_FX_TYPES];
void vd_fx_text(unsigned type, unsigned k, unsigned v, char *out);
void vd_fx_defaults(vd_slot fx[VD_SLOTS]);
void vd_bank_defaults(vd_bank *b);
void vd_pattern_clear(vd_pattern *p);

/* ---------- generator (vd_gen.c) ---------- */
void vd_generate(vd_pattern *p, unsigned style, unsigned len, unsigned density, unsigned variation);
void vd_mutate(vd_pattern *p);

/* ---------- storage (vd_store.c) ---------- */
void vd_store_init(void);
int vd_bank_load(unsigned bank);
int vd_bank_save(unsigned bank);
int vd_prefs_save(void);
int vd_prefs_load(void);

/* ---------- MIDI out helpers (midi_router.c) ---------- */
FM1_AUDIO_CODE void vd_midi_emit(unsigned status, unsigned a, unsigned b);
FM1_AUDIO_CODE void vd_midi_thru(unsigned source, unsigned status, unsigned a, unsigned b);

static inline __attribute__((always_inline)) float vd_clampf(float v, float lo, float hi)
{ return v < lo ? lo : v > hi ? hi : v; }
#endif

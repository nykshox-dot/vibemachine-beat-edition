# VIBEMACHINE BEAT EDITION for the M-VAVE FM-1

A drum machine firmware for the M-VAVE FM-1, from the VIBEMACHINE Android groovebox. *Vibecoded by Naik.*

![card](docs/card.png)

## Sister firmwares, made to play live

VIBEMACHINE comes in two editions, **BEAT** and **WAVE**, made as a pair for creating music and playing it live. On both you build patterns fast, play them, and throw effects on them at the same time: the white keys switch patterns while the black keys play the FX.

Each edition does one thing well, so it sounds better and can do more than one firmware trying to do everything: this one specializes in **drums**, the [WAVE EDITION](https://github.com/nykshox-dot/vibemachine-wave-edition) in the synth tracks. Two FM-1s link easily over MIDI (USB, DIN or Bluetooth): one sends the clock and the other follows, start and stop included.

## What it does

- **25 kits, all synthesized** (no samples), 16-bit: 808, 909, techno, house, lo-fi, IDM, chiptune and more, plus GABBER, BREAKS (amen-style), IDM DRILL and SHOUT (short HEY / HO / YO / WOO voices from a formant oscillator).
- **8 drum parts**, 25 sounds per part, deep sound editing (level, tune, decay, tone, noise...).
- **Sequencer**: 1 to 64 steps, accent, roll (ratchet), swing. White keys: tap once for a hit, twice for a roll, three times to clear.
- **6 banks x 16 patterns** saved in flash, **song mode** and pattern queueing.
- **Random patterns** by style: AMEN, GABBER, DRILL, techno, house, breaks, IDM and more, plus mutate.
- **11 FX on the black keys**, playable live on the pattern, song and FX pages. You choose which of 29 effect types sits on each key (filter, slicer, mangle, stutter, roll, delay, reverb, pump, distortion, tape stop, wah, chorus, autopan, tape, squash, pitch, formant...). Each effect has 4 parameters, wet and latch.
- **MIDI over USB, DIN and Bluetooth**: clock master or follower (AUTO / INTERNAL / EXTERNAL), Start/Stop/Song Position, notes in and out, clock thru that never echoes back to its source. Akai APC mini (mk1/mk2) support.
- **Bluetooth name VM-B1**. The CONNECT page is driven by the knobs, with a one-line hint for the next step. Two FM-1s can link to each other: one VISIBLE, the other SEARCH.
- **13 color skins**, including PINK. Animated glitch boot screen.

Full manual (Spanish): [BEAT_EDITION.md](BEAT_EDITION.md)

## Build

Windows: `COMPILAR.bat` builds `VIBEMACHINE-BEAT.fwsc`; `CREAR_INSTALADOR.bat` builds a web installer. Firmware identity: `FM-1_8962451`.

## Notes

- Built on M-VAVE's official **FM1 Open** (V14) SDK, GPL-3.0 (see `LICENSE.md`, `THIRD_PARTY.md`, original readme in `README_FM1_OPEN.md`). The sound engine binary of the SDK is closed source, as in FM1 Open.
- To fit the FM-1, the stock factory projects, sample bank, DX7 libraries and project save/load of the stock synth were removed. Firmware updates work as before.
- VIBEMACHINE code: `app/screen.c` (UI) and `app/vd/` (audio, sequencer, FX, sounds, storage).

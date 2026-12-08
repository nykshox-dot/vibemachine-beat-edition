"""Extract VibeMachine drum tables from Drums.java into a C include file."""
import re, sys

src = open(sys.argv[1], encoding="utf-8").read()
out_path = sys.argv[2]

def block(start_pat):
    i = src.index(start_pat)
    j = src.index("{", i)
    depth = 0
    for k in range(j, len(src)):
        if src[k] == "{": depth += 1
        elif src[k] == "}":
            depth -= 1
            if depth == 0:
                return src[j:k + 1]
    raise ValueError(start_pat)

def strip_comments(s):
    return re.sub(r"//[^\n]*", "", s)

def strings(s):
    return re.findall(r'"([^"]*)"', s)

def ascii_up(t):
    rep = {"Á": "A", "É": "E", "Í": "I", "Ó": "O", "Ú": "U", "á": "A", "é": "E", "í": "I", "ó": "O", "ú": "U", "ñ": "\\xD1", "Ñ": "\\xD1"}
    return "".join(rep.get(c, c) for c in t).upper()

# NAMES [8][21]
names_blk = strip_comments(block("public static final String[][] NAMES"))
rows = re.findall(r"\{([^{}]*)\}", names_blk[1:-1])
names = [strings(r) for r in rows]
assert len(names) == 8 and all(len(r) == 21 for r in names), [len(r) for r in names]

# P [8][21][16]
p_blk = strip_comments(block("public static final float[][][] P"))
parts = []
depth = 0; cur = None
inner = p_blk[1:-1]
for m in re.finditer(r"\{([^{}]*)\}", inner):
    pass
# parse manually: split by top-level part blocks
level = 0; buf = ""; part_blocks = []
for ch in inner:
    if ch == "{":
        level += 1
        if level == 1: buf = ""; continue
    if ch == "}":
        level -= 1
        if level == 0: part_blocks.append(buf); continue
    if level >= 1: buf += ch
for pb in part_blocks:
    sounds = re.findall(r"\{([^{}]*)\}", pb)
    vals = []
    for s in sounds:
        nums = [x.strip().rstrip("f") for x in s.split(",") if x.strip()]
        assert len(nums) == 16, s
        vals.append([float(n) for n in nums])
    parts.append(vals)
assert len(parts) == 8 and all(len(p) == 21 for p in parts), [len(p) for p in parts]

kit_names = strings(block("public static final String[] KIT_NAMES"))
kit_color = [int(x) for x in re.findall(r"-?\d+", block("static final int[] KIT_COLOR"))]
styles = strings(block("public static final String[] STYLES"))
style_kit_blk = strip_comments(block("static final int[][] STYLE_KIT"))
style_kit = [[int(x) for x in re.findall(r"\d+", r)] for r in re.findall(r"\{([^{}]*)\}", style_kit_blk[1:-1])]
style_swing = [int(x) for x in re.findall(r"\d+", block("static final int[] STYLE_SWING"))]
tpl_blk = strip_comments(block("static final String[][][] TPL"))
inner = tpl_blk[1:-1]
level = 0; buf = ""; style_blocks = []
for ch in inner:
    if ch == "{":
        level += 1
        if level == 1: buf = ""; continue
    if ch == "}":
        level -= 1
        if level == 0: style_blocks.append(buf); continue
    if level >= 1: buf += ch
tpl = [[strings(v) for v in re.findall(r"\{([^{}]*)\}", sb)] for sb in style_blocks]
assert len(tpl) == 8


# ---------- VIBEMACHINE BEAT EDITION extra kits (FM-1 only): GABBER, BREAKS, IDM DRILL, SHOUT ----------
# Parameters: wave, pitch start, pitch end, pitch drop, tone level, tone decay, ratio 2, level 2,
# metal, metal freq, noise, noise decay, filter, filter freq, claps, drive.
# Wave 5 = VOX (formant voice): metal freq = F1 start, filter freq = F2 start,
# ratio 2 = F1 end/start, level 2 = F2 end/start; the vowel glides with the pitch drop.
EXTRA = [
 ("GABBER", 0, [
  ("GABBER", [0, 320, 52, .035, 1, .55, 0, 0, 0, 100, .08, .02, 0, 2000, 0, 8]),
  ("GAB SNARE", [2, 230, 180, .02, .6, .12, 0, 0, 0, 100, .9, .18, 3, 6000, 0, 6]),
  ("GAB CLAP", [0, 1000, 1000, .01, 0, .1, 0, 0, 0, 100, 1, .25, 2, 1500, 3, 5]),
  ("GAB HAT", [0, 1000, 1000, .01, 0, .05, 0, 0, .7, 520, .5, .04, 1, 8000, 0, 4]),
  ("GAB OHAT", [0, 1000, 1000, .01, 0, .3, 0, 0, .7, 520, .5, .35, 1, 7000, 0, 4]),
  ("GAB TOM", [0, 400, 140, .05, 1, .3, 0, 0, 0, 100, .1, .05, 0, 2000, 0, 6]),
  ("HOOVER", [2, 330, 290, .2, 1, .35, 1.01, .8, 0, 100, 0, .05, 3, 2500, 0, 5]),
  ("CRASH", [0, 1000, 1000, .01, 0, 1.2, 0, 0, .6, 450, .7, 1.2, 1, 5000, 0, 3])]),
 ("BREAKS", 3, [
  ("BRK KICK", [0, 140, 48, .03, 1, .28, 0, 0, 0, 100, .15, .015, 0, 3000, 0, 2.2]),
  ("BRK SNARE", [0, 210, 185, .015, .5, .09, 1.6, .3, 0, 100, .85, .14, 2, 2600, 0, 2.4]),
  ("GHOST", [0, 200, 180, .01, .25, .05, 0, 0, 0, 100, .5, .06, 2, 3000, 0, 1.5]),
  ("BRK HAT", [0, 1000, 1000, .01, 0, .04, 0, 0, .55, 560, .6, .03, 1, 9000, 0, 1.5]),
  ("BRK OHAT", [0, 1000, 1000, .01, 0, .25, 0, 0, .55, 560, .6, .25, 1, 8500, 0, 1.5]),
  ("BRK TOM", [0, 180, 120, .04, 1, .22, 0, 0, 0, 100, .1, .03, 0, 2000, 0, 2]),
  ("BRK RIM", [0, 800, 780, .005, .7, .02, 0, 0, 0, 100, .3, .01, 1, 4000, 0, 2]),
  ("BRK RIDE", [0, 1000, 1000, .01, 0, .9, 0, 0, .65, 380, .25, .9, 1, 6000, 0, 1.3])]),
 ("IDM DRILL", 4, [
  ("DRILL KICK", [0, 500, 45, .012, 1, .18, 0, 0, 0, 100, 0, .01, 0, 2000, 0, 3]),
  ("DRILL SNR", [1, 330, 300, .01, .5, .07, 2.7, .5, .4, 800, .7, .08, 2, 4200, 0, 3]),
  ("CHIP CLAP", [3, 1000, 1000, .01, 0, .08, 0, 0, 0, 100, 1, .08, 0, 4000, 0, 2]),
  ("TICK HAT", [0, 1000, 1000, .01, 0, .025, 0, 0, .9, 700, .2, .02, 1, 10000, 0, 2]),
  ("NES OHAT", [4, 2400, 2400, .01, .4, .12, 0, 0, .6, 600, .2, .1, 1, 8000, 0, 2]),
  ("FM TOM", [0, 600, 90, .06, 1, .2, 1.41, .6, 0, 100, 0, .02, 0, 2000, 0, 2.5]),
  ("CLICK", [2, 1800, 1700, .003, .8, .015, 3.3, .5, 0, 100, 0, .01, 0, 2000, 0, 2]),
  ("BELL", [0, 1000, 1000, .01, .3, .7, 2.76, .4, .8, 880, 0, .6, 1, 7000, 0, 1.5])]),
 ("SHOUT", 1, [
  ("909", None), ("909", None),
  ("HEY", [5, 230, 175, .15, 1, .22, .7, 1.28, 0, 520, .5, .045, 0, 1850, 0, 1.6]),
  ("909", None), ("909", None),
  ("HO", [5, 190, 160, .2, 1, .2, 1, 1, 0, 470, .6, .05, 0, 820, 0, 1.5]),
  ("YO", [5, 205, 150, .12, 1, .25, 1.6, .36, 0, 280, .05, .01, 0, 2250, 0, 1.4]),
  ("WOO", [5, 150, 260, .25, 1, .3, 1, .9, 0, 330, .1, .02, 0, 720, 0, 1.4])]),
]
for kname, color, sounds in EXTRA:
    kit_names.append(kname); kit_color.append(color)
    for part in range(8):
        nm, vals = sounds[part]
        if vals is None: vals = parts[part][0]
        names[part].append(nm); parts[part].append([float(v) for v in vals])
NK = len(kit_names)

def fl(v):
    s = repr(float(v))
    return s + "f"

o = []
o.append("/* Generated from VibeMachine Drums.java by tools/gen_tables.py. Do not edit by hand. */")
o.append("static const char *const vd_sound_names[VD_PARTS][VD_NKIT] = {")
for r in names:
    o.append("    {" + ", ".join('"%s"' % ascii_up(n) for n in r) + "},")
o.append("};")
import struct
def bf16(v):
    u=struct.unpack('<I',struct.pack('<f',v))[0]
    u=(u+0x7fff+((u>>16)&1))>>16
    return u
o.append("/* Presets as 16-bit floats (bfloat16: the top half of an IEEE float). */")
o.append("static const uint16_t vd_presets_bf16[VD_PARTS][VD_NKIT][VD_NSYN] = {")
for p in parts:
    o.append("    {")
    for snd in p:
        o.append("        {" + ", ".join("0x%04x" % bf16(v) for v in snd) + "},")
    o.append("    },")
o.append("};")
o.append("static const char *const vd_kit_names[VD_NKIT] = {" + ", ".join('"%s"' % ascii_up(n) for n in kit_names) + "};")
o.append("static const uint8_t vd_kit_color[VD_NKIT] = {" + ", ".join(str(c) for c in kit_color) + "};")
o.append("static const char *const vd_style_names[8] = {" + ", ".join('"%s"' % ascii_up(n) for n in styles) + "};")
o.append("static const uint8_t vd_style_kit_tab[8][VD_PARTS] = {" + ", ".join("{" + ", ".join(map(str, r)) + "}" for r in style_kit) + "};")
o.append("static const uint8_t vd_style_swing_tab[8] = {" + ", ".join(map(str, style_swing)) + "};")
counts = [len(t) for t in tpl]
first = [sum(counts[:i]) for i in range(8)]
code = {'.':0,'x':1,'X':2,'r':3,'o':4}
o.append("const uint8_t vd_tpl_counts[8] = {" + ", ".join(map(str, counts)) + "};")
o.append("const uint8_t vd_tpl_first[8] = {" + ", ".join(map(str, first)) + "};")
o.append("/* Templates, two steps per byte: 0 none, 1 hit, 2 accent, 3 ratchet, 4 optional. */")
o.append("const uint8_t vd_tpl_packed[%d][VD_PARTS][8] = {" % sum(counts))
for t in tpl:
    for v in t:
        rows=[]
        for x in v:
            b=[code[x[i]] | (code[x[i+1]]<<4) for i in range(0,16,2)]
            rows.append("{" + ",".join(str(z) for z in b) + "}")
        o.append("    {" + ", ".join(rows) + "},")
o.append("};")
open(out_path, "w").write("\n".join(o) + "\n")
print("parts", len(parts), "kits", len(kit_names), "styles", styles, "tpl", counts)

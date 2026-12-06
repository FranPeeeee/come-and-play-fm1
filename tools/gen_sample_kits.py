#!/usr/bin/env python3
"""COME AND PLAY: sample kits -> firmware/gen/sample_kits.h

Each folder in samples/ listed in KITS is one kit of seven sounds (ROLES), from which the
engine's 16 lanes are made (LANE_FROM: the nearest sound, tuned and cut). Any width / channel
count is read (mono-mixed) and kept at its own rate (22.05 / 32 / 44.1 kHz...), the lead-in
silence is cut, the tail is cut under -66 dBFS (2 ms fade), and the result is stored as 8-bit
mu-law (G.711, ~13 bits of range). A missing sound plays the fallback FM1 kit's.
"""
import array, math, sys, wave
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
FS = 44100
LANES = ["kick", "snare", "clap", "chh", "ohh", "tomlo", "tomhi", "crash",
         "ride", "shaker", "conga", "rim", "cowbell", "clave", "kick2", "snare2"]

# How loud each lane of the FM1 kits hits (808 909 80S VINTAGE, velocity 100: the loudest 20 ms,
# dBFS, measured on the engine): a sample is levelled to it, so swapping kits keeps the balance.
REF_DB = [-0.5, -8.6, -11.3, -21.4, -20.0, -5.9, -6.5, -20.8, -23.3, -22.1, -7.2, -15.2, -12.5, -11.7, -0.7, -11.2]
VEL100 = 25800 / 32768                              # the engine's gain at velocity 100


def loud_db(x, rate, ratio=1.0):
    """the loudest 20 ms as played: a lane tuned up by `ratio` goes through its source that much faster"""
    w, best = max(8, int(rate * ratio / 50)), 0.0
    n = min(len(x), rate * 4 // 10)
    for i in range(0, max(1, n - w + 1), max(1, rate // 400)):
        seg = x[i:i + w]
        best = max(best, math.sqrt(sum(v * v for v in seg) / len(seg)))
    return 20 * math.log10(best * VEL100 + 1e-9)


# A kit is seven sounds; the sixteen lanes the beat and the keys use are made from them, the
# nearest one tuned and cut: lane -> (sound, semitones, length %). A missing sound: the FM1 kit's.
ROLES = ["kick", "snare", "clap", "hat", "ohat", "tom", "perc"]
LANE_FROM = {
    "kick": ("kick", 0, 100),   "kick2": ("kick", -3, 100),
    "snare": ("snare", 0, 100), "snare2": ("snare", 2, 100), "rim": ("snare", 12, 35),
    "clap": ("clap", 0, 100),
    "chh": ("hat", 0, 100),     "ohh": ("ohat", 0, 100),
    "crash": ("ohat", -5, 100), "ride": ("ohat", 2, 100),
    "tomlo": ("tom", 0, 100),   "tomhi": ("tom", 5, 100),  "conga": ("tom", 12, 60),
    "cowbell": ("tom", 24, 30), "clave": ("tom", 28, 20),
    "shaker": ("perc", 0, 100),
}

NSND = 10                                           # sounds a kit may hold

# name, style, fallback FM1 kit (index in DS_KITS), folder, {sound: file}. A sound is one of ROLES, or
# a lane's own name (shaker, clave, cowbell, rim...): that lane then plays it as it is.
KITS = [
    ("FRAN P 1", "CLASSIC", 3, "Fran P 1", {
        "kick": "kick.wav", "snare": "snare.wav", "clap": "clap.wav", "hat": "hihatclosed.wav",
        "ohat": "hihatopen.wav", "tom": "tom.wav", "perc": "perc.wav",
    }),
    ("FRAN P 2", "SYNTHWAVE", 24, "Fran P 2", {
        "kick": "kick.wav", "snare": "snare.wav", "clap": "clap.wav", "hat": "hihatclosed.wav",
        "ohat": "hihatopen.wav", "tom": "tom.wav", "shaker": "shaker.wav", "clave": "clave.wav",
        "cowbell": "tambourine.wav",
    }),
    ("FRAN P 3", "ANALOG", 0, "Fran P 3", {
        "kick": "kick.wav", "snare": "snare.wav", "clap": "clap.wav", "hat": "hhclosed.wav",
        "ohat": "hhopen.wav", "tom": "tom.wav", "rim": "rimshot.wav", "cowbell": "cowbell.wav",
        "clave": "clave.wav",
    }),
    ("FRAN P 4", "ACOUSTIC", 31, "Fran P 4", {
        "kick": "kick.wav", "snare": "snare.wav", "clap": "clap.wav", "hat": "hhclosed.wav",
        "ohat": "hhopen.wav", "tom": "tom.wav", "shaker": "perc1.wav", "cowbell": "perc2.wav",
    }),
    ("FRAN P 5", "MIXED", 0, "Fran P 5", {
        "kick": "kick1.wav", "kick2": "kick2.wav", "snare": "snare.wav", "clap": "clap.wav",
        "hat": "hhclosed.wav", "ohat": "hhopen.wav", "tom": "tom.wav", "conga": "perc1.wav",
        "cowbell": "perc2.wav",
    }),
    ("FRAN P 6", "MIXED", 1, "Fran P 6", {
        "kick": "kick.wav", "snare": "snare.wav", "clap": "clap.wav", "hat": "hhclosed.wav",
        "ohat": "hhopen.wav", "tom": "tom.wav", "clave": "perc1.wav", "shaker": "perc2.wav",
    }),
    ("FRAN P 7", "SYNTHETIC", 14, "Fran P 7", {
        "kick": "kick.wav", "snare": "snare.wav", "clap": "clap.wav", "hat": "hhclosed.wav",
        "ohat": "hhopen.wav", "tom": "tom.wav", "shaker": "perc1.wav", "cowbell": "perc2.wav",
    }),
    ("FRAN P 8", "DIGITAL", 27, "Fran P 8", {
        "kick": "kick.wav", "snare": "snare.wav", "clap": "clap.wav", "hat": "hhclosed.wav",
        "ohat": "hhopen.wav", "tom": "tom.wav", "conga": "perc1.wav", "clave": "perc2.wav",
    }),
    ("FRAN P 9", "BLIPS", 27, "Fran P 9", {
        "kick": "kick.wav", "snare": "snare.wav", "clap": "clap.wav", "hat": "hhclosed.wav",
        "ohat": "hhopen.wav", "tom": "tom.wav", "perc": "perc.wav",
    }),
]


def read(path):
    w = wave.open(str(path))
    ch, sw, rate, n = w.getnchannels(), w.getsampwidth(), w.getframerate(), w.getnframes()
    raw = w.readframes(n)
    if sw == 2:
        a = array.array("h", raw)
        x = [v / 32768.0 for v in a]
    elif sw == 3:
        x = [int.from_bytes(raw[i:i + 3], "little", signed=True) / 8388608.0 for i in range(0, len(raw), 3)]
    elif sw == 1:
        x = [(b - 128) / 128.0 for b in raw]
    elif sw == 4:
        a = array.array("i", raw)
        x = [v / 2147483648.0 for v in a]
    else:
        raise SystemExit(f"{path}: {sw * 8}-bit not read")
    if ch > 1:
        x = [sum(x[i:i + ch]) / ch for i in range(0, len(x), ch)]
    if rate > FS:                                   # kept at its own rate, up to 44.1 kHz (linear: rare)
        r = rate / FS
        m = int(len(x) / r)
        x = [x[min(int(i * r), len(x) - 1)] * (1 - (i * r) % 1) + x[min(int(i * r) + 1, len(x) - 1)] * ((i * r) % 1)
             for i in range(m)]
        rate = FS
    return x, rate


def trim(x, rate):
    pk = max(abs(v) for v in x) or 1.0
    first = next(i for i, v in enumerate(x) if abs(v) > pk * 0.03)
    x = x[max(0, first - 8):]
    floor = 10 ** (-66 / 20)
    last = max(i for i, v in enumerate(x) if abs(v) > floor) + 1
    x = x[:last]
    fade = min(rate // 500, len(x))
    for i in range(fade):
        x[len(x) - fade + i] *= 1 - (i + 1) / fade
    return x


def ulaw(v):
    s = max(-32635, min(32635, int(round(v * 32767))))
    sign = 0x80 if s < 0 else 0
    s = (-s if s < 0 else s) + 0x84
    exp = min(7, max(0, s.bit_length() - 8))
    man = (s >> (exp + 3)) & 0x0F
    return (~(sign | (exp << 4) | man)) & 0xFF


def ulaw_dec(b):
    b = ~b & 0xFF
    sign, exp, man = b & 0x80, (b >> 4) & 7, b & 15
    s = (((man << 3) + 0x84) << exp) - 0x84
    return -s if sign else s


def main():
    out = ROOT / "firmware/gen/sample_kits.h"
    L = ["/* generated by tools/gen_sample_kits.py: the sample kits, 8-bit mu-law at their own rates */",
         "#pragma once", "#include <stdint.h>", ""]
    L.append("static const int16_t SK_ULAW[256] = {")
    vals = [ulaw_dec(b) for b in range(256)]
    for i in range(0, 256, 16):
        L.append("    " + ", ".join(str(v) for v in vals[i:i + 16]) + ",")
    L.append("};")
    total, kits = 0, []
    for ki, (name, style, fb, folder, files) in enumerate(KITS):
        snds = {}
        for role in ROLES + [l for l in LANES if l in files and l not in ROLES]:
            f = files.get(role)
            if not f:
                continue
            x, rate = read(ROOT / "samples" / folder / f)
            x = trim(x, rate)
            data = bytes(ulaw(v) for v in x)
            sym = f"SK{ki}_{role.upper()}"
            assert len(snds) < NSND, f"{name}: more than {NSND} sounds"
            L.append(f"static const uint8_t {sym}[{len(data)}] = {{")
            for i in range(0, len(data), 24):
                L.append("    " + ",".join(str(b) for b in data[i:i + 24]) + ",")
            L.append("};")
            snds[role] = (len(snds), sym, len(data), round(rate / FS * 4096), x, rate)
            total += len(data)
            print(f"  {name:6s} {role:5s} {f:18s} {rate:5d} Hz {len(x) / rate:5.3f} s  {len(data):6d} B")
        lanes = []
        for li, lane in enumerate(LANES):
            role, semi, pct = (lane, 0, 100) if lane in snds else LANE_FROM[lane]
            if role not in snds:
                lanes.append((255, 0, 255, 1024))
                continue
            idx, _, _, _, x, rate = snds[role]
            cut = x[:max(16, len(x) * pct // 100)]
            if pct < 100:                                   # the fade the engine puts on a shortened lane
                f0 = len(cut) * 2 // 5
                cut = cut[:f0] + [v * (len(cut) - f0 - i) / (len(cut) - f0) for i, v in enumerate(cut[f0:])]
            db = loud_db(cut, rate, 2 ** (semi / 12))
            g = max(-12.0, min(24.0, REF_DB[li] - db))
            lanes.append((idx, semi, pct * 255 // 100, int(round(1024 * 10 ** (g / 20)))))
        kits.append((name, style, fb, snds, lanes))
    L.append("")
    L.append(f"#define NSKIT {len(kits)}u")
    L.append("typedef struct { const uint8_t *d; uint32_t n; uint16_t rq; } ssmp_t;   /* rq: rate / 44.1 kHz, Q12 */")
    L.append("typedef struct {")
    L.append(f"    const char *name, *style; uint8_t fb; ssmp_t s[{NSND}];")
    L.append("    uint8_t src[16]; int8_t semi[16]; uint8_t len[16]; uint16_t lg[16];   /* per lane: sound (255: FM1), tuning, length /255, level Q10 */")
    L.append("} skit_t;")
    L.append("static const skit_t SKITS[NSKIT] = {")
    for name, style, fb, snds, lanes in kits:
        ss = [None] * NSND
        for role, (idx, sym, n, rq, _, _) in snds.items():
            ss[idx] = f"{{{sym}, {n}, {rq}}}"
        ss = ", ".join(v or "{0, 0, 4096}" for v in ss)
        col = lambda k: ", ".join(str(l[k]) for l in lanes)
        L.append(f'    {{"{name}", "{style}", {fb}, {{{ss}}},')
        L.append(f"     {{{col(0)}}}, {{{col(1)}}}, {{{col(2)}}}, {{{col(3)}}}}},")
    L.append("};")
    out.write_text("\n".join(L) + "\n")
    print(f"{out.relative_to(ROOT)}: {len(kits)} kit(s), {total} B of sound")


if __name__ == "__main__":
    main()

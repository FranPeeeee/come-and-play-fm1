/* SPDX-License-Identifier: GPL-3.0-only */
/* The effects: a DIST insert on the drum bus, then three shared buses - chorus, tempo delay, reverb.
 *
 * Taken from SLOOP's firmware/src/fx.c, Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hugelton Instruments,
 * SLOOP changes Copyright (C) 2026 isod89. Changed for COME AND PLAY: one bus instead of eight tracks, so the
 * per-track state is local and the song's globals become the fxp values below; FREEZE and the THROW
 * performance effects are gone, and the delay is a dotted eighth at our own tempo. */
#pragma once

#define DLY_LEN 65536u                      /* 1.49 s at 44.1 kHz: a dotted eighth down to 41 BPM */
#define CHO_LEN 2048u
static int16_t dly_buf[DLY_LEN] __attribute__((section(".pool")));
static int16_t cho_buf[CHO_LEN] __attribute__((section(".pool")));

/* the reverb: two input diffusers, then four delay lines mixed by a Hadamard matrix (a feedback delay
 * network: every echo feeds all four, so it thickens instead of ringing like a comb), damped in the
 * loop, one line slowly modulated (no metallic tone on long tails); left and right take different lines */
#define REV_MOD 12                          /* samples the modulated line moves (+-) */
static const uint16_t REV_LINE[4] = {1559, 1931, 2389, 2791};   /* 35..63 ms, coprime */
static const uint16_t REV_AP[2] = {556, 441};
static int16_t rev_line[1559 + 1931 + 2389 + 2791 + REV_MOD + 2] __attribute__((section(".pool")));
static int16_t rev_ap[556 + 441] __attribute__((section(".pool")));

static struct {
    uint32_t dly_w, cho_w, cho_ph, rev_ph;
    int32_t dly_lp;
    uint16_t line_i[4], ap_i[2];
    int32_t line_lp[4];
} fx;

/* the bus settings, 0..127, the same whatever the kit: only the sends are the kit's */
static struct { int32_t dfdbk, dcolor, dmix, rsize, rdamp, cdepth, crate, dsync; }
    fxp = {46, 60, 110, 74, 58, 62, 40, 3};

#define MULQ12R(x, g, k) \
    ((((x) >> (k)) * (g) + ((((x) & ((1 << (k)) - 1)) * (g) + (1 << ((k) - 1))) >> (k)) + (1 << (11 - (k)))) >> (12 - (k)))

/* ---- DIST: low cut -> drive (1x..9x, exponential) -> asymmetric soft clip (a little bias = even
 * harmonics) -> a tone low-pass that closes as the drive opens -> make-up gain */
/* (COME AND PLAY) the line chain carries more than 16 bits (a loud kick, two of them overlapping, a
 * resonant filter): a 32-bit product wraps there, and a wrap is a crackle. These go through 64 bits. */
static inline int32_t mulq15w(int32_t a, int32_t b) { return (int32_t)(((int64_t)a * b) >> 15); }

typedef struct { int32_t on, hp, lp1, lp2; } dist_t;

static void bus_dist(dist_t *ds, int32_t d, int32_t *b, uint32_t n)
{
    int32_t i, g, k, mk, bias = 2400, b0;
    if (d <= 0) { ds->on = 0; return; }
    if (d > 127) d = 127;
    if (!ds->on) { ds->on = 1; ds->hp = b[0]; ds->lp1 = ds->lp2 = 0; }        /* no stale state: no thump */
    g = 4096 + d * d * 2;                   /* Q12: 1x .. ~9x, gentle at first */
    k = 32000 - d * 95;                     /* tone: transparent at low drive .. ~3 kHz, Q15 */
    mk = 30000 - d * 120;                   /* make-up */
    b0 = softclip(bias);
    {   /* dry and driven, blended by the amount: a little drive colours it without taking the kick's bottom
         * away (SLOOP dials DIST per track and keeps the low cut; here one knob rules the whole bus) */
        int32_t wet = d * 258;
        for (i = 0; i < (int32_t)n; i++) {
            int32_t x = b[i], y;
            ds->hp += (x - ds->hp + 64) >> 7;             /* ~55 Hz low cut: the bass stays out of the clipper */
            x = clamp(x - ds->hp, -230000, 230000);
            y = softclip(MULQ12R(x, g, 2) + bias) - b0;
            ds->lp1 += mulq15w(y - ds->lp1, k);            /* two poles: tames the fizz */
            ds->lp2 += mulq15w(ds->lp1 - ds->lp2, k);
            b[i] += mulq15w(mulq15w(ds->lp2, mk) - b[i], wet);
        }
    }
}


/* ---- a per-line filter, two poles (a state-variable filter), fixed modest resonance.
 * The knob is bipolar: 64 is out of the way, below it a low-pass closing down, above it a high-pass
 * opening up. Drums want 12 dB per octave, a one-pole does nothing audible on a kick. */
static const uint16_t FLT_G[64] = {
      187,   203,   220,   239,   259,   281,   305,   331,
      360,   391,   424,   460,   499,   542,   588,   639,
      693,   752,   817,   887,   962,  1045,  1134,  1231,
     1336,  1450,  1574,  1708,  1854,  2012,  2184,  2371,
     2573,  2793,  3031,  3290,  3571,  3876,  4206,  4565,
     4954,  5377,  5835,  6332,  6871,  7456,  8089,  8777,
     9521, 10328, 11202, 12149, 13173, 14281, 15479, 16773,
    18169, 19675, 21297, 23041, 24912, 26918, 29060, 31343,
};                                          /* 2 sin(pi fc / fs), Q15, fc 40 Hz .. 7 kHz */
typedef struct { int32_t lp, bp; } flt_t;

static void line_filter(flt_t *f, int32_t knob, int32_t *b, uint32_t n)
{
    int32_t g, q = 12000, wet = 32767, i, off;    /* q: the damping, Q15 - about 1.4 of resonance */
    int hp;
    if (knob == 64) { f->lp = f->bp = 0; return; }                 /* out of the way */
    hp = knob > 64;
    if (hp) {
        off = knob - 64;                                           /* 1..63 */
        g = FLT_G[(off - 1) * 40 / 62];                            /* 40 Hz up to 2 kHz */
    } else {
        off = 64 - knob;                                           /* 1..64 */
        /* the top of a two-pole sweep sits at 7 kHz, which already dulls a hat. So the first
         * sixteenth of the travel only mixes the filter in, and the rest sweeps it down. */
        if (off <= 16) { g = FLT_G[63]; wet = off * 2047; }
        else           { g = FLT_G[63 - (off - 16) * 63 / 48]; }
    }
    for (i = 0; i < (int32_t)n; i++) {
        int32_t x = b[i] >> 1, h, y;                               /* a little room: resonance lifts the band */
        h = x - f->lp - mulq15w(f->bp, q);
        f->bp += mulq15w(h, g);
        f->lp += mulq15w(f->bp, g);
        f->bp = clamp(f->bp, -400000, 400000);
        f->lp = clamp(f->lp, -400000, 400000);
        y = (hp ? h : f->lp) << 1;
        b[i] += mulq15w(y - b[i], wet);
    }
}

/* ---- the delay's time: a dotted eighth at our tempo */
/* the delay stays nailed to the tempo; what you choose is which division it lands on.
 * A quarter is sixty of these units, so a dotted eighth is forty-five. */
#define NDSYNC 6u
static const uint8_t DSYNC_N[NDSYNC] = {15, 20, 30, 45, 60, 90};

static uint32_t delay_samples(void)
{
    uint32_t bpm = clk_tempo < 40u ? 40u : clk_tempo > 240u ? 240u : clk_tempo;
    uint32_t d = fxp.dsync < NDSYNC ? fxp.dsync : 3u;
    uint32_t s = (uint32_t)FS * DSYNC_N[d] / bpm;
    return s < 16u ? 16u : s >= DLY_LEN ? DLY_LEN - 1u : s;
}

/* ---- the three buses, one block. The LFOs are worked out once a block and ramped: no sine per sample. */
static void fx_buses(const int32_t *cho_in, const int32_t *dly_in, const int32_t *rev_in,
                     int32_t *wet_l, int32_t *wet_r, uint32_t n)
{
    uint32_t i, k, dl = delay_samples();
    int32_t fb = fxp.dfdbk * 230, col = 2000 + fxp.dcolor * 240;
    int32_t dmix = fxp.dmix * 258;
    int32_t g = 17000 + fxp.rsize * 104, lpk = 32767 - fxp.rdamp * 200;   /* loop gain (RT60 ~0.4..4 s), damping */
    int32_t cdepth = fxp.cdepth * 6;
    int32_t ca0, ca1, cb0, cb1, ma, mb, dca, dcb;
    const uint32_t L0 = REV_LINE[0] + REV_MOD + 2u, B1 = L0, B2 = B1 + REV_LINE[1], B3 = B2 + REV_LINE[2];
    {   /* the chorus' two read points (Q8 samples back) and line 0's extra length, at both ends of the block */
        int32_t s0 = sine_i(fx.cho_ph), s1, m0 = sine_i(fx.rev_ph), m1;
        fx.cho_ph += LFO_INC[fxp.crate & 127];
        fx.rev_ph += LFO_INC[30];
        s1 = sine_i(fx.cho_ph);
        m1 = sine_i(fx.rev_ph);
        ca0 = (400 << 8) + ((s0 + 32768) * cdepth >> 8), ca1 = (400 << 8) + ((s1 + 32768) * cdepth >> 8);
        cb0 = (400 << 8) + ((32767 - s0) * cdepth >> 8), cb1 = (400 << 8) + ((32767 - s1) * cdepth >> 8);
        ma = (REV_MOD << 8) + ((m0 * REV_MOD) >> 7), mb = (REV_MOD << 8) + ((m1 * REV_MOD) >> 7);
        dca = (ca1 - ca0) >> CTL_LOG2, dcb = (cb1 - cb0) >> CTL_LOG2;
    }
    for (i = 0; i < n; i++) {
        int32_t yl, yr, x, a, o0, o1, o2, o3;
        /* chorus: two modulated short delays, 5..15 ms, the LFO half a turn apart: left and right move apart */
        cho_buf[fx.cho_w & (CHO_LEN - 1u)] = (int16_t)clamp(cho_in[i] >> 1, -32768, 32767);
        {
            int32_t r0 = ca0 + dca * (int32_t)i, r1 = cb0 + dcb * (int32_t)i;
            uint32_t i0 = (uint32_t)r0 >> 8, i1 = (uint32_t)r1 >> 8;
            int32_t c0 = cho_buf[(fx.cho_w - i0) & (CHO_LEN - 1u)], c1 = cho_buf[(fx.cho_w - i0 - 1u) & (CHO_LEN - 1u)];
            int32_t d0 = cho_buf[(fx.cho_w - i1) & (CHO_LEN - 1u)], d1 = cho_buf[(fx.cho_w - i1 - 1u) & (CHO_LEN - 1u)];
            yl = (c0 + (((c1 - c0) * (r0 & 255)) >> 8)) << 1;
            yr = (d0 + (((d1 - d0) * (r1 & 255)) >> 8)) << 1;
        }
        fx.cho_w++;
        /* delay with a low-passed feedback (in the middle) */
        x = dly_buf[(fx.dly_w - dl) & (DLY_LEN - 1u)];
        fx.dly_lp += mulq15(x - fx.dly_lp, col);
        dly_buf[fx.dly_w & (DLY_LEN - 1u)] =
            (int16_t)clamp((dly_in[i] >> 1) + mulq15(fx.dly_lp, fb), -32768, 32767);
        fx.dly_w++;
        x = mulq15(x << 1, dmix);
        yl += x;
        yr += x;
        /* reverb: two diffusers, then the four lines */
        a = mulq15(rev_in[i], 13000);
        {
            int16_t *c = rev_ap;
            for (k = 0; k < 2u; k++) {
                int32_t b = c[fx.ap_i[k]], v = a + (b >> 1);
                c[fx.ap_i[k]] = (int16_t)clamp(v, -32768, 32767);
                a = b - (v >> 1);
                if (++fx.ap_i[k] >= REV_AP[k]) fx.ap_i[k] = 0;
                c += REV_AP[k];
            }
        }
        {
            int16_t *c = rev_line;
            int32_t s0, s1, d0, d1, r = ma + (((mb - ma) * (int32_t)i) >> CTL_LOG2);
            uint32_t ri = fx.line_i[0] + ((uint32_t)r >> 8), rj;
            if (ri >= L0) ri -= L0;
            rj = ri + 1u >= L0 ? 0u : ri + 1u;
            o0 = c[ri] + (((c[rj] - c[ri]) * (r & 255)) >> 8);
            o1 = c[B1 + fx.line_i[1]];
            o2 = c[B2 + fx.line_i[2]];
            o3 = c[B3 + fx.line_i[3]];
            s0 = o0 + o1, d0 = o0 - o1, s1 = o2 + o3, d1 = o2 - o3;   /* Hadamard / 2: each feeds all four */
            fx.line_lp[0] += mulq15(((s0 + s1) >> 1) - fx.line_lp[0], lpk);
            fx.line_lp[1] += mulq15(((d0 + d1) >> 1) - fx.line_lp[1], lpk);
            fx.line_lp[2] += mulq15(((s0 - s1) >> 1) - fx.line_lp[2], lpk);
            fx.line_lp[3] += mulq15(((d0 - d1) >> 1) - fx.line_lp[3], lpk);
            c[fx.line_i[0]] = (int16_t)clamp(mulq15(fx.line_lp[0], g) + a, -32768, 32767);
            c[B1 + fx.line_i[1]] = (int16_t)clamp(mulq15(fx.line_lp[1], g) - a, -32768, 32767);
            c[B2 + fx.line_i[2]] = (int16_t)clamp(mulq15(fx.line_lp[2], g) + a, -32768, 32767);
            c[B3 + fx.line_i[3]] = (int16_t)clamp(mulq15(fx.line_lp[3], g) - a, -32768, 32767);
            if (++fx.line_i[0] >= L0) fx.line_i[0] = 0;
            if (++fx.line_i[1] >= REV_LINE[1]) fx.line_i[1] = 0;
            if (++fx.line_i[2] >= REV_LINE[2]) fx.line_i[2] = 0;
            if (++fx.line_i[3] >= REV_LINE[3]) fx.line_i[3] = 0;
        }
        wet_l[i] = yl + o0 + o2;
        wet_r[i] = yr + o1 - o3;
    }
}
